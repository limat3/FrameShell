// settings.exe: the settings window as its own small program, opened by right-clicking the sidebar.
// It reads and writes sidebar.ini and tells the running sidebar to reload; it is not running otherwise.
#include <algorithm>
#include <vector>
#include "wh_shim.h"
#include "settings.cpp"
#include "wizard.cpp"

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR cmd, int) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (cmd && wcsstr(cmd, L"--welcome")) return RunWizard(inst);  // the first-run wizard, started by frameshell.exe
    HANDLE mutex = CreateMutexW(nullptr, TRUE, L"YasbSidebarSettings");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {  // already open: bring it forward
        if (HWND w = FindWindowW(L"YasbSettings", nullptr)) SetForegroundWindow(w);
        return 0;
    }
    ShowSettings(inst);
    if (cmd && wcsstr(cmd, L"--meetings")) SetPage(kMeetingsPage);  // opened from the Meetings flyout
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (g_setWin && IsDialogMessageW(g_setWin, &msg)) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    CloseHandle(mutex);
    return 0;
}
