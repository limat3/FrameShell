// ---- restart and update from GitHub releases (standalone only)
#include "version.h"
static const char kVersion[] = FS_VERSION;  // set in version.h with each GitHub release; the update check compares it with the latest tag
static const WCHAR kRepoUrl[] = L"https://github.com/limat3/";  // the repo was renamed once; GitHub redirects, so trust the account
static HWND g_trayWnd;
static std::wstring g_updUrl, g_updTag;
static bool g_updManual;
static ULONGLONG g_updSize;  // size of the release zip, from the GitHub answer
enum { WM_RESTART = WM_APP + 23, WM_CHECKUPD = WM_APP + 24, WM_UPDRES = WM_APP + 25, WM_QUITNOW = WM_APP + 26 };

static void RunHidden(std::wstring cmd, bool wait) {
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) return;
    if (wait) WaitForSingleObject(pi.hProcess, 120000);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
}

static void RestartSelf() {  // the old copy has to exit first so the single-instance mutex is free
    WCHAR exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    RunHidden(L"cmd.exe /c ping -n 3 127.0.0.1 >nul & start \"\" \"" + std::wstring(exe) + L"\"", false);
    PostQuitMessage(0);
}

static bool Download(const std::wstring& url, const std::wstring& file) {
    HMODULE m = LoadLibraryW(L"urlmon.dll");
    if (!m) return false;
    typedef HRESULT(WINAPI * Fn)(void*, LPCWSTR, LPCWSTR, DWORD, void*);
    Fn fn = (Fn)GetProcAddress(m, "URLDownloadToFileW");
    DeleteFileW(file.c_str());
    bool ok = fn && fn(nullptr, url.c_str(), file.c_str(), 0, nullptr) == S_OK;
    FreeLibrary(m);
    return ok;
}

static std::string JsonStr(const std::string& s, size_t from, const char* key) {  // the first "key": "value" after from
    size_t p = s.find(key, from);
    if (p == std::string::npos) return "";
    p = s.find('"', s.find(':', p));
    size_t e = p == std::string::npos ? p : s.find('"', p + 1);
    return e == std::string::npos ? "" : s.substr(p + 1, e - p - 1);
}

static bool NewerThanMe(const char* tag) {
    auto parts = [](const char* s) {
        std::vector<int> v;
        if (*s == 'v' || *s == 'V') s++;
        while (*s) { v.push_back(atoi(s)); while (*s && *s != '.') s++; if (*s == '.') s++; }
        v.resize(4);
        return v;
    };
    return parts(tag) > parts(kVersion);
}

static std::wstring TempDir() {
    WCHAR t[MAX_PATH];
    GetTempPathW(MAX_PATH, t);
    return t;
}

static DWORD WINAPI CheckThread(LPVOID) {
    int res = -1;  // -1 could not reach GitHub, 0 up to date, 1 a newer release
    std::wstring js = TempDir() + L"sidebar-latest.json";
    if (Download(L"https://api.github.com/repos/limat3/FrameShell/releases/latest?t=" + std::to_wstring(GetTickCount64()), js)) {
        std::string s;
        if (FILE* f = _wfopen(js.c_str(), L"rb")) {
            char b[4096];
            size_t n;
            while ((n = fread(b, 1, sizeof b, f)) > 0) s.append(b, n);
            fclose(f);
        }
        std::string tag = JsonStr(s, 0, "\"tag_name\""), url;
        for (size_t p = 0; (p = s.find("\"browser_download_url\"", p)) != std::string::npos; p += 10) {
            std::string u = JsonStr(s, p, "\"browser_download_url\"");
            if (u.size() > 4 && u.compare(u.size() - 4, 4, ".zip") == 0) {
                url = u;
                size_t q = s.rfind("\"size\"", p);  // "size" comes before the download url inside the same asset
                g_updSize = q == std::string::npos ? 0 : (ULONGLONG)atoll(s.c_str() + s.find(':', q) + 1);
                break;
            }
        }
        if (!tag.empty()) {
            res = NewerThanMe(tag.c_str()) && !url.empty() ? 1 : 0;
            g_updTag.assign(tag.begin(), tag.end());
            g_updUrl.assign(url.begin(), url.end());
        }
    }
    PostMessageW(g_trayWnd, WM_UPDRES, res, 0);
    return 0;
}

static void CheckForUpdate(bool manual) {
    g_updManual = manual;
    if (HANDLE t = CreateThread(nullptr, 0, CheckThread, nullptr, 0, nullptr)) CloseHandle(t);
}

// ---- progress window shown while the update downloads and installs
static HWND g_prog;
static int g_progPct;
static const WCHAR* g_progTxt = L"";
static std::wstring g_progZip;
static ULONGLONG g_progT0;
enum { WM_PROG = WM_APP + 30, WM_PROGEND = WM_APP + 31 };

static void Prog(int pct, const WCHAR* txt) {  // called from the worker thread
    g_progPct = pct;
    g_progTxt = txt;
    PostMessageW(g_prog, WM_PROG, 0, 0);
}

static LRESULT CALLBACK ProgProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_PROG:
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    case WM_TIMER:
        if (g_progPct < 60 && g_progTxt[0] == L'D') {  // downloading: the file size when it grows, else a slow creep so the bar never looks stuck
            int real = 0, creep = (int)(55.0 * (1.0 - exp(-(double)(GetTickCount64() - g_progT0) / 6000.0)));
            WIN32_FILE_ATTRIBUTE_DATA d;
            if (g_updSize && GetFileAttributesExW(g_progZip.c_str(), GetFileExInfoStandard, &d))
                real = (int)std::min<ULONGLONG>((((ULONGLONG)d.nFileSizeHigh << 32) | d.nFileSizeLow) * 60 / g_updSize, 60);
            g_progPct = std::max({g_progPct, real, creep});
            InvalidateRect(h, nullptr, FALSE);
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        RECT rc;
        GetClientRect(h, &rc);
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
        HGDIOBJ old = SelectObject(mem, bmp);
        HBRUSH bg = CreateSolidBrush(RGB(249, 249, 249)), track = CreateSolidBrush(RGB(222, 222, 222)), fill = CreateSolidBrush(RGB(0, 120, 212));
        FillRect(mem, &rc, bg);
        RECT t{24, 54, rc.right - 24, 62};
        FillRect(mem, &t, track);
        RECT f = t;
        f.right = t.left + (t.right - t.left) * std::clamp(g_progPct, 0, 100) / 100;
        FillRect(mem, &f, fill);
        HFONT font = CreateFontW(-16, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI"), of = (HFONT)SelectObject(mem, font);
        SetBkMode(mem, TRANSPARENT);
        SetTextColor(mem, RGB(32, 32, 32));
        RECT r1{24, 18, rc.right - 24, 46};
        DrawTextW(mem, (std::wstring(L"FrameShell ") + g_updTag).c_str(), -1, &r1, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        SetTextColor(mem, RGB(96, 96, 96));
        RECT r2{24, 70, rc.right - 80, 98};
        DrawTextW(mem, g_progTxt, -1, &r2, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        WCHAR pc[8];
        swprintf_s(pc, L"%d%%", std::clamp(g_progPct, 0, 100));
        RECT r3{rc.right - 80, 70, rc.right - 24, 98};
        DrawTextW(mem, pc, -1, &r3, DT_RIGHT | DT_SINGLELINE | DT_VCENTER);
        SelectObject(mem, of);
        DeleteObject(font);
        BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
        DeleteObject(bg); DeleteObject(track); DeleteObject(fill);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_ERASEBKGND: return 1;
    case WM_CLOSE: return 0;  // an update cannot be cancelled half way
    case WM_PROGEND: DestroyWindow(h); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI UpdWork(LPVOID);

// Shows the progress window and runs the update on a second thread, so the window keeps painting during the downloads.
static DWORD WINAPI ApplyThread(LPVOID) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = ProgProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"FsUpdProg";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    RECT r{0, 0, 420, 118};
    AdjustWindowRect(&r, WS_CAPTION | WS_SYSMENU, FALSE);
    int w = r.right - r.left, h = r.bottom - r.top;
    g_progPct = 0;
    g_progTxt = L"Preparing...";
    g_progT0 = GetTickCount64();
    g_prog = CreateWindowExW(WS_EX_TOPMOST, L"FsUpdProg", L"FrameShell update", WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
                             (GetSystemMetrics(SM_CXSCREEN) - w) / 2, (GetSystemMetrics(SM_CYSCREEN) - h) / 2, w, h, nullptr, nullptr, wc.hInstance, nullptr);
    SetTimer(g_prog, 1, 100, nullptr);
    if (HANDLE t = CreateThread(nullptr, 0, UpdWork, nullptr, 0, nullptr)) CloseHandle(t);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    UnregisterClassW(L"FsUpdProg", wc.hInstance);
    return 0;
}

// Downloads the release zip, unpacks the folder for this CPU, and lets a small script copy it over this exe once it has quit.
static DWORD WINAPI UpdWork(LPVOID) {
    std::wstring d = TempDir() + L"sidebar-update\\", exe = ShimDir();
    const WCHAR* sub =
#if defined(__aarch64__) || defined(_M_ARM64)
        L"frameshell-arm64";
#elif defined(__x86_64__) || defined(_M_X64)
        L"frameshell-x64";
#else
        L"frameshell-x86";
#endif
    RunHidden(L"cmd.exe /c rd /s /q \"" + d + L"\" & mkdir \"" + d + L"\"", true);
    g_progZip = d + L"u.zip";
    Prog(1, L"Downloading the update...");
    auto exists = [](const std::wstring& f) { return GetFileAttributesW(f.c_str()) != INVALID_FILE_ATTRIBUTES; };
    std::wstring src = d + sub + L"\\", zip = d + L"u.zip";
    bool ok = g_updUrl.rfind(kRepoUrl, 0) == 0;  // only ever fetches from this repo
    // Each step has a second way in case the first is missing or blocked: URLDownloadToFile or curl.exe, PowerShell or tar.exe.
    if (ok && !Download(g_updUrl, zip)) {
        RunHidden(L"curl.exe -L -s -o \"" + zip + L"\" \"" + g_updUrl + L"\"", true);
        ok = exists(zip);
    }
    const WCHAR* step = L"downloaded";
    if (ok) {
        step = L"unpacked";
        Prog(60, L"Unpacking...");
        RunHidden(L"powershell.exe -NoProfile -Command \"Expand-Archive -LiteralPath '" + zip + L"' -DestinationPath '" + d + L"' -Force\"", true);
        if (!exists(src + L"frameshell.exe")) RunHidden(L"tar.exe -xf \"" + zip + L"\" -C \"" + d + L"\"", true);
    }
    if (!ok || !exists(src + L"frameshell.exe")) {
        PostMessageW(g_prog, WM_PROGEND, 0, 0);
        MessageBoxW(nullptr, (std::wstring(L"The update could not be ") + step + L". Nothing was changed.").c_str(), L"FrameShell update", MB_OK | MB_ICONWARNING | MB_SETFOREGROUND);
        return 0;
    }
    Prog(85, L"Installing...");
    std::wstring bat = d + L"u.cmd";
    // Waits until the old exe is free (it can take longer than a few seconds to exit; after 8 tries it is closed by force), then copies.
    // A copy that still fails (e.g. a folder that needs administrator rights) says so and starts the old version again.
    std::wstring s = L"\"" + src, e = L"\"" + exe;
    std::wstring script =
        L"@echo off\nset n=0\n:wait\nping -n 2 127.0.0.1 >nul\nset /a n+=1\n"
        L"copy /y " + s + L"frameshell.exe\" " + e + L"frameshell.exe\" >nul 2>&1 && goto ok\n"
        L"if %n% geq 15 goto fail\nif %n% equ 8 taskkill /f /im frameshell.exe >nul 2>&1\ngoto wait\n"
        L":ok\nset k=0\n:sl\ntaskkill /f /im settings.exe >nul 2>&1\nping -n 2 127.0.0.1 >nul\n"  // an open settings window locks settings.exe
        L"copy /y " + s + L"settings.exe\" " + e + L"settings.exe\" >nul 2>&1 && goto sd\nset /a k+=1\nif %k% lss 8 goto sl\n:sd\n"
        L"if exist " + s + L"fsindex.exe\" (taskkill /f /im fsindex.exe >nul 2>&1 & ping -n 2 127.0.0.1 >nul & copy /y " + s + L"fsindex.exe\" " + e + L"fsindex.exe\" >nul 2>&1)\n"  // the helper is started again by FrameShell
        L"del /q " + e + L"sidebar.exe\" 2>nul\n"  // sidebar.exe is the old name
        L"start \"\" " + e + L"frameshell.exe\"\nexit /b\n"
        L":fail\npowershell -NoProfile -Command \"Add-Type -AssemblyName PresentationFramework; [void][Windows.MessageBox]::Show("
        L"'The update could not replace FrameShell. Close it and run it again, or move FrameShell to a folder that does not need administrator rights.','FrameShell update')\"\n"
        L"start \"\" " + e + L"frameshell.exe\"\n";
    if (FILE* f = _wfopen(bat.c_str(), L"w")) {
        fputws(script.c_str(), f);
        fclose(f);
    }
    RunHidden(L"cmd.exe /c \"" + bat + L"\"", false);
    Prog(100, L"Restarting FrameShell...");
    Sleep(600);
    PostMessageW(g_prog, WM_PROGEND, 0, 0);
    PostMessageW(g_trayWnd, WM_QUITNOW, 0, 0);
    return 0;
}

static void OnUpdateResult(int res) {
    std::wstring tag = g_updTag;
    if (res == 1) {
        if (MessageBoxW(nullptr, (L"FrameShell " + tag + L" is available. Update now?\n\nFrameShell restarts when it is done.").c_str(), L"FrameShell update",
                        MB_YESNO | MB_ICONQUESTION | MB_TOPMOST | MB_SETFOREGROUND) == IDYES)
            if (HANDLE t = CreateThread(nullptr, 0, ApplyThread, nullptr, 0, nullptr)) CloseHandle(t);
    } else if (g_updManual)
        MessageBoxW(nullptr, res == 0 ? L"You have the latest version." : L"Could not reach GitHub. Check your connection.", L"FrameShell update", MB_OK | MB_TOPMOST | MB_SETFOREGROUND);
}

