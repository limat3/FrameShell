// Prototype for a built-in file index: measures scan time, memory, CPU and search speed.
//   mftscan.exe mft  <out.txt>   reads the NTFS file table of every fixed drive (needs administrator)
//   mftscan.exe walk <out.txt>   walks the folders of every fixed drive (no administrator, what a non-elevated app can do)
#include <windows.h>
#include <winioctl.h>
#include <psapi.h>
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

struct E { ULONGLONG id, parent; DWORD off; WORD len; BYTE dir, drive; };
static std::vector<E> g_e;
static std::vector<WCHAR> g_pool;
static ULONGLONG g_walkId;

static void Add(ULONGLONG id, ULONGLONG parent, const WCHAR* n, int len, bool dir, BYTE drive) {
    g_e.push_back({id, parent, (DWORD)g_pool.size(), (WORD)len, (BYTE)dir, drive});
    g_pool.insert(g_pool.end(), n, n + len);
}

static bool ScanMft(WCHAR letter, BYTE di) {
    WCHAR path[] = L"\\\\.\\X:";
    path[4] = letter;
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    MFT_ENUM_DATA med{0, 0, MAXLONGLONG};
    std::vector<BYTE> buf(1 << 20);
    DWORD got;
    while (DeviceIoControl(h, FSCTL_ENUM_USN_DATA, &med, sizeof med, buf.data(), (DWORD)buf.size(), &got, nullptr)) {
        if (got <= 8) break;
        med.StartFileReferenceNumber = *(ULONGLONG*)buf.data();
        BYTE *p = buf.data() + 8, *end = buf.data() + got;
        while (p < end) {
            auto* r = (USN_RECORD*)p;
            if (!r->RecordLength) break;
            if (r->MajorVersion == 2)
                Add(r->FileReferenceNumber, r->ParentFileReferenceNumber, (const WCHAR*)((BYTE*)r + r->FileNameOffset), r->FileNameLength / 2,
                    (r->FileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0, di);
            p += r->RecordLength;
        }
    }
    CloseHandle(h);
    return true;
}

static void Walk(const std::wstring& dir, ULONGLONG dirId, BYTE di) {
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileExW((dir + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.cFileName[0] == L'.' && (!fd.cFileName[1] || (fd.cFileName[1] == L'.' && !fd.cFileName[2]))) continue;
        bool d = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        ULONGLONG id = ++g_walkId;
        Add(id, dirId, fd.cFileName, (int)wcslen(fd.cFileName), d, di);
        if (d && !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) Walk(dir + L"\\" + fd.cFileName, id, di);
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

static bool Less(const E& a, const E& b) { return a.drive != b.drive ? a.drive < b.drive : a.id < b.id; }

static std::wstring PathOf(const E& e, std::vector<WCHAR>& letters) {
    std::wstring p(g_pool.data() + e.off, e.len);
    const E* cur = &e;
    for (int guard = 0; guard < 64; guard++) {
        E key{cur->parent, 0, 0, 0, 0, cur->drive};
        auto it = std::lower_bound(g_e.begin(), g_e.end(), key, Less);
        if (it == g_e.end() || it->id != key.id || it->drive != key.drive) break;
        p = std::wstring(g_pool.data() + it->off, it->len) + L"\\" + p;
        cur = &*it;
    }
    return std::wstring(1, letters[e.drive]) + L":\\" + p;
}

static bool Has(const E& e, const std::wstring& q) {  // case-insensitive substring
    const WCHAR* n = g_pool.data() + e.off;
    if (e.len < q.size()) return false;
    for (size_t i = 0; i + q.size() <= e.len; i++) {
        size_t k = 0;
        while (k < q.size() && towlower(n[i + k]) == q[k]) k++;
        if (k == q.size()) return true;
    }
    return false;
}

static double Cpu() {
    FILETIME c, e, k, u;
    GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u);
    return (((ULONGLONG)k.dwHighDateTime << 32 | k.dwLowDateTime) + ((ULONGLONG)u.dwHighDateTime << 32 | u.dwLowDateTime)) / 1e7;
}

static void Mem(const char* tag) {
    PROCESS_MEMORY_COUNTERS m{sizeof(m)};
    GetProcessMemoryInfo(GetCurrentProcess(), &m, sizeof m);
    printf("%s: working set %.1f MB, peak %.1f MB, CPU so far %.2f s\n", tag, m.WorkingSetSize / 1048576.0, m.PeakWorkingSetSize / 1048576.0, Cpu());
}

int wmain(int argc, wchar_t** argv) {
    if (argc < 3) return 2;
    bool mft = !wcscmp(argv[1], L"mft");
    FILE* f = nullptr;
    _wfreopen_s(&f, argv[2], L"w", stdout);
    setvbuf(stdout, nullptr, _IONBF, 0);
    printf("mode: %s\n", mft ? "mft (administrator)" : "walk (no administrator)");
    std::vector<WCHAR> letters;
    for (WCHAR c = L'A'; c <= L'Z'; c++) {
        WCHAR root[] = {c, L':', L'\\', 0}, fs[32] = L"";
        if (GetDriveTypeW(root) != DRIVE_FIXED) continue;
        GetVolumeInformationW(root, nullptr, 0, nullptr, nullptr, nullptr, fs, 32);
        if (wcscmp(fs, L"NTFS")) { printf("%lc: skipped (%ls)\n", c, fs); continue; }
        BYTE di = (BYTE)letters.size();
        letters.push_back(c);
        size_t before = g_e.size();
        ULONGLONG t0 = GetTickCount64();
        bool ok = true;
        if (mft) ok = ScanMft(c, di);
        else Walk(std::wstring(1, c) + L":", 0, di);
        printf("%lc: %s %zu entries in %.1f s\n", c, ok ? "ok" : "FAILED (no access)", g_e.size() - before, (GetTickCount64() - t0) / 1000.0);
    }
    std::sort(g_e.begin(), g_e.end(), Less);
    printf("total %zu entries, names %.1f MB, table %.1f MB (%zu bytes per entry)\n", g_e.size(), g_pool.size() * 2 / 1048576.0,
           g_e.size() * sizeof(E) / 1048576.0, sizeof(E));
    Mem("after scan");
    const wchar_t* qs[] = {L"report", L"invoice", L"frameshell", L"pdf", L"a", L"windows.exe", L"zzzzzz"};
    for (auto q : qs) {
        ULONGLONG t0 = GetTickCount64();
        LARGE_INTEGER a, b, fq;
        QueryPerformanceFrequency(&fq);
        QueryPerformanceCounter(&a);
        std::wstring lq = q;
        for (auto& c : lq) c = towlower(c);
        int found = 0;
        std::wstring first;
        for (auto& e : g_e)
            if (Has(e, lq) && found++ == 0) first = PathOf(e, letters);
        QueryPerformanceCounter(&b);
        printf("query '%ls': %.1f ms, %d matches, first: %ls\n", q, (b.QuadPart - a.QuadPart) * 1000.0 / fq.QuadPart, found, first.c_str());
        (void)t0;
    }
    double c0 = Cpu();
    Sleep(5000);
    printf("idle 5 s: CPU used %.3f s\n", Cpu() - c0);
    Mem("end");
    return 0;
}
