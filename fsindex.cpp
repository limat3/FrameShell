// fsindex.exe: the file index helper of FrameShell. It runs as administrator (a scheduled task started at logon), reads the NTFS file table
// of every fixed drive once, follows the change journal to stay current, and answers search requests from FrameShell over a private pipe
// that only the same user can open. Request: "<max>\t<words>" (UTF-16); reply: matching paths, one per line.
//   fsindex.exe /install   (elevated) registers the logon task and starts it     fsindex.exe /remove   (elevated) removes both
// Memory-optimized build: UTF-8 filename pool, compact hash maps for journal deltas, periodic compaction, and idle working-set trim.
#include <windows.h>
#include <sddl.h>
#include <winioctl.h>
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Pack (drive, 48-bit MFT FRN) into a compact 64-bit key. Sequence bits are masked off so journal/MFT lookups stay fast.
static inline uint64_t MakeKey(uint8_t drive, uint64_t id) {
    return (uint64_t(drive) << 56) | (id & 0x00FFFFFFFFFFFFFFULL);
}

struct E {
    uint64_t id;
    uint64_t parent;
    uint32_t off;
    uint16_t len;   // UTF-8 byte length
    uint8_t flags;  // 1 folder, 2 dead
    uint8_t drive;
};

struct Vol { WCHAR letter; HANDLE h; DWORDLONG journal; USN next; };

static std::vector<E> g_main, g_extra;  // base scan and delta entries since scan
static std::vector<char> g_pool;        // UTF-8 filename pool (2x smaller than UTF-16 for ASCII paths)
static std::unordered_map<uint64_t, uint32_t> g_xi;  // key -> live index in g_extra
static std::unordered_set<uint64_t> g_hide;          // keys in g_main deleted or replaced
static std::vector<Vol> g_vols;
static std::mutex g_mu;
static size_t g_deadBytes = 0;
static const WCHAR kPipe[] = L"\\\\.\\pipe\\FrameShellIndex";

static bool Less(const E& a, const E& b) { return a.drive != b.drive ? a.drive < b.drive : a.id < b.id; }

static std::string ToUtf8(const WCHAR* s, int wlen) {
    if (wlen <= 0) return {};
    // Fast ASCII path (avoids WideCharToMultiByte call for the vast majority of filenames)
    bool ascii = true;
    for (int i = 0; i < wlen; i++) if (s[i] >= 0x80) { ascii = false; break; }
    if (ascii) {
        std::string out(wlen, '\0');
        for (int i = 0; i < wlen; i++) out[i] = (char)s[i];
        return out;
    }
    int need = WideCharToMultiByte(CP_UTF8, 0, s, wlen, nullptr, 0, nullptr, nullptr);
    if (need <= 0) return {};
    std::string out(need, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s, wlen, out.data(), need, nullptr, nullptr);
    return out;
}

static std::wstring FromUtf8(const char* s, int len) {
    if (len <= 0) return {};
    int need = MultiByteToWideChar(CP_UTF8, 0, s, len, nullptr, 0);
    if (need <= 0) return {};
    std::wstring out(need, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s, len, out.data(), need);
    return out;
}

static void Put(std::vector<E>& v, std::vector<char>& pool, uint8_t drive, uint64_t id, uint64_t parent, const WCHAR* n, int wlen, bool dir) {
    std::string u8 = ToUtf8(n, wlen);
    if (u8.empty() || u8.size() > 65535 || pool.size() + u8.size() > UINT32_MAX) return;
    v.push_back({id, parent, (uint32_t)pool.size(), (uint16_t)u8.size(), (uint8_t)(dir ? 1 : 0), drive});
    pool.insert(pool.end(), u8.begin(), u8.end());
}

static void ScanVolume(std::vector<E>& e, std::vector<char>& pool, Vol& v, uint8_t di) {
    std::vector<BYTE> buf(1 << 20);
    DWORD got;
    USN_JOURNAL_DATA jd{};
    if (DeviceIoControl(v.h, FSCTL_QUERY_USN_JOURNAL, nullptr, 0, &jd, sizeof jd, &got, nullptr)) { v.journal = jd.UsnJournalID; v.next = jd.NextUsn; }
    MFT_ENUM_DATA med{0, 0, MAXLONGLONG};
    while (DeviceIoControl(v.h, FSCTL_ENUM_USN_DATA, &med, sizeof med, buf.data(), (DWORD)buf.size(), &got, nullptr)) {
        if (got <= 8) break;
        med.StartFileReferenceNumber = *(ULONGLONG*)buf.data();
        for (BYTE *p = buf.data() + 8, *end = buf.data() + got; p < end;) {
            auto* r = (USN_RECORD*)p;
            if (!r->RecordLength) break;
            if (r->MajorVersion == 2)
                Put(e, pool, di, r->FileReferenceNumber, r->ParentFileReferenceNumber, (const WCHAR*)((BYTE*)r + r->FileNameOffset), r->FileNameLength / 2,
                    (r->FileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0);
            p += r->RecordLength;
        }
    }
}

static void TrimWorkingSet() {
    SetProcessWorkingSetSize(GetCurrentProcess(), (SIZE_T)-1, (SIZE_T)-1);
}

static void ScanAll() {
    std::vector<E> e;
    std::vector<char> pool;
    std::vector<Vol> vols;
    for (WCHAR c = L'A'; c <= L'Z'; c++) {
        WCHAR root[] = {c, L':', L'\\', 0}, fs[32] = L"", dev[] = L"\\\\.\\X:";
        if (GetDriveTypeW(root) != DRIVE_FIXED) continue;
        GetVolumeInformationW(root, nullptr, 0, nullptr, nullptr, nullptr, fs, 32);
        if (wcscmp(fs, L"NTFS")) continue;
        dev[4] = c;
        HANDLE h = CreateFileW(dev, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        Vol v{c, h, 0, 0};
        ScanVolume(e, pool, v, (uint8_t)vols.size());
        vols.push_back(v);
    }
    std::sort(e.begin(), e.end(), Less);
    e.shrink_to_fit();
    pool.shrink_to_fit();
    {
        std::lock_guard<std::mutex> lk(g_mu);
        for (auto& v : g_vols) CloseHandle(v.h);
        g_main.swap(e);
        g_pool.swap(pool);
        g_vols.swap(vols);
        g_extra.clear();
        g_extra.shrink_to_fit();
        g_xi.clear();
        g_hide.clear();
        g_deadBytes = 0;
    }
    TrimWorkingSet();
}

// Compact live entries from g_main + g_extra into a fresh sorted vector and tight UTF-8 pool without re-reading NTFS.
static void Compact() {
    std::vector<E> nm;
    std::vector<char> np;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        nm.reserve(g_main.size() + g_xi.size());
        np.reserve(g_pool.size() > g_deadBytes ? g_pool.size() - g_deadBytes : g_pool.size());
        for (const auto& e : g_main) {
            if (g_hide.count(MakeKey(e.drive, e.id))) continue;
            E ne = e;
            ne.off = (uint32_t)np.size();
            np.insert(np.end(), g_pool.data() + e.off, g_pool.data() + e.off + e.len);
            nm.push_back(ne);
        }
        for (const auto& e : g_extra) {
            if (e.flags & 2) continue;
            E ne = e;
            ne.off = (uint32_t)np.size();
            np.insert(np.end(), g_pool.data() + e.off, g_pool.data() + e.off + e.len);
            nm.push_back(ne);
        }
        std::sort(nm.begin(), nm.end(), Less);
        nm.shrink_to_fit();
        np.shrink_to_fit();
        g_main.swap(nm);
        g_pool.swap(np);
        g_extra.clear();
        g_extra.shrink_to_fit();
        g_xi.clear();
        g_hide.clear();
        g_deadBytes = 0;
    }
    TrimWorkingSet();
}

// ---- change journal
static void Upsert(uint8_t d, uint64_t id, uint64_t parent, const WCHAR* n, int wlen, bool dir) {
    uint64_t k = MakeKey(d, id);
    if (auto it = g_xi.find(k); it != g_xi.end()) {
        g_deadBytes += g_extra[it->second].len;
        g_extra[it->second].flags |= 2;
    }
    g_hide.insert(k);
    size_t before = g_extra.size();
    Put(g_extra, g_pool, d, id, parent, n, wlen, dir);
    if (g_extra.size() > before) g_xi[k] = (uint32_t)(g_extra.size() - 1);
}

static void Remove(uint8_t d, uint64_t id) {
    uint64_t k = MakeKey(d, id);
    if (auto it = g_xi.find(k); it != g_xi.end()) {
        g_deadBytes += g_extra[it->second].len;
        g_extra[it->second].flags |= 2;
        g_xi.erase(it);
    }
    g_hide.insert(k);
}

static bool Tail() {
    static std::vector<BYTE> buf(1 << 16);
    for (size_t i = 0; i < g_vols.size(); i++) {
        Vol& v = g_vols[i];
        if (!v.journal) continue;
        for (;;) {
            READ_USN_JOURNAL_DATA rd{v.next, 0x100 | 0x200 | 0x2000, FALSE, 0, 0, v.journal};
            DWORD got;
            if (!DeviceIoControl(v.h, FSCTL_READ_USN_JOURNAL, &rd, sizeof rd, buf.data(), (DWORD)buf.size(), &got, nullptr)) return false;
            if (got <= 8) break;
            std::lock_guard<std::mutex> lk(g_mu);
            for (BYTE *p = buf.data() + 8, *end = buf.data() + got; p < end;) {
                auto* r = (USN_RECORD*)p;
                if (!r->RecordLength) break;
                if (r->MajorVersion == 2) {
                    if (r->Reason & 0x200) Remove((uint8_t)i, r->FileReferenceNumber);
                    else Upsert((uint8_t)i, r->FileReferenceNumber, r->ParentFileReferenceNumber, (const WCHAR*)((BYTE*)r + r->FileNameOffset),
                                r->FileNameLength / 2, (r->FileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0);
                }
                p += r->RecordLength;
            }
            v.next = *(USN*)buf.data();
        }
    }
    return true;
}

// ---- search (case-insensitive UTF-8 match; ASCII fast path)
static inline char LowerByte(unsigned char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : (char)c; }

static int Find(const char* n, int len, const std::string& q) {
    int ql = (int)q.size();
    if (len < ql) return -1;
    char q0 = q[0];
    for (int i = 0; i + ql <= len; i++) {
        if (LowerByte((unsigned char)n[i]) != q0) continue;
        int k = 1;
        while (k < ql && LowerByte((unsigned char)n[i + k]) == q[k]) k++;
        if (k == ql) return i;
    }
    return -1;
}

struct Hit { const char* name; uint16_t len; uint64_t parent; uint8_t drive; };

static bool Lookup(uint8_t drive, uint64_t id, Hit& h) {
    uint64_t k = MakeKey(drive, id);
    const E* e = nullptr;
    if (auto it = g_xi.find(k); it != g_xi.end()) e = &g_extra[it->second];
    else if (!g_hide.count(k)) {
        E key{id, 0, 0, 0, 0, drive};
        auto it2 = std::lower_bound(g_main.begin(), g_main.end(), key, Less);
        if (it2 != g_main.end() && it2->id == id && it2->drive == drive) e = &*it2;
    }
    if (!e) return false;
    h = {g_pool.data() + e->off, e->len, e->parent, e->drive};
    return true;
}

static std::wstring PathOf(const E& e) {
    std::wstring p = FromUtf8(g_pool.data() + e.off, e.len);
    uint64_t parent = e.parent;
    for (int guard = 0; guard < 64; guard++) {
        Hit h;
        if (!Lookup(e.drive, parent, h)) break;
        p = FromUtf8(h.name, h.len) + L"\\" + p;
        parent = h.parent;
    }
    return std::wstring(1, g_vols[e.drive].letter) + L":\\" + p;
}

static std::wstring Search(const std::wstring& req) {
    size_t tab = req.find(L'\t');
    if (tab == std::wstring::npos) return L"";
    int max = std::clamp(_wtoi(req.substr(0, tab).c_str()), 1, 20);
    std::vector<std::string> terms;
    for (size_t i = tab + 1; i < req.size();) {
        size_t j = req.find(L' ', i);
        if (j == std::wstring::npos) j = req.size();
        if (j > i) {
            std::wstring wt = req.substr(i, j - i);
            for (auto& c : wt) c = (WCHAR)towlower(c);
            terms.push_back(ToUtf8(wt.data(), (int)wt.size()));
        }
        i = j + 1;
    }
    if (terms.empty()) return L"";
    struct C { int rank; uint16_t len; const E* e; };
    std::vector<C> c;
    auto by = [](const C& a, const C& b) { return a.rank != b.rank ? a.rank < b.rank : a.len < b.len; };
    std::lock_guard<std::mutex> lk(g_mu);
    auto test = [&](const E& e) {
        if (e.flags & 2) return;
        const char* n = g_pool.data() + e.off;
        if (n[0] == '$') return;
        int first = -1;
        for (size_t t = 0; t < terms.size(); t++) {
            int p = Find(n, e.len, terms[t]);
            if (p < 0) return;
            if (!t) first = p;
        }
        int rank = first == 0 ? (e.len == terms[0].size() ? 0 : 1) : !isalnum((unsigned char)n[first - 1]) ? 2 : 3;
        c.push_back({rank, e.len, &e});
        if (c.size() >= 1024) { std::partial_sort(c.begin(), c.begin() + 48, c.end(), by); c.resize(48); }
    };
    for (auto& e : g_main) {
        size_t before = c.size();
        test(e);
        if (c.size() > before && !g_hide.empty() && g_hide.count(MakeKey(e.drive, e.id))) c.pop_back();
    }
    for (auto& e : g_extra) test(e);
    std::sort(c.begin(), c.end(), by);
    if (c.size() > 48) c.resize(48);
    struct R { int score; std::wstring path; };
    std::vector<R> r;
    for (auto& x : c) {
        std::wstring p = PathOf(*x.e), lp = p;
        for (auto& ch : lp) ch = (WCHAR)towlower(ch);
        int pen = 0;
        for (PCWSTR bad : {L"\\windows\\", L"\\appdata\\", L"\\program files", L"\\programdata\\", L"\\$"}) if (lp.find(bad) != std::wstring::npos) pen += 2;
        r.push_back({x.rank + pen, p});
    }
    std::stable_sort(r.begin(), r.end(), [](const R& a, const R& b) { return a.score < b.score; });
    std::wstring out;
    for (int i = 0; i < (int)r.size() && i < max; i++) out += r[i].path + L"\n";
    return out;
}

// ---- pipe server: only the user that started this helper may connect
static void Serve() {
    std::wstring sddl;
    HANDLE tok = nullptr;
    OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok);
    DWORD sz = 0;
    GetTokenInformation(tok, TokenUser, nullptr, 0, &sz);
    std::vector<BYTE> tu(sz);
    LPWSTR sid = nullptr;
    if (!GetTokenInformation(tok, TokenUser, tu.data(), sz, &sz) || !ConvertSidToStringSidW(((TOKEN_USER*)tu.data())->User.Sid, &sid)) return;
    sddl = std::wstring(L"D:(A;;GA;;;") + sid + L")";
    LocalFree(sid);
    CloseHandle(tok);
    SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, FALSE};
    ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &sa.lpSecurityDescriptor, nullptr);
    for (bool first = true;; first = false) {
        HANDLE p = CreateNamedPipeW(kPipe, PIPE_ACCESS_DUPLEX | (first ? FILE_FLAG_FIRST_PIPE_INSTANCE : 0),
                                    PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS, 1, 65536, 65536, 0, &sa);
        if (p == INVALID_HANDLE_VALUE) { if (first) return; Sleep(500); continue; }
        if (ConnectNamedPipe(p, nullptr) || GetLastError() == ERROR_PIPE_CONNECTED) {
            WCHAR in[1024];
            DWORD n = 0;
            if (ReadFile(p, in, sizeof in - 2, &n, nullptr)) {
                in[n / 2] = 0;
                std::wstring out = Search(in);
                if (out.size() > 30000) out.resize(30000);
                DWORD w;
                WriteFile(p, out.c_str(), (DWORD)(out.size() * 2), &w, nullptr);
                FlushFileBuffers(p);
            }
        }
        DisconnectNamedPipe(p);
        CloseHandle(p);
    }
}

// ---- logon task
static void RunWait(std::wstring cmd) {
    STARTUPINFOW si{sizeof si};
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 60000);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

static void Install() {
    WCHAR exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    RunWait(std::wstring(L"powershell.exe -NoProfile -Command \"$u=[Security.Principal.WindowsIdentity]::GetCurrent().Name; "
                         L"$a=New-ScheduledTaskAction -Execute '") + exe + L"'; $t=New-ScheduledTaskTrigger -AtLogOn -User $u; "
            L"$s=New-ScheduledTaskSettingsSet -ExecutionTimeLimit ([TimeSpan]::Zero) -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries; "
            L"$p=New-ScheduledTaskPrincipal -UserId $u -RunLevel Highest -LogonType Interactive; "
            L"Register-ScheduledTask FrameShellIndex -Action $a -Trigger $t -Settings $s -Principal $p -Force | Out-Null; Start-ScheduledTask FrameShellIndex\"");
}

static void Uninstall() {
    RunWait(L"powershell.exe -NoProfile -Command \"Unregister-ScheduledTask FrameShellIndex -Confirm:$false -ErrorAction SilentlyContinue\"");
    RunWait(L"taskkill.exe /f /im fsindex.exe /fi \"PID ne " + std::to_wstring(GetCurrentProcessId()) + L"\"");
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR cmd, int) {
    if (!wcscmp(cmd, L"/install")) { Install(); return 0; }
    if (!wcscmp(cmd, L"/remove")) { Uninstall(); return 0; }
    HANDLE mx = CreateMutexW(nullptr, TRUE, L"Global\\FrameShellIndexHelper");
    if (!mx || GetLastError() == ERROR_ALREADY_EXISTS) return 0;
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
    ScanAll();
    std::thread(Serve).detach();
    for (;;) {
        Sleep(2000);
        bool ok = Tail();
        size_t extra, dead;
        {
            std::lock_guard<std::mutex> lk(g_mu);
            extra = g_extra.size();
            dead = g_deadBytes;
        }
        if (!ok) ScanAll();
        else if (extra > 25000 || dead > (4u << 20)) Compact();
    }
}
