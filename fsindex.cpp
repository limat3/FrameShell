// fsindex.exe: the file index helper of FrameShell. It runs as administrator (a scheduled task started at logon), reads the NTFS file table
// of every fixed drive once, follows the change journal to stay current, and answers search requests from FrameShell over a private pipe
// that only the same user can open. Request: "<max>\t<words>" (UTF-16); reply: matching paths, one per line.
//   fsindex.exe /install   (elevated) registers the logon task and starts it     fsindex.exe /remove   (elevated) removes both
// shortcut: drives present at start only, the index is not saved (rescan takes about 3 s), the pipe name can be squatted by a local process
// that starts before this one.
#include <windows.h>
#include <sddl.h>
#include <winioctl.h>
#include <algorithm>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <vector>

struct E { ULONGLONG id, parent; DWORD off; WORD len; BYTE flags, drive; };  // flags: 1 folder, 2 dead
typedef std::pair<int, ULONGLONG> Key;
struct Vol { WCHAR letter; HANDLE h; DWORDLONG journal; USN next; };

static std::vector<E> g_main, g_extra;  // the scan, and what changed since (a later entry replaces an earlier one)
static std::vector<WCHAR> g_pool;
static std::map<Key, size_t> g_xi;      // id -> live entry in g_extra
static std::set<Key> g_hide;            // ids whose entry in g_main is deleted or replaced
static std::vector<Vol> g_vols;
static std::mutex g_mu;
static const WCHAR kPipe[] = L"\\\\.\\pipe\\FrameShellIndex";

static bool Less(const E& a, const E& b) { return a.drive != b.drive ? a.drive < b.drive : a.id < b.id; }

static void Put(std::vector<E>& v, std::vector<WCHAR>& pool, int drive, ULONGLONG id, ULONGLONG parent, const WCHAR* n, int len, bool dir) {
    v.push_back({id, parent, (DWORD)pool.size(), (WORD)len, (BYTE)(dir ? 1 : 0), (BYTE)drive});
    pool.insert(pool.end(), n, n + len);
}

static void ScanVolume(std::vector<E>& e, std::vector<WCHAR>& pool, Vol& v, int di) {
    std::vector<BYTE> buf(1 << 20);
    DWORD got;
    USN_JOURNAL_DATA jd{};
    if (DeviceIoControl(v.h, FSCTL_QUERY_USN_JOURNAL, nullptr, 0, &jd, sizeof jd, &got, nullptr)) { v.journal = jd.UsnJournalID; v.next = jd.NextUsn; }  // before the scan, so nothing is missed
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

static void ScanAll() {
    std::vector<E> e;
    std::vector<WCHAR> pool;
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
        ScanVolume(e, pool, v, (int)vols.size());
        vols.push_back(v);
    }
    std::sort(e.begin(), e.end(), Less);
    e.shrink_to_fit();
    pool.shrink_to_fit();
    std::lock_guard<std::mutex> lk(g_mu);
    for (auto& v : g_vols) CloseHandle(v.h);
    g_main.swap(e);
    g_pool.swap(pool);
    g_vols.swap(vols);
    g_extra.clear();
    g_xi.clear();
    g_hide.clear();
}

// ---- change journal
static void Upsert(int d, ULONGLONG id, ULONGLONG parent, const WCHAR* n, int len, bool dir) {
    Key k(d, id);
    if (auto it = g_xi.find(k); it != g_xi.end()) g_extra[it->second].flags |= 2;
    g_hide.insert(k);
    Put(g_extra, g_pool, d, id, parent, n, len, dir);
    g_xi[k] = g_extra.size() - 1;
}

static void Remove(int d, ULONGLONG id) {
    Key k(d, id);
    if (auto it = g_xi.find(k); it != g_xi.end()) { g_extra[it->second].flags |= 2; g_xi.erase(it); }
    g_hide.insert(k);
}

static bool Tail() {  // false: the journal cannot be followed any more, scan again
    static std::vector<BYTE> buf(1 << 16);
    for (size_t i = 0; i < g_vols.size(); i++) {
        Vol& v = g_vols[i];
        if (!v.journal) continue;
        for (;;) {
            READ_USN_JOURNAL_DATA rd{v.next, 0x100 | 0x200 | 0x2000, FALSE, 0, 0, v.journal};  // created, deleted, renamed to
            DWORD got;
            if (!DeviceIoControl(v.h, FSCTL_READ_USN_JOURNAL, &rd, sizeof rd, buf.data(), (DWORD)buf.size(), &got, nullptr)) return false;
            if (got <= 8) break;
            std::lock_guard<std::mutex> lk(g_mu);
            for (BYTE *p = buf.data() + 8, *end = buf.data() + got; p < end;) {
                auto* r = (USN_RECORD*)p;
                if (!r->RecordLength) break;
                if (r->MajorVersion == 2) {
                    if (r->Reason & 0x200) Remove((int)i, r->FileReferenceNumber);
                    else Upsert((int)i, r->FileReferenceNumber, r->ParentFileReferenceNumber, (const WCHAR*)((BYTE*)r + r->FileNameOffset),
                                r->FileNameLength / 2, (r->FileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0);
                }
                p += r->RecordLength;
            }
            v.next = *(USN*)buf.data();
        }
    }
    return true;
}

// ---- search
static int Find(const WCHAR* n, int len, const std::wstring& q) {  // position of q (already lower case) in n, ignoring case
    int ql = (int)q.size();
    if (len < ql) return -1;
    auto lw = [](WCHAR c) -> WCHAR { return c < 128 ? (c >= 'A' && c <= 'Z' ? c + 32 : c) : (WCHAR)towlower(c); };
    for (int i = 0; i + ql <= len; i++) {
        if (lw(n[i]) != q[0]) continue;
        int k = 1;
        while (k < ql && lw(n[i + k]) == q[k]) k++;
        if (k == ql) return i;
    }
    return -1;
}

struct Hit { const WCHAR* name; WORD len; ULONGLONG parent; int drive; };

static bool Lookup(const Key& k, Hit& h) {  // the live entry of an id: the changes first, then the scan
    const E* e = nullptr;
    if (auto it = g_xi.find(k); it != g_xi.end()) e = &g_extra[it->second];
    else if (!g_hide.count(k)) {
        E key{k.second, 0, 0, 0, 0, (BYTE)k.first};
        auto it2 = std::lower_bound(g_main.begin(), g_main.end(), key, Less);
        if (it2 != g_main.end() && it2->id == k.second && it2->drive == k.first) e = &*it2;
    }
    if (!e) return false;
    h = {g_pool.data() + e->off, e->len, e->parent, e->drive};
    return true;
}

static std::wstring PathOf(const E& e) {
    std::wstring p(g_pool.data() + e.off, e.len);
    ULONGLONG parent = e.parent;
    for (int guard = 0; guard < 64; guard++) {
        Hit h;
        if (!Lookup(Key(e.drive, parent), h)) break;
        p = std::wstring(h.name, h.len) + L"\\" + p;
        parent = h.parent;
    }
    return std::wstring(1, g_vols[e.drive].letter) + L":\\" + p;
}

static std::wstring Search(const std::wstring& req) {
    size_t tab = req.find(L'\t');
    if (tab == std::wstring::npos) return L"";
    int max = std::clamp(_wtoi(req.substr(0, tab).c_str()), 1, 20);
    std::vector<std::wstring> terms;
    for (size_t i = tab + 1; i < req.size();) {
        size_t j = req.find(L' ', i);
        if (j == std::wstring::npos) j = req.size();
        if (j > i) { std::wstring t = req.substr(i, j - i); for (auto& c : t) c = (WCHAR)towlower(c); terms.push_back(t); }
        i = j + 1;
    }
    if (terms.empty()) return L"";
    struct C { int rank; WORD len; const E* e; };
    std::vector<C> c;
    auto by = [](const C& a, const C& b) { return a.rank != b.rank ? a.rank < b.rank : a.len < b.len; };
    std::lock_guard<std::mutex> lk(g_mu);
    auto test = [&](const E& e) {
        if (e.flags & 2) return;
        const WCHAR* n = g_pool.data() + e.off;
        if (n[0] == L'$') return;
        int first = -1;
        for (size_t t = 0; t < terms.size(); t++) {
            int p = Find(n, e.len, terms[t]);
            if (p < 0) return;
            if (!t) first = p;
        }
        int rank = first == 0 ? (e.len == terms[0].size() ? 0 : 1) : !iswalnum(n[first - 1]) ? 2 : 3;
        c.push_back({rank, e.len, &e});
        if (c.size() >= 1024) { std::partial_sort(c.begin(), c.begin() + 48, c.end(), by); c.resize(48); }
    };
    for (auto& e : g_main) {
        // the cheap name test comes first; the hidden-id lookup only for names that match
        size_t before = c.size();
        test(e);
        if (c.size() > before && !g_hide.empty() && g_hide.count(Key(e.drive, e.id))) c.pop_back();
    }
    for (auto& e : g_extra) test(e);
    std::sort(c.begin(), c.end(), by);
    if (c.size() > 48) c.resize(48);
    struct R { int score; std::wstring path; };
    std::vector<R> r;
    for (auto& x : c) {
        std::wstring p = PathOf(*x.e), lp = p;
        for (auto& ch : lp) ch = (WCHAR)towlower(ch);
        int pen = 0;  // system and program files are rarely what is meant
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
    // No time limit (the default stops a task after 3 days), runs on battery, highest rights so it can read the file table
    RunWait(std::wstring(L"powershell.exe -NoProfile -Command \"$u=[Security.Principal.WindowsIdentity]::GetCurrent().Name; "
                         L"$a=New-ScheduledTaskAction -Execute '") + exe + L"'; $t=New-ScheduledTaskTrigger -AtLogOn -User $u; "
            L"$s=New-ScheduledTaskSettingsSet -ExecutionTimeLimit ([TimeSpan]::Zero) -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries; "
            L"$p=New-ScheduledTaskPrincipal -UserId $u -RunLevel Highest -LogonType Interactive; "
            L"Register-ScheduledTask FrameShellIndex -Action $a -Trigger $t -Settings $s -Principal $p -Force | Out-Null; Start-ScheduledTask FrameShellIndex\"");
}

static void Uninstall() {
    RunWait(L"powershell.exe -NoProfile -Command \"Unregister-ScheduledTask FrameShellIndex -Confirm:$false -ErrorAction SilentlyContinue\"");
    WCHAR me[MAX_PATH];
    GetModuleFileNameW(nullptr, me, MAX_PATH);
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
        bool ok;
        { ok = Tail(); }
        size_t extra;
        { std::lock_guard<std::mutex> lk(g_mu); extra = g_extra.size(); }
        if (!ok || extra > 100000) ScanAll();  // the journal wrapped, or too many changes to keep patching
    }
}
