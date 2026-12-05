// The settings window of settings.exe: dark, custom-drawn (GDI, double-buffered) with a page list on the left.
// Native EDIT controls are used only where text is typed; everything else is painted here.
// Values live in g_fields while the window is open and are written to sidebar.ini by Save.
#include <dwmapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include "version.h"

static const WCHAR kVerW[] = L"v" FS_VERSION;
static const WCHAR kIgUrl[] = L"https://www.instagram.com/itamilselvan7/";

struct Opt { PCWSTR val, label; };
static const Opt kCorner[] = {
    {L"none", L"Nothing"}, {L"activities", L"Activities overview"}, {L"spotlight", L"Spotlight search"},
    {L"taskview", L"Task View"}, {L"desktop", L"Show desktop"}, {L"start", L"Start menu"}, {L"lock", L"Lock the PC"},
    {L"displayoff", L"Turn the display off"}, {L"prevapp", L"Previous app"}, {L"screenshot", L"Screenshot"},
    {L"pinnedapps", L"Pinned apps list"}, {L"pinnedfiles", L"Pinned files list"}, {L"nextwall", L"Next wallpaper"}};
static const Opt kTrans[] = {{L"random", L"Random"}, {L"fade", L"Fade"}, {L"wipe", L"Wipe"}, {L"grow", L"Grow from the pointer"}, {L"slide", L"Slide"}};
static const Opt kOverview[] = {{L"wallpaper", L"Blurred wallpaper"}, {L"acrylic", L"Blurred live desktop"}, {L"solid", L"Flat colour"}};
static const Opt kEngine[] = {{L"builtin", L"Built-in window"}, {L"startmenu", L"Start-menu search mod (Win+S)"}};
static const Opt kDate[] = {{L"d_mmm", L"3 Dec"}, {L"mmm_d", L"Dec 3"}, {L"dd_mm", L"03/12"}, {L"mm_dd", L"12/03"}};
static const Opt kIconStyle[] = {{L"line", L"Thin line (macOS)"}, {L"bold", L"Bold line (macOS)"}, {L"glyph", L"Windows glyphs"}};
static const Opt kActive[] = {{L"off", L"Off"}, {L"particles", L"Glow and particles"}, {L"progress", L"Progress fill with sparks"}, {L"pulse", L"Pulse only"}};
static const Opt kMotion[] = {{L"simple", L"Simple solid fill"}, {L"liquid", L"Liquid wave with bubbles"}, {L"glow", L"Glow with particles"}};
static const Opt kSide[] = {{L"left", L"Left"}, {L"right", L"Right"}, {L"top", L"Top"}, {L"bottom", L"Bottom"}};
static const Opt kTheme[] = {{L"custom", L"Custom (use the colours)"}, {L"catppuccin", L"Catppuccin Mocha"}, {L"nord", L"Nord"},
    {L"gruvbox", L"Gruvbox"}, {L"dracula", L"Dracula"}, {L"tokyonight", L"Tokyo Night"}, {L"rosepine", L"Rose Pine"},
    {L"light", L"Light"}};

static const Opt kGlass[] = {{L"off", L"Off"}, {L"frosted", L"Frosted glass (acrylic)"}, {L"clear", L"Clear glass"},
    {L"liquid", L"Liquid glass (Apple style)"}, {L"mica", L"Mica / tinted glass"}};

enum { T_NUM, T_TXT, T_CHK, T_CMB, T_CLR, T_BTN };
struct Field {
    PCWSTR key, label;
    int type;
    const Opt* opts;
    int nopts, page, lo, hi;
    std::wstring val;
    HWND edit;
};
#define OPTS(a) a, (int)ARRAYSIZE(a)
static Field g_fields[] = {
    {L"theme", L"Colour theme", T_CMB, OPTS(kTheme), 0},
    {L"backgroundColor", L"Background colour", T_CLR, nullptr, 0, 0},
    {L"accentColor", L"Accent colour", T_CLR, nullptr, 0, 0},
    {L"textColor", L"Text colour", T_CLR, nullptr, 0, 0},
    {L"barSide", L"Bar side", T_CMB, OPTS(kSide), 0},
    {L"barWidth", L"Bar width (24 = macOS menu bar)", T_NUM, nullptr, 0, 0, 20, 200},
    {L"frameWidth", L"Frame thickness", T_NUM, nullptr, 0, 0, 1, 100},
    {L"cornerRadius", L"Inner corner radius", T_NUM, nullptr, 0, 0, 0, 80},
    {L"iconSize", L"Icon size", T_NUM, nullptr, 0, 0, 12, 100},
    {L"iconStyle", L"Bar icon style", T_CMB, OPTS(kIconStyle), 2},
    {L"fontName", L"Font", T_CMB, nullptr, 0, 2},
    {L"autoHide", L"Auto-hide the bar", T_CHK, nullptr, 0, 1},
    {L"smartHide", L"Smart hide (only on empty desktop)", T_CHK, nullptr, 0, 1},
    {L"hideOnDesktop", L"Hide on empty desktop, show with apps", T_CHK, nullptr, 0, 1},
    {L"buttonSize", L"Button size", T_NUM, nullptr, 0, 1, 16, 48},
    {L"barOpacity", L"Bar opacity %", T_NUM, nullptr, 0, 0, 10, 100},
    {L"hideTaskbar", L"Hide the Windows taskbar", T_CHK, nullptr, 0, 1},
    {L"showClock", L"Show the clock", T_CHK, nullptr, 0, 1},
    {L"clock24h", L"24-hour clock", T_CHK, nullptr, 0, 1},
    {L"clockShowDay", L"Clock shows the day of the week", T_CHK, nullptr, 0, 1},
    {L"clockShowDate", L"Clock shows the date", T_CHK, nullptr, 0, 1},
    {L"clockDateFormat", L"Clock date format", T_CMB, OPTS(kDate), 1},
    {L"showMedia", L"Now-playing button", T_CHK, nullptr, 0, 2},
    {L"showCaffeine", L"Caffeine button", T_CHK, nullptr, 0, 2},
    {L"showMic", L"Microphone button", T_CHK, nullptr, 0, 2},
    {L"showVolume", L"Volume button", T_CHK, nullptr, 0, 2},
    {L"showBrightness", L"Brightness button", T_CHK, nullptr, 0, 2},
    {L"showBluetooth", L"Bluetooth button", T_CHK, nullptr, 0, 2},
    {L"showWifi", L"Wi-Fi button", T_CHK, nullptr, 0, 2},
    {L"showBattery", L"Battery button", T_CHK, nullptr, 0, 2},
    {L"hotCornerTopLeft", L"Top-left corner", T_CMB, OPTS(kCorner), 3},
    {L"hotCornerTopRight", L"Top-right corner", T_CMB, OPTS(kCorner), 3},
    {L"hotCornerBottomLeft", L"Bottom-left corner", T_CMB, OPTS(kCorner), 3},
    {L"hotCornerBottomRight", L"Bottom-right corner", T_CMB, OPTS(kCorner), 3},
    {L"hotCornerDelayMs", L"Dwell time (ms)", T_NUM, nullptr, 0, 3, 0, 1000},
    {L"buttonOrder", L"Button order (names, commas)", T_TXT, nullptr, 0, 3},
    {L"barBlur", L"Blur behind a see-through bar", T_CHK, nullptr, 0, 3},
    {L"nameSlideMs", L"App name slide time (ms)", T_NUM, nullptr, 0, 3, 0, 2000},
    {L"accentButtons", L"Accent buttons behind the bar icons", T_CHK, nullptr, 0, 3},
    {L"nameGlow", L"Neon glow on the active app name", T_CHK, nullptr, 0, 3},
    {L"overviewBackground", L"Overview backdrop", T_CMB, OPTS(kOverview), 3},
    {L"wheelCycle", L"Wheel over apps cycles windows", T_CHK, nullptr, 0, 4},
    {L"wheelSkipMinimized", L"Skip minimized windows", T_CHK, nullptr, 0, 4},
    {L"wheelWrapAround", L"Wrap around at the ends", T_CHK, nullptr, 0, 4},
    {L"wheelReverse", L"Reverse the direction", T_CHK, nullptr, 0, 4},
    {L"wheelBrowserTabs", L"Step through browser tabs", T_CHK, nullptr, 0, 4},
    {L"wheelBrowsers", L"Browser exes", T_TXT, nullptr, 0, 4},
    {L"showTray", L"Tray apps button", T_CHK, nullptr, 0, 5},
    {L"showPomodoro", L"Focus timer button", T_CHK, nullptr, 0, 5},
    {L"pomodoroWork", L"Focus minutes", T_NUM, nullptr, 0, 5, 1, 180},
    {L"pomodoroBreak", L"Break minutes", T_NUM, nullptr, 0, 5, 1, 60},
    {L"pomodoroDnd", L"Do Not Disturb while focusing", T_CHK, nullptr, 0, 5},
    {L"showDoNotDisturb", L"Do Not Disturb button", T_CHK, nullptr, 0, 5},
    {L"calendarFeeds", L"Calendar links (ICS, spaces)", T_TXT, nullptr, 0, 5},
    {L"spotlightEngine", L"Spotlight engine", T_CMB, OPTS(kEngine), 5},
    {L"spotlightHotkey", L"Alt+Space opens Spotlight", T_CHK, nullptr, 0, 5},
    {L"spotlightEverything", L"Spotlight lists Everything files", T_CHK, nullptr, 0, 5},
    {L"activeBarStyle", L"Glow style behind the icons", T_CMB, OPTS(kActive), 7},
    {L"activeFillMotion", L"Progress fill motion", T_CMB, OPTS(kMotion), 7},
    {L"activeCharge", L"Battery charging", T_CHK, nullptr, 0, 7},
    {L"activeChargeColor", L"   Charging colour", T_CLR, nullptr, 0, 7},
    {L"activeDownload", L"Downloads", T_CHK, nullptr, 0, 7},
    {L"activeDownloadColor", L"   Downloads colour", T_CLR, nullptr, 0, 7},
    {L"activeCopy", L"File copy / heavy disk use", T_CHK, nullptr, 0, 7},
    {L"activeCopyColor", L"   File copy colour", T_CLR, nullptr, 0, 7},
    {L"activeBusy", L"Terminal / editor / server busy", T_CHK, nullptr, 0, 7},
    {L"activeBusyColor", L"   Busy colour", T_CLR, nullptr, 0, 7},
    {L"activeBusyApps", L"Programs for the busy glow (exe names)", T_TXT, nullptr, 0, 7},
    {L"wallpaperOn", L"Wallpaper engine (draws behind the icons)", T_CHK, nullptr, 0, 8},
    {L"wallpaperFolder", L"Folder of pictures (or one picture)", T_TXT, nullptr, 0, 8},
    {L"wallpaperMinutes", L"Change every (minutes, 0 = manual)", T_NUM, nullptr, 0, 8, 0, 1440},
    {L"wallpaperTransition", L"Transition", T_CMB, OPTS(kTrans), 8},
    {L"wallpaperMs", L"Transition time (ms)", T_NUM, nullptr, 0, 8, 100, 5000},
    {L"wallpaperShuffle", L"Shuffle the pictures", T_CHK, nullptr, 0, 8},
    {L"autoColors", L"Colours follow the wallpaper", T_CHK, nullptr, 0, 8},
    {L"glassEffect", L"Glass effect", T_CMB, OPTS(kGlass), 10},
    {L"glassBlur", L"Blur amount", T_NUM, nullptr, 0, 10, 0, 100},
    {L"glassTint", L"Tint strength", T_NUM, nullptr, 0, 10, 0, 100},
    {L"glassEdge", L"Edge highlight", T_NUM, nullptr, 0, 10, 0, 100},
    {L"autostart", L"Start FrameShell with Windows", T_CHK, nullptr, 0, 9},
    {L"checkUpdates", L"Check GitHub for updates at start", T_CHK, nullptr, 0, 9},
    {L"updateNow", L"Check for an update now", T_BTN, nullptr, 0, 9, 0, 0, L"Check now"},
    {L"restartNow", L"Restart FrameShell", T_BTN, nullptr, 0, 9, 0, 0, L"Restart"},
};
static PCWSTR kPages[] = {L"Appearance", L"Bar", L"Buttons", L"Corners and order", L"Mouse wheel", L"Search and focus", L"Pinned apps", L"Active glow", L"Wallpaper", L"General", L"Glass"};
static const int kPageCount = 11, kPinsPage = 6;

static const COLORREF kBg = RGB(17, 17, 27), kPanel = RGB(30, 30, 46), kHover = RGB(49, 50, 68), kText = RGB(205, 214, 244),
                      kDim = RGB(127, 132, 156), kAccent = RGB(137, 180, 250);
enum { ID_PINS = 300, ID_EDIT0 = 400 };
static HWND g_setWin, g_pinsEdit, g_drop;
static HFONT g_font, g_fontB, g_fontT;
static int g_page, g_hoverRow = -1, g_hoverNav = -1, g_hoverBtn, g_dragField = -1, g_dropField = -1, g_dropHover = -1;
static bool g_dirty;

static int Sc(int v) { return MulDiv(v, (int)GetDpiForSystem(), 96); }
static RECT Dr(int l, int t, int r, int b) { return {Sc(l), Sc(t), Sc(r), Sc(b)}; }
static bool In(RECT r, int x, int y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

static void RR(HDC dc, RECT r, int rad, COLORREF c) {
    HBRUSH b = CreateSolidBrush(c);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, GetStockObject(NULL_PEN));
    RoundRect(dc, r.left, r.top, r.right + 1, r.bottom + 1, Sc(rad) * 2, Sc(rad) * 2);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(b);
}
static void Txt(HDC dc, PCWSTR t, RECT r, COLORREF c, HFONT f, UINT fmt = DT_LEFT) {
    SelectObject(dc, f);
    SetTextColor(dc, c);
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, t, -1, &r, fmt | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}

static std::wstring Unquote(std::wstring v) {
    if (v.size() >= 2 && v.front() == L'"' && v.back() == L'"') v = v.substr(1, v.size() - 2);
    return v;
}

// Design units (96 dpi): window 940 x 620; rows start at y = 76, 49 apart
static const int kRowTop = 76, kRowStep = 49;
static std::vector<int> PageFields(int page) {
    std::vector<int> v;
    for (int i = 0; i < (int)ARRAYSIZE(g_fields); i++) if (g_fields[i].page == page) v.push_back(i);
    return v;
}
static RECT RowRect(int row) { return Dr(220, kRowTop + row * kRowStep, 920, kRowTop + row * kRowStep + 44); }
static RECT CtlRect(const Field& f, int row) {  // the interactive part of a row
    int t = kRowTop + row * kRowStep;
    switch (f.type) {
        case T_CHK: return Dr(864, t + 11, 908, t + 35);
        case T_CMB: case T_BTN: return Dr(640, t + 7, 908, t + 39);
        case T_NUM: return Dr(600, t + 8, 860, t + 38);
        default: return Dr(680, t + 8, 908, t + 38);
    }
}
static int OptIndex(const Field& f) {
    for (int i = 0; i < f.nopts; i++) if (f.val == f.opts[i].val) return i;
    return 0;
}
static COLORREF ParseHex(const std::wstring& s) {
    std::wstring h = s;
    if (!h.empty() && h[0] == L'#') h.erase(0, 1);
    unsigned long v = wcstoul(h.c_str(), nullptr, 16);
    return RGB(v >> 16 & 255, v >> 8 & 255, v & 255);
}

// The three buttons live under the page list, so the last row of a page is never covered
static RECT BtnSave() { return Dr(12, 496, 196, 532); }
static RECT BtnClose() { return Dr(12, 540, 196, 576); }
static RECT BtnUninstall() { return Dr(12, 604, 196, 640); }
static RECT IgLink() { return Dr(12, 686, 196, 706); }

static void LayoutEdits() {
    auto rows = PageFields(g_page);
    for (auto& f : g_fields) if (f.edit) ShowWindow(f.edit, SW_HIDE);
    for (int r = 0; r < (int)rows.size(); r++) {
        Field& f = g_fields[rows[r]];
        if (!f.edit) continue;
        RECT c = CtlRect(f, r);
        SetWindowPos(f.edit, nullptr, c.left, c.top, c.right - c.left, c.bottom - c.top, SWP_NOZORDER | SWP_SHOWWINDOW);
    }
    if (g_page == kPinsPage) {
        RECT c = Dr(220, kRowTop, 920, 520);
        SetWindowPos(g_pinsEdit, nullptr, c.left, c.top, c.right - c.left, c.bottom - c.top, SWP_NOZORDER | SWP_SHOWWINDOW);
    } else ShowWindow(g_pinsEdit, SW_HIDE);
}

static void Paint(HDC dc, int W, int H) {
    RECT all{0, 0, W, H};
    HBRUSH bg = CreateSolidBrush(kBg);
    FillRect(dc, &all, bg);
    DeleteObject(bg);
    Txt(dc, L"FrameShell", Dr(24, 22, 200, 56), kText, g_fontT);
    for (int i = 0; i < kPageCount; i++) {
        RECT r = Dr(12, 84 + i * 36, 196, 84 + i * 36 + 32);
        if (i == g_page) {
            RR(dc, r, 8, kHover);
            RR(dc, Dr(12, 84 + i * 36 + 6, 15, 84 + i * 36 + 26), 2, kAccent);
        } else if (i == g_hoverNav) RR(dc, r, 8, kPanel);
        RECT t = r;
        t.left += Sc(16);
        Txt(dc, kPages[i], t, i == g_page ? kText : kDim, g_font);
    }
    Txt(dc, kPages[g_page], Dr(220, 24, 700, 60), kText, g_fontT);
    auto rows = PageFields(g_page);
    for (int r = 0; r < (int)rows.size(); r++) {
        Field& f = g_fields[rows[r]];
        RECT row = RowRect(r);
        RR(dc, row, 10, r == g_hoverRow ? kHover : kPanel);
        RECT lab = row;
        lab.left += Sc(18);
        lab.right = Sc(600);
        Txt(dc, f.label, lab, kText, g_font);
        RECT c = CtlRect(f, r);
        if (f.type == T_CHK) {
            bool on = f.val == L"true";
            RR(dc, c, 12, on ? kAccent : RGB(69, 71, 90));
            int d = c.bottom - c.top - Sc(6), x = on ? c.right - Sc(3) - d : c.left + Sc(3);
            RECT knob{x, c.top + Sc(3), x + d, c.top + Sc(3) + d};
            RR(dc, knob, 9, on ? kBg : kText);
        } else if (f.type == T_CMB) {
            RR(dc, c, 8, kBg);
            RECT t = c;
            t.left += Sc(12);
            t.right -= Sc(28);
            Txt(dc, f.nopts ? f.opts[OptIndex(f)].label : f.val.c_str(), t, kText, g_font);
            RECT ar{c.right - Sc(28), c.top, c.right - Sc(6), c.bottom};
            Txt(dc, L"▾", ar, kDim, g_font, DT_CENTER);
        } else if (f.type == T_NUM) {
            int v = std::clamp(_wtoi(f.val.c_str()), f.lo, f.hi);
            RECT tr{c.left, (c.top + c.bottom) / 2 - Sc(2), c.right - Sc(54), (c.top + c.bottom) / 2 + Sc(2)};
            RR(dc, tr, 2, RGB(69, 71, 90));
            int kx = tr.left + (int)((tr.right - tr.left) * (v - f.lo) / (double)(f.hi - f.lo));
            RECT fill{tr.left, tr.top, kx, tr.bottom};
            RR(dc, fill, 2, kAccent);
            RECT knob{kx - Sc(8), (c.top + c.bottom) / 2 - Sc(8), kx + Sc(8), (c.top + c.bottom) / 2 + Sc(8)};
            RR(dc, knob, 8, kText);
            WCHAR n[16];
            swprintf_s(n, L"%d", v);
            RECT vt{c.right - Sc(46), c.top, c.right + Sc(44), c.bottom};
            Txt(dc, n, vt, kDim, g_font, DT_RIGHT);
        } else if (f.type == T_BTN) {
            RR(dc, c, 8, r == g_hoverRow ? RGB(165, 199, 252) : kAccent);
            Txt(dc, f.val.c_str(), c, kBg, g_fontB, DT_CENTER);
        } else if (f.type == T_CLR) {
            RECT sw{c.left - Sc(40), c.top + Sc(2), c.left - Sc(12), c.bottom - Sc(2)};
            RR(dc, sw, 6, ParseHex(f.val));
        }
    }
    if (g_page == kPinsPage) Txt(dc, L"Drag programs or shortcuts here, or type one .exe path per line", Dr(220, 528, 900, 552), kDim, g_font);
    RECT unin = BtnUninstall(), save = BtnSave(), close = BtnClose();
    RR(dc, unin, 8, g_hoverBtn == 3 ? RGB(235, 130, 150) : RGB(243, 139, 168));
    Txt(dc, L"Uninstall", unin, kBg, g_fontB, DT_CENTER);
    RR(dc, save, 8, g_hoverBtn == 1 ? RGB(165, 199, 252) : kAccent);
    Txt(dc, L"Save and apply", save, kBg, g_fontB, DT_CENTER);
    RR(dc, close, 8, g_hoverBtn == 2 ? kHover : kPanel);
    Txt(dc, L"Close", close, kText, g_font, DT_CENTER);
    Txt(dc, (std::wstring(L"FrameShell ") + kVerW).c_str(), Dr(12, 646, 196, 666), kDim, g_font, DT_CENTER);
    Txt(dc, L"by Tamilselvan", Dr(12, 666, 196, 686), kDim, g_font, DT_CENTER);
    Txt(dc, L"@itamilselvan7", IgLink(), g_hoverBtn == 4 ? kText : kAccent, g_font, DT_CENTER);
    if (g_dirty) Txt(dc, L"Unsaved changes", Dr(740, 28, 920, 56), kAccent, g_font, DT_RIGHT);
}

// Back to the Windows taskbar: ask the running sidebar to quit (it shows the taskbar again as it exits) and drop its
// start-with-Windows entry. If it is not running, show the taskbar here. Files are left in place.
static void Uninstall(HWND owner) {
    if (MessageBoxW(owner, L"Stop FrameShell, show the Windows taskbar again and remove it from startup?\n\nThe files stay where they are; delete the folder to remove them.",
                    L"Uninstall FrameShell", MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_WRITE, &k) == ERROR_SUCCESS) {
        RegDeleteValueW(k, L"YasbSidebar");
        RegCloseKey(k);
    }
    HWND t = FindWindowExW(HWND_MESSAGE, nullptr, L"YasbSidebarTray", nullptr);
    if (t) PostMessageW(t, WM_APP + 22, 0, 0);
    for (HWND tb = FindWindowW(L"Shell_TrayWnd", nullptr); tb; tb = nullptr) ShowWindow(tb, SW_SHOWNA);
    for (HWND tb = nullptr; (tb = FindWindowExW(nullptr, tb, L"Shell_SecondaryTrayWnd", nullptr));) ShowWindow(tb, SW_SHOWNA);
    MessageBoxW(owner, L"Done. The Windows taskbar is back.", L"Uninstall FrameShell", MB_OK);
    DestroyWindow(owner);
}

static void SetPage(int p) {
    g_page = p;
    g_hoverRow = -1;
    LayoutEdits();
    InvalidateRect(g_setWin, nullptr, FALSE);
}

// The Font dropdown lists every installed font family; a value typed into the ini that is not installed (or is a list
// of fallbacks) is shown as its own first entry so nothing is lost.
static std::vector<std::wstring> g_fontNames;
static std::vector<Opt> g_fontOpts;

static int CALLBACK FontEnum(const LOGFONTW* lf, const TEXTMETRICW*, DWORD, LPARAM lp) {
    if (lf->lfFaceName[0] != L'@') ((std::vector<std::wstring>*)lp)->push_back(lf->lfFaceName);
    return 1;
}

static void BuildFontOpts() {
    Field* ff = nullptr;
    for (auto& f : g_fields) if (wcscmp(f.key, L"fontName") == 0) ff = &f;
    if (!ff) return;
    if (g_fontNames.empty()) {
        HDC dc = GetDC(nullptr);
        LOGFONTW lf{};
        lf.lfCharSet = DEFAULT_CHARSET;
        EnumFontFamiliesExW(dc, &lf, FontEnum, (LPARAM)&g_fontNames, 0);
        ReleaseDC(nullptr, dc);
        std::sort(g_fontNames.begin(), g_fontNames.end(), [](const std::wstring& a, const std::wstring& b) { return _wcsicmp(a.c_str(), b.c_str()) < 0; });
        g_fontNames.erase(std::unique(g_fontNames.begin(), g_fontNames.end()), g_fontNames.end());
    }
    std::vector<std::wstring> all = g_fontNames;
    if (!ff->val.empty() && std::find(all.begin(), all.end(), ff->val) == all.end()) all.insert(all.begin(), ff->val);
    static std::vector<std::wstring> keep;
    keep = all;  // the Opt entries point into this
    g_fontOpts.clear();
    for (auto& s : keep) g_fontOpts.push_back({s.c_str(), s.c_str()});
    ff->opts = g_fontOpts.data();
    ff->nopts = (int)g_fontOpts.size();
}

static const WCHAR kRun[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static bool AutostartOn() {
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRun, 0, KEY_READ, &k)) return false;
    bool on = RegQueryValueExW(k, L"YasbSidebar", nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS;
    RegCloseKey(k);
    return on;
}
static void SetAutostart(bool on) {
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRun, 0, KEY_WRITE, &k)) return;
    if (on) {
        std::wstring p = L"\"" + ShimDir() + L"frameshell.exe\"";
        RegSetValueExW(k, L"YasbSidebar", 0, REG_SZ, (const BYTE*)p.c_str(), (DWORD)((p.size() + 1) * sizeof(WCHAR)));
    } else RegDeleteValueW(k, L"YasbSidebar");
    RegCloseKey(k);
}

// Asks the running sidebar to do something (restart, check for an update); starts it if it is not running.
static void TellSidebar(UINT msg) {
    HWND t = FindWindowExW(HWND_MESSAGE, nullptr, L"YasbSidebarTray", nullptr);
    if (t) PostMessageW(t, msg, 0, 0);
    else ShellExecuteW(nullptr, L"open", (ShimDir() + L"frameshell.exe").c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

static void FillSettings() {
    for (auto& f : g_fields) {
        if (f.type == T_BTN) continue;
        f.val = Unquote(ShimGet(f.key));
        if (!wcscmp(f.key, L"autostart")) f.val = AutostartOn() ? L"true" : L"false";
        else if (!wcscmp(f.key, L"checkUpdates") && f.val.empty()) f.val = L"true";
        if (f.type == T_CHK) f.val = f.val == L"true" || f.val == L"1" ? L"true" : L"false";
        if (f.edit) SetWindowTextW(f.edit, f.val.c_str());
    }
    std::wstring pins;
    for (int i = 0; i < 64; i++) {
        WCHAR k[32];
        swprintf_s(k, L"pinnedApps[%d]", i);
        std::wstring v = Unquote(ShimGet(k));
        if (v.empty()) break;
        pins += v + L"\r\n";
    }
    SetWindowTextW(g_pinsEdit, pins.c_str());
    BuildFontOpts();
    g_dirty = false;
}

static void SaveSettings() {
    std::wstring ini = ShimIni();
    for (auto& f : g_fields) {
        if (f.edit) {
            WCHAR b[512];
            GetWindowTextW(f.edit, b, ARRAYSIZE(b));
            f.val = b;
        }
        std::wstring v = f.type == T_NUM ? std::to_wstring(std::clamp(_wtoi(f.val.c_str()), f.lo, f.hi)) : f.val;
        if (f.type == T_BTN) continue;
        if (!wcscmp(f.key, L"autostart")) { SetAutostart(f.val == L"true"); continue; }
        WritePrivateProfileStringW(L"settings", f.key, v.c_str(), ini.c_str());
    }
    std::vector<WCHAR> buf(GetWindowTextLengthW(g_pinsEdit) + 2);
    GetWindowTextW(g_pinsEdit, buf.data(), (int)buf.size());
    std::wstring all = buf.data(), line;
    int n = 0;
    for (WCHAR c : all + L"\n") {
        if (c != L'\n') { if (c != L'\r') line += c; continue; }
        while (!line.empty() && (line.front() == L' ' || line.front() == L'"')) line.erase(line.begin());
        while (!line.empty() && (line.back() == L' ' || line.back() == L'"')) line.pop_back();
        if (!line.empty() && n < 64) {
            WCHAR k[32];
            swprintf_s(k, L"pinnedApps[%d]", n++);
            WritePrivateProfileStringW(L"settings", k, line.c_str(), ini.c_str());
        }
        line.clear();
    }
    for (int i = n; i < 64; i++) {  // drop the old tail
        WCHAR k[32];
        swprintf_s(k, L"pinnedApps[%d]", i);
        WritePrivateProfileStringW(L"settings", k, nullptr, ini.c_str());
    }
    g_dirty = false;
    InvalidateRect(g_setWin, nullptr, FALSE);
    HWND t = FindWindowExW(HWND_MESSAGE, nullptr, L"YasbSidebarTray", nullptr);  // tell the sidebar to reload
    if (t) PostMessageW(t, WM_APP + 21, 0, 0);
}

// ---- the dropdown list
static int g_dropTop;  // first visible entry of a long list
static const int kDropMax = 12;
static LRESULT CALLBACK DropProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    Field& f = g_fields[g_dropField];
    switch (m) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            HBRUSH b = CreateSolidBrush(kHover);
            FillRect(dc, &rc, b);
            DeleteObject(b);
            for (int k = 0; k < std::min(f.nopts, kDropMax); k++) {
                int i = g_dropTop + k;
                RECT r{Sc(4), Sc(4) + k * Sc(30), rc.right - Sc(4), Sc(4) + (k + 1) * Sc(30)};
                if (i == g_dropHover) RR(dc, r, 6, kPanel);
                RECT t = r;
                t.left += Sc(10);
                Txt(dc, f.opts[i].label, t, f.val == f.opts[i].val ? kAccent : kText, g_font);
            }
            EndPaint(h, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            int k = ((short)HIWORD(l) - Sc(4)) / Sc(30), i = k >= 0 && k < kDropMax ? g_dropTop + k : -1;
            i = i >= 0 && i < f.nopts ? i : -1;
            if (i != g_dropHover) { g_dropHover = i; InvalidateRect(h, nullptr, FALSE); }
            return 0;
        }
        case WM_LBUTTONUP: {
            int k = ((short)HIWORD(l) - Sc(4)) / Sc(30), i = k >= 0 && k < kDropMax ? g_dropTop + k : -1;
            if (i >= 0 && i < f.nopts) { f.val = f.opts[i].val; g_dirty = true; }
            DestroyWindow(h);
            InvalidateRect(g_setWin, nullptr, FALSE);
            return 0;
        }
        case WM_MOUSEWHEEL: {
            int top = g_dropTop + (GET_WHEEL_DELTA_WPARAM(w) > 0 ? -3 : 3);
            g_dropTop = std::clamp(top, 0, std::max(0, f.nopts - kDropMax));
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE) DestroyWindow(h);
            return 0;
        case WM_DESTROY: g_drop = nullptr; return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void OpenDrop(int fi, int row) {
    Field& f = g_fields[fi];
    g_dropField = fi;
    g_dropHover = OptIndex(f);
    RECT c = CtlRect(f, row);
    POINT p{c.left, c.bottom + Sc(4)};
    ClientToScreen(g_setWin, &p);
    int w = c.right - c.left, h = std::min(f.nopts, kDropMax) * Sc(30) + Sc(8);
    g_dropTop = std::clamp(g_dropHover - kDropMax / 2, 0, std::max(0, f.nopts - kDropMax));
    g_drop = CreateWindowExW(WS_EX_TOOLWINDOW, L"YasbDrop", L"", WS_POPUP | WS_BORDER, p.x, p.y, w, h, g_setWin, nullptr,
                             GetModuleHandle(nullptr), nullptr);
    ShowWindow(g_drop, SW_SHOW);
    SetFocus(g_drop);
}

static void SetNum(Field& f, int x, int row) {
    RECT c = CtlRect(f, row);
    int l = c.left, r = c.right - Sc(54);
    int v = f.lo + (int)((x - l) * (double)(f.hi - f.lo) / (r - l) + 0.5);
    f.val = std::to_wstring(std::clamp(v, f.lo, f.hi));
    g_dirty = true;
}

// The program a .lnk shortcut points to ("" if it can't be read).
static std::wstring LnkTarget(PCWSTR lnk) {
    std::wstring r;
    IShellLinkW* sl = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&sl)))) {
        IPersistFile* pf = nullptr;
        if (SUCCEEDED(sl->QueryInterface(IID_PPV_ARGS(&pf)))) {
            WCHAR t[MAX_PATH * 2];
            if (SUCCEEDED(pf->Load(lnk, STGM_READ)) && SUCCEEDED(sl->Resolve(nullptr, SLR_NO_UI | SLR_NOSEARCH)) &&
                SUCCEEDED(sl->GetPath(t, ARRAYSIZE(t), nullptr, 0)))
                r = t;
            pf->Release();
        }
        sl->Release();
    }
    return r;
}

// Files dropped on the window become lines of the pinned-apps box (.exe, or the target of a shortcut).
static void DropPins(HDROP d) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    std::vector<WCHAR> buf(GetWindowTextLengthW(g_pinsEdit) + 2);
    GetWindowTextW(g_pinsEdit, buf.data(), (int)buf.size());
    std::wstring all = buf.data();
    if (!all.empty() && all.back() != L'\n') all += L"\r\n";
    UINT n = DragQueryFileW(d, 0xFFFFFFFF, nullptr, 0);
    bool any = false;
    for (UINT i = 0; i < n; i++) {
        WCHAR p[MAX_PATH];
        if (!DragQueryFileW(d, i, p, ARRAYSIZE(p))) continue;
        std::wstring exe = !_wcsicmp(PathFindExtensionW(p), L".lnk") ? LnkTarget(p) : p;
        if (exe.size() < 5 || _wcsicmp(exe.c_str() + exe.size() - 4, L".exe")) continue;
        std::wstring line = exe + L"\r\n";
        if (StrStrIW(all.c_str(), exe.c_str())) continue;  // already listed
        all += line;
        any = true;
    }
    DragFinish(d);
    if (any) {
        SetWindowTextW(g_pinsEdit, all.c_str());
        g_dirty = true;
    }
    SetPage(kPinsPage);
}

static LRESULT CALLBACK SettingsProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    int x = (short)LOWORD(l), y = (short)HIWORD(l);
    switch (m) {
        case WM_DROPFILES: DropPins((HDROP)w); return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            HDC mem = CreateCompatibleDC(dc);
            HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
            HGDIOBJ old = SelectObject(mem, bmp);
            Paint(mem, rc.right, rc.bottom);
            BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
            SelectObject(mem, old);
            DeleteObject(bmp);
            DeleteDC(mem);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_ERASEBKGND: return 1;
        case WM_CTLCOLOREDIT: {
            HDC dc = (HDC)w;
            SetTextColor(dc, kText);
            SetBkColor(dc, kBg);
            static HBRUSH eb = CreateSolidBrush(kBg);
            return (LRESULT)eb;
        }
        case WM_COMMAND:
            if (HIWORD(w) == EN_CHANGE) {
                g_dirty = true;
                for (auto& f : g_fields) if (f.edit == (HWND)l && f.type == T_CLR) {
                    WCHAR b[64];
                    GetWindowTextW(f.edit, b, ARRAYSIZE(b));
                    f.val = b;
                }
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEMOVE: {
            int nav = -1, row = -1, btn = 0;
            for (int i = 0; i < kPageCount; i++) if (In(Dr(12, 84 + i * 36, 196, 84 + i * 36 + 32), x, y)) nav = i;
            auto rows = PageFields(g_page);
            for (int r = 0; r < (int)rows.size(); r++) if (In(RowRect(r), x, y)) row = r;
            if (In(BtnSave(), x, y)) btn = 1;
            else if (In(BtnClose(), x, y)) btn = 2;
            else if (In(BtnUninstall(), x, y)) btn = 3;
            else if (In(IgLink(), x, y)) btn = 4;
            if (g_dragField >= 0) {
                for (int r = 0; r < (int)rows.size(); r++) if (rows[r] == g_dragField) SetNum(g_fields[g_dragField], x, r);
                InvalidateRect(h, nullptr, FALSE);
            } else if (nav != g_hoverNav || row != g_hoverRow || btn != g_hoverBtn) {
                g_hoverNav = nav; g_hoverRow = row; g_hoverBtn = btn;
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            for (int i = 0; i < kPageCount; i++) if (In(Dr(12, 84 + i * 36, 196, 84 + i * 36 + 32), x, y)) { SetPage(i); return 0; }
            if (In(BtnUninstall(), x, y)) { Uninstall(h); return 0; }
            if (In(IgLink(), x, y)) { ShellExecuteW(nullptr, L"open", kIgUrl, nullptr, nullptr, SW_SHOWNORMAL); return 0; }
            if (In(BtnSave(), x, y)) { SaveSettings(); return 0; }
            if (In(BtnClose(), x, y)) { DestroyWindow(h); return 0; }
            auto rows = PageFields(g_page);
            for (int r = 0; r < (int)rows.size(); r++) {
                Field& f = g_fields[rows[r]];
                if (!In(RowRect(r), x, y)) continue;
                if (f.type == T_CHK) {
                    f.val = f.val == L"true" ? L"false" : L"true";
                    g_dirty = true;
                    if (!wcscmp(f.key, L"autostart")) SetAutostart(f.val == L"true");  // takes effect at once
                }
                else if (f.type == T_BTN && In(CtlRect(f, r), x, y)) TellSidebar(!wcscmp(f.key, L"restartNow") ? WM_APP + 23 : WM_APP + 24);
                else if (f.type == T_CMB && In(CtlRect(f, r), x, y)) OpenDrop(rows[r], r);
                else if (f.type == T_NUM && In(CtlRect(f, r), x, y)) { g_dragField = rows[r]; SetCapture(h); SetNum(f, x, r); }
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (g_dragField >= 0) { g_dragField = -1; ReleaseCapture(); }
            return 0;
        case WM_SETCURSOR: {
            POINT cp;
            GetCursorPos(&cp);
            ScreenToClient(h, &cp);
            if (LOWORD(l) == HTCLIENT && In(IgLink(), cp.x, cp.y)) { SetCursor(LoadCursor(nullptr, IDC_HAND)); return TRUE; }
            break;
        }
        case WM_MOUSEWHEEL: {  // over a slider row, the wheel moves it: about 2.5 % of its range a notch, at least 1
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            ScreenToClient(h, &p);
            auto rows = PageFields(g_page);
            for (int r = 0; r < (int)rows.size(); r++) {
                Field& f = g_fields[rows[r]];
                if (f.type != T_NUM || !In(RowRect(r), p.x, p.y)) continue;
                int step = std::max(1, (f.hi - f.lo) / 40), v = std::clamp(_wtoi(f.val.c_str()), f.lo, f.hi);
                v = std::clamp(v + (GET_WHEEL_DELTA_WPARAM(w) > 0 ? step : -step), f.lo, f.hi);
                f.val = std::to_wstring(v);
                g_dirty = true;
                InvalidateRect(h, nullptr, FALSE);
                break;
            }
            return 0;
        }
        case WM_CLOSE: DestroyWindow(h); return 0;
        case WM_DESTROY:
            g_setWin = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void ShowSettings(HINSTANCE inst) {
    if (g_setWin) { SetForegroundWindow(g_setWin); return; }
    WNDCLASSW wc{};
    wc.lpfnWndProc = SettingsProc;
    wc.hInstance = inst;
    wc.lpszClassName = L"YasbSettings";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    WNDCLASSW dc{};
    dc.lpfnWndProc = DropProc;
    dc.hInstance = inst;
    dc.lpszClassName = L"YasbDrop";
    dc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&dc);
    g_font = CreateFontW(-Sc(14), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fontB = CreateFontW(-Sc(14), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fontT = CreateFontW(-Sc(22), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    RECT rc{0, 0, Sc(940), Sc(712)};
    AdjustWindowRect(&rc, WS_CAPTION | WS_SYSMENU, FALSE);
    g_setWin = CreateWindowExW(0, wc.lpszClassName, L"FrameShell settings", WS_CAPTION | WS_SYSMENU, CW_USEDEFAULT,
                               CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, inst, nullptr);
    BOOL dark = TRUE;
    DwmSetWindowAttribute(g_setWin, 20, &dark, sizeof(dark));  // dark title bar
    COLORREF cap = kBg;
    DwmSetWindowAttribute(g_setWin, 35, &cap, sizeof(cap));
    auto mkEdit = [&](DWORD style, int id) {
        HWND e = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | style, 0, 0, 10, 10, g_setWin, (HMENU)(INT_PTR)id, inst, nullptr);
        SendMessageW(e, WM_SETFONT, (WPARAM)g_font, TRUE);
        return e;
    };
    int id = ID_EDIT0;
    for (auto& f : g_fields) f.edit = (f.type == T_TXT || f.type == T_CLR) ? mkEdit(ES_AUTOHSCROLL, id++) : nullptr;
    g_pinsEdit = mkEdit(ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL, ID_PINS);
    FillSettings();
    LayoutEdits();
    DragAcceptFiles(g_setWin, TRUE);
    ShowWindow(g_setWin, SW_SHOW);
    SetForegroundWindow(g_setWin);
}
