// ---- restart and update from GitHub releases (standalone only)
#include "version.h"
static const char kVersion[] = FS_VERSION;  // set in version.h with each GitHub release; the update check compares it with the latest tag
static const WCHAR kRepoUrl[] = L"https://github.com/limat3/";  // the repo was renamed once; GitHub redirects, so trust the account
static HWND g_trayWnd;
static std::wstring g_updUrl, g_updTag;
static bool g_updManual;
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
            if (u.size() > 4 && u.compare(u.size() - 4, 4, ".zip") == 0) { url = u; break; }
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

// Downloads the release zip, unpacks the folder for this CPU, and lets a small script copy it over this exe once it has quit.
static DWORD WINAPI ApplyThread(LPVOID) {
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
        RunHidden(L"powershell.exe -NoProfile -Command \"Expand-Archive -LiteralPath '" + zip + L"' -DestinationPath '" + d + L"' -Force\"", true);
        if (!exists(src + L"frameshell.exe")) RunHidden(L"tar.exe -xf \"" + zip + L"\" -C \"" + d + L"\"", true);
    }
    if (!ok || !exists(src + L"frameshell.exe")) {
        MessageBoxW(nullptr, (std::wstring(L"The update could not be ") + step + L". Nothing was changed.").c_str(), L"FrameShell update", MB_OK | MB_ICONWARNING | MB_SETFOREGROUND);
        return 0;
    }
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

