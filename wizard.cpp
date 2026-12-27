// The first-run setup guide (settings.exe --welcome): seven short pages that set the few things most people change first, and offer the extras.
// Every choice is written to sidebar.ini at once and the running bar reloads, so the bar changes behind the window as you pick.
// Skipping (or closing the window) puts back what was there before. It reuses the settings helpers and colours of settings.cpp.
// One small picture of the screen stays on every page. Pages do not swap: the picture, the cards, the selection and the buttons
// of one page spring to where the next page needs them, so everything can be interrupted at any moment.

#include <d2d1.h>
#include <dwrite.h>
#include <map>

struct WzOpt { PCWSTR key, val, label, sub; };
static const WzOpt kWzSide[] = {{L"barSide", L"left", L"Left", nullptr}, {L"barSide", L"right", L"Right", nullptr},
                                {L"barSide", L"top", L"Top", nullptr}, {L"barSide", L"bottom", L"Bottom", nullptr}};
static const WzOpt kWzStyle[] = {{L"barStyle", L"solid", L"Solid bar", nullptr}, {L"barStyle", L"islands", L"Islands", nullptr}, {L"barStyle", L"hyprland", L"Hyprland", nullptr}};
struct WzTheme { PCWSTR id, name; UINT bg, accent, text; };
static const WzTheme kWzThemes[] = {
    {L"catppuccin", L"Catppuccin", 0x11111b, 0x89b4fa, 0xcdd6f4}, {L"nord", L"Nord", 0x2e3440, 0x88c0d0, 0xeceff4},
    {L"gruvbox", L"Gruvbox", 0x282828, 0xfabd2f, 0xebdbb2},       {L"dracula", L"Dracula", 0x282a36, 0xbd93f9, 0xf8f8f2},
    {L"tokyonight", L"Tokyo Night", 0x1a1b26, 0x7aa2f7, 0xc0caf5}, {L"rosepine", L"Rose Pine", 0x191724, 0xc4a7e7, 0xe0def4},
    {L"light", L"Light", 0xeff1f5, 0x1e66f5, 0x4c4f69}};
static const WzOpt kWzGlass[] = {{L"glassEffect", L"off", L"Off", nullptr}, {L"glassEffect", L"frosted", L"Frosted", nullptr},
                                 {L"glassEffect", L"clear", L"Clear", nullptr}, {L"glassEffect", L"liquid", L"Liquid", nullptr},
                                 {L"glassEffect", L"mica", L"Mica", nullptr}};
// A switch writes on or off to all of its keys. A choice made earlier (a font) comes back when it is switched on again.
struct WzSw { PCWSTR label, sub, on, off; bool def; PCWSTR keys[3]; };  // def: what an empty setting means, as the bar reads it
static const WzSw kWzSwitch[] = {
    // on the page with the place of the bar
    {L"Open at sign-in", nullptr, L"true", L"false", false, {L"autostart"}},
    {L"Hide taskbar", nullptr, L"true", L"false", true, {L"hideTaskbar"}},
    // looks
    {L"Clock on the desktop", L"Time, date and weather on your wallpaper.", L"true", L"false", false, {L"widgetOn"}},
    {L"Colours from the wallpaper", L"The bar takes its colours from your picture.", L"true", L"false", true, {L"autoColors"}},
    {L"Matching icons and font", L"The letters follow the icon style you use.", L"match", L"Segoe UI", true, {L"fontName"}},
    {L"Island beside the clock", L"It fills while the PC charges, copies or plays.", L"true", L"false", true, {L"activityIsland"}},
    {L"Music on the bar", L"Little bars move with what is playing.", L"true", L"false", true, {L"showVisualizer"}},
    {L"Cursor trail", L"A line follows the pointer and fades.", L"true", L"false", false, {L"cursorTrail"}},
    // work
    {L"Alt+Space opens Spotlight", L"Apps, files and quick answers in one box.", L"true", L"false", true, {L"spotlightHotkey"}},
    {L"Touchpad gestures", L"Swipe with three or four fingers.", L"true", L"false", false, {L"gestOn"}},
    {L"A better Alt+Tab", L"Your windows as large live pictures.", L"true", L"false", false, {L"swAltTab"}},
    {L"Live buttons", L"Processor, memory and network speed on the bar.", L"true", L"false", false, {L"showCpu", L"showRam", L"showNet"}},
    {L"Meetings", L"A button and a reminder before each one.", L"true", L"false", true, {L"showMeeting"}},
    {L"Sort my downloads", L"New files go into folders by month and website.", L"true", L"false", false, {L"organiseDownloads"}}};
enum { SW_AUTO, SW_TASKBAR, SW_CLOCK, SW_COLOURS, SW_FONT, SW_BUBBLES, SW_VIS, SW_TRAIL, SW_SPOT, SW_GEST, SW_ALTTAB, SW_LIVE, SW_MEET, SW_SORT, SW_N };

static const PCWSTR kWzKeys[] = {L"barSide", L"barStyle", L"theme", L"autoColors", L"glassEffect", L"hideTaskbar", L"widgetOn", L"fontName", L"activityIsland", L"showVisualizer", L"cursorTrail",
                                 L"spotlightHotkey", L"gestOn", L"swAltTab", L"showCpu", L"showRam", L"showNet", L"showMeeting", L"organiseDownloads", L"heliumTabs"};
enum { WZ_BACK = 1, WZ_NEXT, WZ_SKIP, WZ_CARD };
struct WzHit { D2D1_RECT_F r; int id, card; };
static const int kWzSteps = 7, kWzLast = kWzSteps - 1;
static const float kWzW = 880, kWzH = 560;  // the page, before scaling
static HWND g_wz;
static int g_wzStep, g_wzHover = -1, g_wzFocus = -1;
static bool g_wzDone, g_wzBusy, g_wzMoved, g_wzStill;  // moving now; the page has just changed; animations are off in Windows
static float g_wzDt, g_wzZ = 1;
static std::vector<WzHit> g_wzHits;
static std::wstring g_wzOrig[ARRAYSIZE(kWzKeys)];
static bool g_wzHad[ARRAYSIZE(kWzKeys)], g_wzAutoOrig;
static struct { int side, style, theme, glass; bool on[SW_N]; UINT col[3]; } g_wzSt;  // what the settings say now; -1: none of the choices
static WzTheme g_wzMine;  // the colours from before the guide, when they are none of the seven themes

static void WzNotify() {
    if (HWND t = FindWindowExW(HWND_MESSAGE, nullptr, L"YasbSidebarTray", nullptr)) PostMessageW(t, WM_APP + 21, 0, 0);
}
static void WzSet(PCWSTR key, PCWSTR val) {
    std::wstring ini = ShimIni();
    WritePrivateProfileStringW(L"settings", key, val, ini.c_str());
    WritePrivateProfileStringW(L"state", (std::wstring(L"ovr_") + key).c_str(), nullptr, ShimState().c_str());  // as the settings window does
    WzNotify();
}
static bool WzIsOn(const WzSw& w, std::wstring v) {
    v = Unquote(v);
    return v.empty() ? w.def : !wcscmp(w.on, L"true") ? v == L"true" || v == L"1" : v != w.off;
}
static bool WzOn(int i) {
    if (i == SW_AUTO) return AutostartOn();
    for (PCWSTR k : kWzSwitch[i].keys) if (k && WzIsOn(kWzSwitch[i], ShimGet(k))) return true;
    return false;
}
static void WzFlip(int i) {
    const WzSw& w = kWzSwitch[i];
    const bool on = !g_wzSt.on[i];
    if (i == SW_AUTO) { SetAutostart(on); return; }
    bool had = false;  // it was on before the guide: that exact choice comes back
    for (PCWSTR k : w.keys) for (int q = 0; k && q < (int)ARRAYSIZE(kWzKeys); q++) had |= !wcscmp(kWzKeys[q], k) && WzIsOn(w, g_wzOrig[q]);
    for (PCWSTR k : w.keys)
        for (int q = 0; k && q < (int)ARRAYSIZE(kWzKeys); q++)
            if (!wcscmp(kWzKeys[q], k)) WzSet(k, on && had ? g_wzHad[q] ? g_wzOrig[q].c_str() : nullptr : on ? w.on : w.off);
}
static void WzRead() {
    auto pick = [](const WzOpt* o, int n) { const std::wstring v = Unquote(ShimGet(o->key)); for (int i = 0; i < n; i++) if (v == o[i].val) return i; return -1; };
    g_wzSt.side = pick(kWzSide, 4); g_wzSt.style = pick(kWzStyle, 3); g_wzSt.glass = pick(kWzGlass, 5);
    const std::wstring th = Unquote(ShimGet(L"theme"));
    g_wzSt.theme = -1;
    for (int i = 0; i < 7; i++) if (th == kWzThemes[i].id) g_wzSt.theme = i;
    if (g_wzSt.theme < 0) {
        static const PCWSTR k[] = {L"backgroundColor", L"accentColor", L"textColor"};
        for (int i = 0; i < 3; i++) { const COLORREF c = ParseHex(Unquote(ShimGet(k[i]))); g_wzSt.col[i] = GetRValue(c) << 16 | GetGValue(c) << 8 | GetBValue(c); }
        static const bool was = WzOn(SW_COLOURS);  // read before the first page
        if (g_wzMine.id && was == WzOn(SW_COLOURS)) g_wzSt.theme = 7;
        if (WzOn(SW_COLOURS)) { g_wzSt.col[0] = 0x2b1a2e; g_wzSt.col[1] = 0xff9f7a; g_wzSt.col[2] = 0xffeee0; }  // an example: a sunset
        for (int i = 0; i < 7; i++) if (th == L"custom" && !WzOn(SW_COLOURS) && g_wzSt.col[0] == kWzThemes[i].bg && g_wzSt.col[1] == kWzThemes[i].accent) g_wzSt.theme = i;  // a new install: the first theme, by its colours
    } else { const WzTheme& t = kWzThemes[g_wzSt.theme]; g_wzSt.col[0] = t.bg; g_wzSt.col[1] = t.accent; g_wzSt.col[2] = t.text; }
    for (int i = 0; i < SW_N; i++) g_wzSt.on[i] = WzOn(i);
}
static void WzPut(int i) {  // one setting back to what it was
    WritePrivateProfileStringW(L"settings", kWzKeys[i], g_wzHad[i] ? g_wzOrig[i].c_str() : nullptr, ShimIni().c_str());
}
static void WzRevert() {
    for (int i = 0; i < (int)ARRAYSIZE(kWzKeys); i++) WzPut(i);
    SetAutostart(g_wzAutoOrig);
    WzNotify();
}

// ---- motion: every moving number is a critically damped spring, found by its id; asking for it also steps it
struct WzSp { float x, v; };
static std::map<int, WzSp> g_wzSp;
static float Sp(int id, float to, float w = 13) {
    auto [it, first] = g_wzSp.try_emplace(id, WzSp{to, 0});
    WzSp& s = it->second;
    if (g_wzStill) s = {to, 0};
    const float y = s.x - to, j = s.v + w * y, e = expf(-w * g_wzDt);
    s.x = to + (y + j * g_wzDt) * e;
    s.v = (s.v - w * j * g_wzDt) * e;
    if (fabsf(s.x - to) < .003f && fabsf(s.v) < .02f) s = {to, 0}; else g_wzBusy = true;
    return s.x;
}
static D2D1_RECT_F SpR(int id, D2D1_RECT_F t, float w = 13) { return {Sp(id, t.left, w), Sp(id + 1, t.top, w), Sp(id + 2, t.right, w), Sp(id + 3, t.bottom, w)}; }
enum { SP_PAGE = 0, SP_STAGE = 10, SP_BAND = 20, SP_WIN = 30, SP_COL = 40, SP_BAR = 50, SP_NEXT = 60, SP_DOT = 70, SP_RING = 80, SP_KNOB = 100, SP_FOCUS = 120, SP_FX = 130, SP_HOVER = 200, SP_CARD = 300 };

// ---- drawing
static ID2D1Factory* g_wzD2d;
static IDWriteFactory* g_wzDw;
static ID2D1HwndRenderTarget* g_wzHrt;
static ID2D1RenderTarget* g_wzRt;
static ID2D1SolidColorBrush* g_wzBr;
static ID2D1Bitmap* g_wzBmp;
static Gdiplus::Bitmap* g_wzBanner;  // banner.jpg, resource 2
static IDWriteTextFormat *g_wzF, *g_wzFB, *g_wzFS, *g_wzFT, *g_wzFC;  // text, bold, small, title, the clock in the picture
static float g_wzA = 1;  // everything drawn is this visible

static D2D1_RECT_F RF(float x, float y, float w, float h) { return D2D1::RectF(x, y, x + w, y + h); }
static float Mix(float a, float b, float t) { return a + (b - a) * t; }
static D2D1_RECT_F MixR(D2D1_RECT_F a, D2D1_RECT_F b, float t) { return {Mix(a.left, b.left, t), Mix(a.top, b.top, t), Mix(a.right, b.right, t), Mix(a.bottom, b.bottom, t)}; }
static D2D1_COLOR_F MixC(D2D1_COLOR_F a, D2D1_COLOR_F b, float t) { return {Mix(a.r, b.r, t), Mix(a.g, b.g, t), Mix(a.b, b.b, t), 1}; }
static D2D1_COLOR_F CF(COLORREF c) { return D2D1::ColorF(GetRValue(c) / 255.f, GetGValue(c) / 255.f, GetBValue(c) / 255.f); }
static ID2D1SolidColorBrush* Ink(D2D1_COLOR_F c, float a) { c.a = std::clamp(a * g_wzA, 0.f, 1.f); g_wzBr->SetColor(c); return g_wzBr; }
static void Box(D2D1_RECT_F r, float rad, D2D1_COLOR_F c, float a = 1) { if (a * g_wzA > .004f) g_wzRt->FillRoundedRectangle(D2D1::RoundedRect(r, rad, rad), Ink(c, a)); }
static void Edge(D2D1_RECT_F r, float rad, D2D1_COLOR_F c, float w = 1, float a = 1) {  // a line just inside r
    const float h = w / 2;
    if (a * g_wzA > .004f) g_wzRt->DrawRoundedRectangle(D2D1::RoundedRect({r.left + h, r.top + h, r.right - h, r.bottom - h}, rad, rad), Ink(c, a), w);
}
static void Disc(float x, float y, float r, D2D1_COLOR_F c, float a = 1) { if (a * g_wzA > .004f) g_wzRt->FillEllipse(D2D1::Ellipse({x, y}, r, r), Ink(c, a)); }
static void Say(PCWSTR t, D2D1_RECT_F r, IDWriteTextFormat* f, D2D1_COLOR_F c, float a = 1, int al = 0, bool top = false) {  // al: 0 left, 1 centre
    if (a * g_wzA <= .004f) return;
    f->SetTextAlignment(al ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
    f->SetParagraphAlignment(top ? DWRITE_PARAGRAPH_ALIGNMENT_NEAR : DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    g_wzRt->DrawText(t, (UINT32)wcslen(t), f, r, Ink(c, a));
}

// ---- the cards of each page
static int WzCount(int s) { return s == 0 ? 3 : s == 1 ? 9 : s == 2 ? (g_wzMine.id ? 13 : 12) : s < 5 ? 6 : s == 5 ? 5 : 4; }
static int WzSwAt(int s, int k) { return s == 1 ? (k == 7 ? SW_TASKBAR : k == 8 ? SW_AUTO : -1) : s == 3 ? SW_CLOCK + k : s == 4 ? SW_SPOT + k : -1; }  // the switch on card k of page s
static D2D1_RECT_F WzCardAt(int s, int k) {
    switch (s) {
        case 0: return RF(40 + k * 272.f, 372, 256, 72);
        case 1: return k < 4 ? RF(40 + k * 97.f, 150, 89, 96) : k < 7 ? RF(40 + (k - 4) * 129.f, 304, 122, 84) : RF(40 + (k - 7) * 194.f, 402, 186, 44);
        case 2:
            if (k >= 7 && k < 12) return RF(40 + (k - 7) * 77.f, 396, 72, 40);  // the seven themes, the glass effects, then your own colours
            if (k == 12) k = 7;
            return RF(40 + (k % 4) * 97.f, 150 + (k / 4) * 100.f, 89, 90);
        case 3: return RF(40, 150 + k * 54.f, 380, 49);
        case 4: return RF(40, 146 + k * 47.f, 380, 44);  // seven rows: a little closer
        case 5: return RF(40, 150 + k * 54.f, 380, 49);  // the extras
        default: return RF(40 + (k % 2) * 408.f, 276 + (k / 2) * 98.f, 392, 86);
    }
}
// where card k goes on page s: to its own place, or into the nearest card when that page has fewer
static int WzNear(int s, D2D1_RECT_F r) {
    int best = 0;
    float d = 1e9f;
    for (int i = 0; i < WzCount(s); i++) {
        const D2D1_RECT_F q = WzCardAt(s, i);
        const float e = hypotf(q.left + q.right - r.left - r.right, q.top + q.bottom - r.top - r.bottom);
        if (e < d) { d = e; best = i; }
    }
    return best;
}
// The extras. A click installs or opens the steps at once; "Cancel and undo" cannot take these back.
static bool g_wzSend, g_wzFind;  // LocalSend, the file search helper: already on this PC
static void WzExtrasRead() {
    g_wzSend = false;
    for (PCWSTR p : {L"%ProgramFiles%\\LocalSend\\localsend_app.exe", L"%LOCALAPPDATA%\\Programs\\LocalSend\\localsend_app.exe"})
        if (WCHAR b[MAX_PATH]; ExpandEnvironmentStringsW(p, b, MAX_PATH)) g_wzSend |= GetFileAttributesW(b) != INVALID_FILE_ATTRIBUTES;
    HANDLE m = OpenMutexW(SYNCHRONIZE, FALSE, L"Global\\FrameShellIndexHelper");  // it runs elevated: "access denied" also means it is there
    g_wzFind = m || GetLastError() == ERROR_ACCESS_DENIED;
    if (m) CloseHandle(m);
}
static void WzExtra(int k) {
    if (k == 0 && !g_wzSend) {  // winget in its own window, so the progress is in sight
        if ((INT_PTR)ShellExecuteW(g_wz, nullptr, L"winget.exe", L"install --id LocalSend.LocalSend --exact --source winget --accept-source-agreements --accept-package-agreements", nullptr, SW_SHOWNORMAL) <= 32)
            ShellExecuteW(g_wz, nullptr, L"https://localsend.org/download", nullptr, nullptr, SW_SHOWNORMAL);
    } else if (k == 1 && !g_wzFind) IndexHelper(L"/install");
    else if (k == 2) SpeedCraftSteps(g_wz);
    else if (k == 4) ShellExecuteW(g_wz, nullptr, L"https://github.com/limat3/aurelia-browser", nullptr, nullptr, SW_SHOWNORMAL);
    else if (k == 3) {
        WzSet(L"heliumTabs", L"true");  // the running bar writes the extension's folder
        for (int i = 0; i < 30 && GetFileAttributesW(ShimData(L"Helium tabs").c_str()) == INVALID_FILE_ATTRIBUTES; i++) Sleep(100);
        TabSteps(g_wz, HeliumExe().empty());
    }
}
static const WzTheme& WzThemeOf(int k) { return k == 12 ? g_wzMine : kWzThemes[k]; }
static void WzClick(int k) {
    const int s = g_wzStep;
    if (const int w = WzSwAt(s, k); w >= 0) WzFlip(w);
    else if (s == 5) { WzExtra(k); WzExtrasRead(); }
    else if (s == 1) { const WzOpt& o = k < 4 ? kWzSide[k] : kWzStyle[k - 4]; WzSet(o.key, o.val); }
    else if (s == 2 && k >= 7 && k < 12) WzSet(kWzGlass[k - 7].key, kWzGlass[k - 7].val);
    else if (s == 2 && k == 12) { for (int i = 0; i < (int)ARRAYSIZE(kWzKeys); i++) if (!wcscmp(kWzKeys[i], L"theme")) WzPut(i); WzNotify(); }
    else if (s == 2) WzSet(L"theme", kWzThemes[k].id);  // wallpaper colours stay as the user has them
    WzRead();
}
// what stands on card k of page s, drawn for a card at r
static void WzInside(int s, int k, D2D1_RECT_F r) {
    const D2D1_COLOR_F tx = CF(kText), dim = CF(kDim), off = CF(kOff), acc = CF(kAccent);
    const float x = r.left, y = r.top, w = r.right - r.left, h = r.bottom - r.top;
    auto two = [&](PCWSTR a, PCWSTR b, float dy, float right) {
        Say(a, RF(x + 16, y + dy, w - 16 - right, 20), g_wzFB, tx);
        Say(b, RF(x + 16, y + dy + 20, w - 16 - right, h - dy - 22), g_wzFS, dim, 1, 0, true);
    };
    if (s == 0) {
        static const PCWSTR a[] = {L"Place", L"Looks", L"Productivity"}, b[] = {L"The edge and the shape of the bar", L"Theme, glass and the fun parts", L"Search, gestures and your windows"};
        two(a[k], b[k], 15, 10);
    } else if (const int w0 = WzSwAt(s, k); w0 >= 0) {
        const WzSw& sw = kWzSwitch[w0];
        if (sw.sub) two(sw.label, sw.sub, 4, 62); else Say(sw.label, RF(x + 16, y, w - 78, h), g_wzFB, tx);
        const float on = Sp(SP_KNOB + w0, g_wzSt.on[w0] ? 1.f : 0.f, 22);
        const D2D1_RECT_F t = RF(r.right - 56, y + h / 2 - 11, 40, 22);
        Box(t, 11, MixC(off, acc, on));
        Disc(Mix(t.left + 11, t.right - 11, on), y + h / 2, 8, D2D1::ColorF(1, 1, 1));
    } else if (s == 5) {
        static const PCWSTR a[] = {L"LocalSend", L"Fast file search", L"SpeedCraft for video", L"Browser tabs on the bar", L"Aurelia Browser"},
            b[] = {L"Send files to and from your phone.", L"Find any file at once. Windows asks first.", L"Speed and zoom, for Edge, Chrome, Helium.", L"Helium, Edge or Chrome tabs on the bar.", L"Zero bloat, zero tracking, fluid with FrameShell."};
        two(a[k], b[k], 4, 86);
        const bool have = k == 0 ? g_wzSend : k == 1 && g_wzFind;
        const D2D1_RECT_F t = RF(r.right - 80, y + h / 2 - 13, 64, 26);
        Box(t, 13, have ? off : CF(kAction));
        Say(have ? L"Added" : k == 4 ? L"Get" : L"Add", t, g_wzFS, have ? tx : D2D1::ColorF(1, 1, 1), 1, 1);
    } else if (s == 1 && k < 4) {
        const D2D1_RECT_F scr = RF(x + 14, y + 16, w - 28, 40);
        const float q = 6;
        Edge(scr, 4, off, 1.5f);
        Box(k == 0 ? RF(scr.left, scr.top, q, 40) : k == 1 ? RF(scr.right - q, scr.top, q, 40) : k == 2 ? RF(scr.left, scr.top, w - 28, q) : RF(scr.left, scr.bottom - q, w - 28, q), 2, g_wzSt.side == k ? acc : off);
        Say(kWzSide[k].label, RF(x, y + 63, w, 24), g_wzFB, tx, 1, 1);
    } else if (s == 1) {
        const D2D1_COLOR_F c = g_wzSt.style == k - 4 ? acc : off;
        const float l = x + 14, rr = r.right - 14, m = y + 27;
        if (k == 4) Box({l, m - 6, rr, m + 6}, 2, c);
        if (k == 5) { Box({l, m - 6, l + 34, m + 6}, 6, c); Box({rr - 42, m - 6, rr, m + 6}, 6, c); }
        if (k == 6) {
            for (int i = 0; i < 3; i++) if (i == 1) Disc(l + 4 + i * 11, m, 3.6f, c); else g_wzRt->DrawEllipse(D2D1::Ellipse({l + 4 + i * 11, m}, 3, 3), Ink(c, 1), 1.4f);
            Box({(l + rr) / 2 - 9, m - 2, (l + rr) / 2 + 11, m + 2}, 2, c);
            for (int i = 0; i < 2; i++) g_wzRt->DrawEllipse(D2D1::Ellipse({rr - 4 - i * 12, m}, 3.6f, 3.6f), Ink(c, 1), 2);
        }
        Say(kWzStyle[k - 4].label, RF(x, y + 50, w, 24), g_wzFB, tx, 1, 1);
    } else if (s == 2 && k >= 7 && k < 12) {
        Say(kWzGlass[k - 7].label, r, g_wzFB, tx, 1, 1);
    } else if (s == 2) {
        const WzTheme& t = WzThemeOf(k);
        const D2D1_RECT_F p = RF(x + 7, y + 7, w - 14, 48);
        Box(p, 6, D2D1::ColorF(t.bg));
        Edge(p, 6, off, 1, .5f);
        Disc(p.left + 15, p.top + 16, 6, D2D1::ColorF(t.accent));
        Box(RF(p.left + 9, p.top + 32, w - 44, 5), 2.5f, D2D1::ColorF(t.text));
        Say(t.name, RF(x, y + 58, w, 28), g_wzFS, tx, 1, 1);
    } else {
        static const PCWSTR a[] = {L"Right-click the bar", L"Alt+Space", L"The icon near the clock", L"Changed your mind?"},
            b[] = {L"Opens Settings, where every option lives. Type in its search box to find one.", L"Spotlight: find apps and files, do sums, or search the web.",
                   L"Click it for Settings. Right-click it for the next wallpaper, updates and more.", L"Right-click the same icon and pick Setup wizard to come back here."};
        two(a[k], b[k], 12, 14);
    }
}

// ---- the picture of the screen. It is drawn on a 388 x 242 page of its own and scaled to where it stands.
static void WzStage(float p0, float pl, float pw) {  // how much of the first, the looks and the productivity page is here
    static const D2D1_RECT_F at[] = {RF(0, 0, 880, 248), RF(460, 150, 380, 238), RF(460, 150, 380, 238), RF(460, 150, 380, 238), RF(460, 150, 380, 238), RF(460, 150, 380, 238), RF(40, 40, 321, 200)};
    const D2D1_RECT_F st = SpR(SP_STAGE, at[g_wzStep], 11);
    const float rad = Sp(SP_STAGE + 4, g_wzStep ? 14.f : 0.f, 11), sw = st.right - st.left, sh = st.bottom - st.top, W = 388, H = 242;
    D2D1_COLOR_F c[3];  // background, accent, text
    for (int i = 0; i < 3; i++) {
        const D2D1_COLOR_F t = D2D1::ColorF(g_wzSt.col[i]);
        c[i] = {Sp(SP_COL + i * 3, t.r), Sp(SP_COL + i * 3 + 1, t.g), Sp(SP_COL + i * 3 + 2, t.b), 1};
    }
    const float lum = .3f * c[1].r + .59f * c[1].g + .11f * c[1].b;
    const D2D1_COLOR_F white = D2D1::ColorF(1, 1, 1), black = D2D1::ColorF(0, 0, 0), onAcc = lum > .55f ? D2D1::ColorF(.07f, .07f, .09f) : white;

    ID2D1RoundedRectangleGeometry* clip = nullptr;
    ID2D1Layer* layer = nullptr;
    g_wzD2d->CreateRoundedRectangleGeometry(D2D1::RoundedRect(st, rad, rad), &clip);
    g_wzRt->CreateLayer(nullptr, &layer);
    if (!clip || !layer) { if (clip) clip->Release(); if (layer) layer->Release(); return; }
    g_wzRt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), clip), layer);
    D2D1_MATRIX_3X2_F old;
    g_wzRt->GetTransform(&old);
    g_wzRt->SetTransform(D2D1::Matrix3x2F::Scale(sw / W, sh / H) * D2D1::Matrix3x2F::Translation(st.left, st.top) * old);

    // the wallpaper: two soft shapes in the accent, so glass has something to show
    const D2D1_COLOR_F wall = MixC(c[0], c[1], .30f);
    Box({0, 0, W, H}, 0, wall);
    Disc(330, 20, 150, MixC(c[0], c[1], .48f));
    Disc(40, 250, 130, MixC(c[0], c[1], .16f));

    const float tb = Sp(SP_BAR, g_wzSt.on[SW_TASKBAR] ? 0.f : 1.f), floor = H - tb * 15;  // the Windows taskbar, when it stays
    const int side = std::max(g_wzSt.side, 0);
    const float th = 17;
    const float end = g_wzSt.on[SW_TASKBAR] ? H : H - 15;  // the bar ends above the taskbar
    const D2D1_RECT_F b = SpR(SP_BAND, side == 0 ? D2D1::RectF(0, 0, th, end) : side == 1 ? D2D1::RectF(W - th, 0, W, end) : side == 2 ? D2D1::RectF(0, 0, W, th) : D2D1::RectF(0, end - th, W, end), 12);
    const float vert = Sp(SP_BAR + 1, side < 2 ? 1.f : 0.f, 12), isl = Sp(SP_BAR + 2, g_wzSt.style == 1 ? 1.f : 0.f), hy = Sp(SP_BAR + 3, g_wzSt.style == 2 ? 1.f : 0.f);
    static const float kGlass[] = {1, .62f, .22f, .34f, .85f};
    const int gl = std::max(g_wzSt.glass, 0);
    const float ga = Sp(SP_BAR + 4, kGlass[gl]), shine = Sp(SP_BAR + 5, gl == 3 ? .75f : gl == 1 || gl == 2 ? .22f : 0.f), wg = Sp(SP_BAR + 6, g_wzSt.on[SW_CLOCK] ? 1.f : 0.f),
                spot = Sp(SP_BAR + 7, g_wzSt.on[SW_SPOT] ? 1.f : 0.f) * pw, fing = Sp(SP_BAR + 8, g_wzSt.on[SW_GEST] ? 1.f : 0.f) * pw;
    auto fx = [&](int sw, float w = 9) { return Sp(SP_FX + sw, g_wzSt.on[sw] ? 1.f : 0.f, w); };
    const float font = fx(SW_FONT), bub = fx(SW_BUBBLES) * pl, vis = fx(SW_VIS, 5) * pl, trail = fx(SW_TRAIL, 6) * pl, alt = fx(SW_ALTTAB) * pw, live = fx(SW_LIVE) * pw, meet = fx(SW_MEET) * pw, sort = fx(SW_SORT) * pw;

    // a window, which makes room for the bar and the desktop clock
    const D2D1_RECT_F win = SpR(SP_WIN, {(g_wzSt.on[SW_CLOCK] ? 158.f : 70.f) + (side == 0 ? 12 : 0), 46.f + (side == 2 ? 10 : 0), 346.f - (side == 1 ? 12 : 0), 196.f - (side == 3 ? 10 : 0) - (g_wzSt.on[SW_TASKBAR] ? 0 : 8)}, 11);
    const D2D1_COLOR_F pane = MixC(c[0], c[2], .10f);
    Box({win.left - 1, win.top + 3, win.right + 1, win.bottom + 5}, 9, black, .18f);
    Box(win, 8, pane);
    for (int i = 0; i < 3; i++) Disc(win.right - 12 - i * 9.f, win.top + 11, 2.4f, c[2], .35f);
    Box(RF(win.left + 12, win.top + 26, (win.right - win.left) * .46f, 7), 3.5f, c[1]);
    for (int i = 0; i < 4; i++) Box(RF(win.left + 12, win.top + 44 + i * 13.f, (win.right - win.left - 24) * (i == 3 ? .55f : 1 - i * .08f), 4.5f), 2.2f, c[2], .28f);

    const float keep = g_wzA;
    g_wzA = keep * wg * (1 - alt * .85f);  // the desktop clock, behind the Alt+Tab cards
    Say(L"10:24", RF(38, 84, 110, 40), g_wzFC, c[2], 1);
    Box(RF(40, 124, 52, 4.5f), 2.2f, c[2], .6f);
    g_wzA = keep * std::min(1.f, tb);
    Box({0, floor, W, H}, 0, MixC(D2D1::ColorF(0x1f1f1f), white, lum > .9f ? .9f : 0), .96f);
    for (int i = 0; i < 5; i++) Box(RF(W / 2 - 28 + i * 12.f, floor + 4, 7, 7), 2, white, i ? .5f : .95f);
    g_wzA = keep;

    // the frame and the bar. d is a distance along the bar: from its start, or from its end when negative
    Edge({0, 0, W, floor}, 13, c[0], 3.5f, std::max(ga, .35f) * (1 - hy * .6f));
    auto pt = [&](float d, bool mid = false) {
        const float cx = (b.left + b.right) / 2, cy = (b.top + b.bottom) / 2;
        const float hx = mid ? cx + d : d < 0 ? b.right + d : b.left + d, vy = mid ? cy + d : d < 0 ? b.bottom + d : b.top + d;
        return D2D1::Point2F(Mix(hx, cx, vert), Mix(cy, vy, vert));
    };
    auto cap = [&](float d0, float d1) {  // a stretch of the bar
        const D2D1_RECT_F hr = d0 < 0 ? D2D1::RectF(b.right + d0, b.top, b.right + d1, b.bottom) : D2D1::RectF(b.left + d0, b.top, b.left + d1, b.bottom);
        const D2D1_RECT_F vr = d0 < 0 ? D2D1::RectF(b.left, b.bottom + d0, b.right, b.bottom + d1) : D2D1::RectF(b.left, b.top + d0, b.right, b.top + d1);
        return MixR(hr, vr, vert);
    };
    Box(b, 0, c[0], ga * (1 - isl));
    if (shine > .01f && isl < .99f) Edge(b, 0, white, 1, shine * (1 - isl) * .7f);
    if (isl > .01f) {  // the islands pull apart out of the solid bar
        const float len = Mix(b.right - b.left, b.bottom - b.top, vert), more = 92 + 30 * std::max(bub, live);
        for (const D2D1_RECT_F& r : {cap(0, Mix(len / 2, 70, isl)), cap(-Mix(len / 2, more, isl), -.01f)}) { Box(r, 7 * isl, c[1], isl * std::max(ga, .6f)); Edge(r, 7 * isl, white, 1, shine * isl * .7f); }
    }
    const D2D1_COLOR_F ink = MixC(c[2], onAcc, isl);
    for (int i = 0; i < 4; i++) {  // app icons, which turn into the workspace dots of the Hyprland look
        const D2D1_POINT_2F q = pt(15 + i * 13.f);
        const float h = Mix(4, 3, hy);
        Box({q.x - h, q.y - h, q.x + h, q.y + h}, Mix(Mix(.6f, 3.2f, font), 3, hy), i == 1 ? MixC(ink, c[1], 1 - isl) : ink, i == 1 ? 1 : Mix(.85f, .4f, hy));
    }
    const D2D1_POINT_2F e0 = pt(-22), e1 = pt(0, true), ck = {Mix(e0.x, e1.x, hy), Mix(e0.y, e1.y, hy)};  // the clock goes to the middle
    const float ca = Mix(12, 2.5f, vert), cb = Mix(2.5f, 12, vert);
    Box({ck.x - ca, ck.y - cb, ck.x + ca, ck.y + cb}, 2.5f, ink);
    for (int i = 0; i < 3; i++) {  // the buttons, which turn into the ring gauges
        const D2D1_POINT_2F q = pt(-Mix(46, 14, hy) - i * 13.f);
        Disc(q.x, q.y, Mix(3, 1.2f, hy), ink, .85f * (1 - hy));
        if (hy > .01f) g_wzRt->DrawEllipse(D2D1::Ellipse(q, 3.8f, 3.8f), Ink(i == 1 ? c[1] : ink, hy), 2);
    }

    // the island beside the clock, half full, or three small meters by the buttons
    {
        const D2D1_POINT_2F q = pt(-Mix(92, 30, hy));
        const float hw = Mix(13, 3.5f, vert) * std::max(bub, .01f), hh = Mix(3.5f, 13, vert) * std::max(bub, .01f);
        const D2D1_COLOR_F bc = D2D1::ColorF(0xa6e3a1);
        g_wzA = keep * bub;
        Box({q.x - hw, q.y - hh, q.x + hw, q.y + hh}, std::min(hw, hh), MixC(c[0], bc, .25f));
        g_wzRt->PushAxisAlignedClip({q.x - hw, q.y - hh, q.x + hw * Mix(.2f, 1, vert), q.y + hh}, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        Box({q.x - hw, q.y - hh, q.x + hw, q.y + hh}, std::min(hw, hh), bc);
        g_wzRt->PopAxisAlignedClip();
    }
    g_wzA = keep * live;
    for (int i = 0; i < 3; i++) {
        const D2D1_POINT_2F q = pt(-Mix(84, 52, hy) - i * 9.f);
        Box({q.x - 2.5f, q.y - 6, q.x + 2.5f, q.y + 6}, 1.5f, ink, .3f);
        Box({q.x - 2.5f, q.y + 6 - (4 + i * 3.f) * live, q.x + 2.5f, q.y + 6}, 1.5f, MixC(c[1], ink, isl));
    }
    g_wzA = keep * vis;  // the music bars rise on the bar
    for (int i = 0; i < 5; i++) {
        const D2D1_POINT_2F q = pt(-42 + i * 6.f, false);
        const float hh = (3 + (i * 7 % 5) * 1.6f) * vis;
        Box({q.x - 2, q.y - hh, q.x + 2, q.y + hh}, 2, MixC(c[1], ink, isl));
    }
    g_wzA = keep * std::min(1.f, trail * 2);
    for (int i = 0; i < 40; i++) {  // the trail, and the pointer at its head
        const float u = i / 39.f * trail, x = 150 + u * 150, y = 186 - 30 * sinf(u * 4.2f);
        Disc(x, y, .8f + 2.6f * i / 39.f, c[1], (i + 1) / 40.f);
    }
    if (trail > .02f) {
        const float x = 150 + trail * 150, y = 186 - 30 * sinf(trail * 4.2f);
        ID2D1PathGeometry* pg = nullptr;
        ID2D1GeometrySink* sk = nullptr;
        if (SUCCEEDED(g_wzD2d->CreatePathGeometry(&pg)) && SUCCEEDED(pg->Open(&sk))) {
            const D2D1_POINT_2F a[] = {{x, y + 15}, {x + 3.6f, y + 11.5f}, {x + 6.4f, y + 17.5f}, {x + 9, y + 16.4f}, {x + 6.3f, y + 10.6f}, {x + 10.8f, y + 10.6f}};
            sk->BeginFigure({x, y}, D2D1_FIGURE_BEGIN_FILLED);
            sk->AddLines(a, ARRAYSIZE(a));
            sk->EndFigure(D2D1_FIGURE_END_CLOSED);
            sk->Close();
            g_wzRt->FillGeometry(pg, Ink(white, 1));
            g_wzRt->DrawGeometry(pg, Ink(black, .8f), 1);
        }
        if (sk) sk->Release();
        if (pg) pg->Release();
    }
    g_wzA = keep * alt;  // Alt+Tab: three windows, the middle one picked
    for (int i : {0, 2, 1}) {
        const float w = i == 1 ? 84 : 64, h = w * .62f, x = 194 + (i - 1) * 74 * alt, y = 124;
        const D2D1_RECT_F q = {x - w / 2, y - h / 2, x + w / 2, y + h / 2};
        Box({q.left - 1, q.top + 2, q.right + 1, q.bottom + 4}, 6, black, .3f);
        Box(q, 5, i == 1 ? MixC(c[0], c[2], .16f) : MixC(c[0], c[2], .06f));
        Box(RF(q.left + 7, q.top + 9, w * .45f, 5), 2.5f, i == 1 ? c[1] : c[2], i == 1 ? 1 : .5f);
        for (int l = 0; l < 2; l++) Box(RF(q.left + 7, q.top + 20 + l * 8.f, w * (.75f - l * .2f), 3), 1.5f, c[2], .35f);
        if (i == 1) Edge(q, 5, c[1], 1.8f);
    }
    g_wzA = keep * meet;  // a reminder slides in
    {
        const D2D1_RECT_F q = RF(Mix(268, 250, meet), 187, 112, 30);
        Box({q.left, q.top + 2, q.right, q.bottom + 4}, 8, black, .25f);
        Box(q, 8, MixC(c[0], c[2], .08f));
        Edge(q, 8, c[1], 1, .7f);
        Box(RF(q.left + 9, q.top + 10, 13, 10), 2.5f, c[1]);
        g_wzRt->DrawLine({q.left + 25, q.top + 12}, {q.left + 25, q.top + 18}, Ink(c[1], 1), 2.5f);
        Box(RF(q.left + 35, q.top + 9, 62, 4), 2, c[2], .85f);
        Box(RF(q.left + 35, q.top + 17, 40, 4), 2, c[2], .4f);
    }
    g_wzA = keep * sort;  // two folders, and a file that drops into one
    for (int i = 0; i < 2; i++) {
        const float x = 32 + i * 34.f, y = 186;
        Box(RF(x, y - 3, 12, 6), 2, c[1]);
        Box(RF(x, y, 27, 18), 3, c[1], .92f);
    }
    Box(RF(39, Mix(146, 164, sort), 12, 15), 2, white, .95f);
    g_wzA = keep;

    // the Spotlight box and a three-finger swipe
    g_wzA = keep * spot;
    const D2D1_RECT_F sb = RF(104, Mix(62, 52, spot), 180, 28);
    Box({sb.left, sb.top + 4, sb.right, sb.bottom + 5}, 14, black, .25f);
    Box(sb, 14, MixC(c[0], c[2], .04f));
    Edge(sb, 14, c[1], 1.2f, .8f);
    g_wzRt->DrawEllipse(D2D1::Ellipse({sb.left + 16, sb.top + 13}, 4, 4), Ink(c[2], 1), 1.5f);
    g_wzRt->DrawLine({sb.left + 19, sb.top + 16}, {sb.left + 22.5f, sb.top + 19.5f}, Ink(c[2], 1), 1.5f);
    Box(RF(sb.left + 30, sb.top + 11.5f, 62, 5), 2.5f, c[2], .5f);
    g_wzA = keep * fing;
    for (int i = 0; i < 3; i++) {
        const float x = 236 + i * 17.f + fing * 22, y = 172 - (i == 1 ? 7 : 0);
        Box({x - 36 * fing, y - 5, x + 5, y + 5}, 5, white, .22f);
        Disc(x, y, 6, white, .92f);
    }
    g_wzA = keep;
    g_wzRt->SetTransform(old);

    if (const float fade = std::clamp(p0 * 2.6f - 1.3f, 0.f, 1.f); g_wzBmp && fade > 0) {  // the banner, which the page change shrinks into the picture
        const D2D1_SIZE_F bs = g_wzBmp->GetSize();
        const float k = std::max(sw / bs.width, sh / bs.height), w = bs.width * k, h = bs.height * k;
        g_wzRt->DrawBitmap(g_wzBmp, RF((st.left + st.right - w) / 2, (st.top + st.bottom - h) / 2, w, h), fade * g_wzA);
    }
    g_wzRt->PopLayer();
    layer->Release();
    clip->Release();
    Edge(st, rad, CF(kLine), 1, 1 - p0);
}

static void WzScene(float dt) {
    g_wzDt = dt;
    g_wzBusy = false;
    g_wzA = 1;
    g_wzRt->Clear(CF(kBg));
    const D2D1_COLOR_F tx = CF(kText), dim = CF(kDim), acc = CF(kAccent), line = CF(kLine), panel = CF(kPanel);
    float p[kWzSteps], vis[kWzSteps];  // how much of each page is here
    for (int i = 0; i < kWzSteps; i++) { p[i] = Sp(SP_PAGE + i, i == g_wzStep ? 1.f : 0.f, 12); vis[i] = std::clamp(p[i] * 1.7f - .7f, 0.f, 1.f); }
    WzStage(p[0], p[3], p[4]);

    static const PCWSTR kTitle[] = {L"Welcome to FrameShell", L"Place your bar", L"Choose a look", L"Make it yours", L"Get things done", L"Add the extras", L"You are all set"};
    static const PCWSTR kSub[] = {L"Five short steps. Your real bar changes while you choose.", L"Pick an edge and a shape.", L"Pick a colour theme and a glass effect.",
                                  L"The looks. Switch on what you like.", L"The helpers. Switch on what you need.", L"Each one is added only when you click it.", L"Your bar is ready. This is how you get around."};
    for (int i = 0; i < kWzSteps; i++) {
        if (vis[i] <= 0) continue;
        g_wzA = i == kWzLast ? std::clamp(p[i] * 9 - 8, 0.f, 1.f) : vis[i];  // the last title waits until the picture has passed
        const float x = i == kWzLast ? 393.f : 40.f, y = (i == 0 ? 278.f : i == kWzLast ? 92.f : 38.f) + (1 - p[i]) * (i < g_wzStep ? -22 : 22);
        Say(kTitle[i], RF(x, y, 460, 42), g_wzFT, tx);
        Say(kSub[i], RF(x, y + 44, i && i < kWzLast ? 400.f : 460.f, 24), g_wzF, dim);
        if (i == 1) Say(L"Shape", RF(40, 272, 200, 24), g_wzFB, tx);
        if (i == 2) Say(L"Glass", RF(40, 364, 200, 24), g_wzFB, tx);
        if (i && i < kWzLast) Say(i == 5 ? L"What you add stays, even if you cancel." : i > 2 ? L"A preview. Your own screen follows along." : L"A preview. Your real bar changes too.", RF(460, 396, 380, 22), g_wzFS, dim, 1, 1);
    }
    g_wzA = 1;

    // the cards: card k of one page becomes card k of the next; extra ones split off from, or melt into, the others
    const int n = WzCount(g_wzStep);
    const int sel[2] = {g_wzStep == 1 ? g_wzSt.side : g_wzStep == 2 ? (g_wzSt.theme == 7 ? 12 : g_wzSt.theme) : -1,
                        g_wzStep == 1 ? (g_wzSt.style < 0 ? -1 : g_wzSt.style + 4) : g_wzStep == 2 && g_wzSt.glass >= 0 ? g_wzSt.glass + 7 : -1};
    D2D1_RECT_F now[13];
    for (int k = 0; k < 13; k++) {
        const float a = Sp(SP_CARD + k * 8 + 4, k < n ? 1.f : 0.f, 14);
        static D2D1_RECT_F to[13];
        if (k < n) to[k] = WzCardAt(g_wzStep, k);
        else if (g_wzMoved) to[k] = WzCardAt(g_wzStep, WzNear(g_wzStep, to[k]));
        const D2D1_RECT_F r = now[k] = SpR(SP_CARD + k * 8, to[k], 13.5f - k * .1f);
        if (a <= .004f) continue;
        int hit = -1;
        for (int i = 0; i < (int)g_wzHits.size(); i++) if (g_wzHits[i].id == WZ_CARD && g_wzHits[i].card == k) hit = i;
        const float hov = Sp(SP_HOVER + k, hit >= 0 && hit == g_wzHover ? 1.f : 0.f, 24);
        g_wzA = a;
        Box(r, 11, MixC(panel, CF(kCardHi), hov));
        Box(r, 11, acc, .08f * Sp(SP_HOVER + 20 + k, k == sel[0] || k == sel[1] ? 1.f : 0.f, 16));
        Edge(r, 11, line);
        g_wzRt->PushAxisAlignedClip(r, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        for (int s = 0; s < kWzSteps; s++) {
            if (k >= WzCount(s) || vis[s] <= 0) continue;
            const D2D1_RECT_F o = WzCardAt(s, k);
            const float ox = (r.left + r.right - o.left - o.right) / 2, oy = (r.top + r.bottom - o.top - o.bottom) / 2;
            g_wzA = a * vis[s];
            WzInside(s, k, {o.left + ox, o.top + oy, o.right + ox, o.bottom + oy});  // it rides on the middle of the card
        }
        g_wzRt->PopAxisAlignedClip();
        g_wzA = 1;
    }
    g_wzMoved = false;
    // the two selections: one outline each. It sits on its card, and slides over from the card before
    for (int i = 0; i < 2; i++) {
        static int on[2] = {-1, -1};
        static D2D1_RECT_F last[2];
        const int id = SP_RING + i * 8;
        if (sel[i] >= 0 && sel[i] != on[i]) {
            const D2D1_RECT_F& c = now[sel[i]];
            const bool seen = on[i] >= 0 && g_wzSp[id + 4].x > .1f;
            const float d[4] = {last[i].left - c.left, last[i].top - c.top, last[i].right - c.right, last[i].bottom - c.bottom};
            for (int q = 0; q < 4; q++) g_wzSp[id + q] = {seen ? d[q] : 0, 0};
            on[i] = sel[i];
        }
        const D2D1_RECT_F o = SpR(id, {}, 15);
        const float a = Sp(id + 4, sel[i] >= 0 ? 1.f : 0.f, 20);
        if (on[i] < 0) continue;
        const D2D1_RECT_F& c = now[on[i]];
        last[i] = {c.left + o.left, c.top + o.top, c.right + o.right, c.bottom + o.bottom};
        Edge(last[i], 11, acc, 2, a);
    }

    // the footer: skip, the steps, back and next
    const float hs = Sp(SP_NEXT + 4, g_wzHover >= 0 && g_wzHits[g_wzHover].id == WZ_SKIP ? 1.f : 0.f, 24), hb = Sp(SP_NEXT + 5, g_wzHover >= 0 && g_wzHits[g_wzHover].id == WZ_BACK ? 1.f : 0.f, 24),
                hn = Sp(SP_NEXT + 6, g_wzHover >= 0 && g_wzHits[g_wzHover].id == WZ_NEXT ? 1.f : 0.f, 24);
    Say(L"Skip setup", RF(40, 494, 200, 38), g_wzF, MixC(dim, tx, hs), vis[0]);
    Say(L"Cancel and undo", RF(40, 494, 200, 38), g_wzF, MixC(dim, tx, hs), std::min(1.f, vis[1] + vis[2] + vis[3] + vis[4] + vis[5]));
    for (int i = 0; i < kWzSteps; i++) Disc(440 + (i - kWzLast / 2.f) * 18, 513, 4, CF(kOff));
    const float dl = Sp(SP_DOT, 440 + (g_wzStep - kWzLast / 2.f) * 18, 20), dr = Sp(SP_DOT + 1, 440 + (g_wzStep - kWzLast / 2.f) * 18, 11);  // one side leads, so it stretches as it moves
    Box({std::min(dl, dr) - 5, 508, std::max(dl, dr) + 5, 518}, 5, acc);
    const float bk = 1 - vis[0];
    g_wzA = bk;
    const D2D1_RECT_F br = RF(Mix(740, 632, std::clamp(1 - p[0], 0.f, 1.f)), 494, 100, 38);
    Box(br, 10, MixC(panel, CF(kCardHi), hb));
    Edge(br, 10, CF(kOff));
    Say(L"Back", br, g_wzFB, tx, 1, 1);
    g_wzA = 1;
    const D2D1_RECT_F nr = SpR(SP_NEXT, g_wzStep ? RF(740, 494, 100, 38) : RF(700, 494, 140, 38));
    Box(nr, 10, MixC(CF(kAction), CF(kActHi), hn));
    const D2D1_COLOR_F white = D2D1::ColorF(1, 1, 1);
    Say(L"Get started", nr, g_wzFB, white, vis[0], 1);
    Say(L"Next", nr, g_wzFB, white, std::min(1.f, p[1] + p[2] + p[3] + p[4] + p[5]), 1);
    Say(L"Finish", nr, g_wzFB, white, vis[kWzLast], 1);
    if (g_wzFocus >= 0 && g_wzFocus < (int)g_wzHits.size()) {  // moving with the Tab key
        D2D1_RECT_F r = g_wzHits[g_wzFocus].r;
        r = {r.left - 4, r.top - 4, r.right + 4, r.bottom + 4};
        Edge(SpR(SP_FOCUS, r, 20), 14, tx, 2);
    }
}

static void WzGo(int step) {
    const int old = g_wzStep, was = WzCount(old);
    g_wzStep = std::clamp(step, 0, kWzSteps - 1);
    for (int k = was; k < WzCount(g_wzStep); k++)  // a card that was not there starts on one that was
        if (auto a = g_wzSp.find(SP_CARD + k * 8 + 4); a != g_wzSp.end() && a->second.x < .02f)
            for (int i = 0, from = WzNear(old, WzCardAt(g_wzStep, k)); i < 4; i++) g_wzSp[SP_CARD + k * 8 + i] = g_wzSp[SP_CARD + from * 8 + i];
    g_wzMoved = true;
    if (g_wzStep == 5) {  // the guide has asked: the bar does not install LocalSend by itself after this
        WzExtrasRead();
        WritePrivateProfileStringW(L"state", L"localSendTried", L"1", ShimState().c_str());
    }
    g_wzHits.clear();
    if (g_wzStep < kWzLast) for (int k = 0; k < WzCount(g_wzStep); k++) g_wzHits.push_back({WzCardAt(g_wzStep, k), WZ_CARD, k});
    if (g_wzStep < kWzLast) g_wzHits.push_back({RF(34, 494, g_wzStep ? 128.f : 86.f, 38), WZ_SKIP, 0});
    if (g_wzStep) g_wzHits.push_back({RF(632, 494, 100, 38), WZ_BACK, 0});
    g_wzHits.push_back({g_wzStep ? RF(740, 494, 100, 38) : RF(700, 494, 140, 38), WZ_NEXT, 0});
    g_wzHover = g_wzFocus = -1;
}
static void WzNext() {
    if (g_wzStep < kWzSteps - 1) { WzGo(g_wzStep + 1); return; }
    g_wzDone = true;
    WzNotify();  // what was added a moment ago gets its button
    DestroyWindow(g_wz);
}
static void WzDo(WzHit h) {
    if (h.id == WZ_NEXT) WzNext();
    else if (h.id == WZ_BACK) WzGo(g_wzStep - 1);
    else if (h.id == WZ_SKIP) SendMessageW(g_wz, WM_CLOSE, 0, 0);
    else if (g_wzStep == 0) WzGo(h.card == 2 ? 4 : h.card + 1);  // place, looks, productivity
    else WzClick(h.card);
}

static bool WzFormats() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_wzD2d)) || FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&g_wzDw))) return false;
    auto mk = [](float px, DWRITE_FONT_WEIGHT wt) { IDWriteTextFormat* f = nullptr; g_wzDw->CreateTextFormat(L"Segoe UI", nullptr, wt, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, px, L"", &f); return f; };
    g_wzF = mk(14, DWRITE_FONT_WEIGHT_NORMAL); g_wzFB = mk(14, DWRITE_FONT_WEIGHT_SEMI_BOLD); g_wzFS = mk(12.5f, DWRITE_FONT_WEIGHT_NORMAL);
    g_wzFT = mk(30, DWRITE_FONT_WEIGHT_SEMI_BOLD); g_wzFC = mk(34, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    return g_wzF && g_wzFB && g_wzFS && g_wzFT && g_wzFC;
}
static void WzTarget(ID2D1RenderTarget* rt) {  // the brush and the banner belong to one target
    g_wzRt = rt;
    rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0), &g_wzBr);
    if (!g_wzBanner) return;
    Gdiplus::BitmapData d;
    Gdiplus::Rect all(0, 0, g_wzBanner->GetWidth(), g_wzBanner->GetHeight());
    if (g_wzBanner->LockBits(&all, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &d) != Gdiplus::Ok) return;
    rt->CreateBitmap(D2D1::SizeU(d.Width, d.Height), d.Scan0, d.Stride, D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)), &g_wzBmp);
    g_wzBanner->UnlockBits(&d);
}
static void WzDrop() {
    if (g_wzBr) g_wzBr->Release();
    if (g_wzBmp) g_wzBmp->Release();
    if (g_wzHrt) g_wzHrt->Release();
    g_wzBr = nullptr; g_wzBmp = nullptr; g_wzHrt = nullptr; g_wzRt = nullptr;
}
static void WzPaint(HWND h) {
    if (!g_wzHrt) {
        RECT rc;
        GetClientRect(h, &rc);
        if (FAILED(g_wzD2d->CreateHwndRenderTarget(D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(), 96, 96),
                                                   D2D1::HwndRenderTargetProperties(h, D2D1::SizeU(rc.right, rc.bottom)), &g_wzHrt))) return;
        WzTarget(g_wzHrt);
        if (!g_wzBr) { WzDrop(); return; }
    }
    static LARGE_INTEGER f, last;
    static bool moving;
    LARGE_INTEGER now;
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&now);
    const float dt = moving ? std::min((float)(now.QuadPart - last.QuadPart) / f.QuadPart, .05f) : 1 / 60.f;  // the first frame after a rest is a normal step
    last = now;
    g_wzRt->BeginDraw();  // EndDraw waits for the screen, which paces the motion
    g_wzRt->SetTransform(D2D1::Matrix3x2F::Scale(g_wzZ, g_wzZ));
    WzScene(dt);
    if (g_wzRt->EndDraw() == D2DERR_RECREATE_TARGET) { WzDrop(); g_wzBusy = true; }
    moving = g_wzBusy;
}

static LRESULT CALLBACK WzProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    auto at = [&](LPARAM q) { const float x = (short)LOWORD(q) / g_wzZ, y = (short)HIWORD(q) / g_wzZ; for (int i = 0; i < (int)g_wzHits.size(); i++) { const D2D1_RECT_F& r = g_wzHits[i].r; if (x >= r.left && x < r.right && y >= r.top && y < r.bottom) return i; } return -1; };
    switch (m) {
        case WM_PAINT:
            ValidateRect(h, nullptr);
            WzPaint(h);
            if (g_wzBusy) InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_SIZE:
            if (g_wzHrt && LOWORD(l) && HIWORD(l)) g_wzHrt->Resize(D2D1::SizeU(LOWORD(l), HIWORD(l)));
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_ERASEBKGND: return 1;
        case WM_DISPLAYCHANGE: InvalidateRect(h, nullptr, FALSE); return 0;
        case WM_MOUSEMOVE: {
            const int hv = at(l);
            if (hv != g_wzHover) { g_wzHover = hv; InvalidateRect(h, nullptr, FALSE); }
            TRACKMOUSEEVENT te{sizeof(te), TME_LEAVE, h, 0};
            TrackMouseEvent(&te);
            return 0;
        }
        case WM_MOUSELEAVE: g_wzHover = -1; InvalidateRect(h, nullptr, FALSE); return 0;
        case WM_SETCURSOR:
            if (LOWORD(l) == HTCLIENT && g_wzHover >= 0) { SetCursor(LoadCursor(nullptr, IDC_HAND)); return TRUE; }
            break;
        case WM_LBUTTONUP:
            g_wzFocus = -1;
            if (const int i = at(l); i >= 0) WzDo(g_wzHits[i]);
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_KEYDOWN: {
            const int n = (int)g_wzHits.size();
            if (w == VK_ESCAPE) { SendMessageW(h, WM_CLOSE, 0, 0); return 0; }
            if (w == VK_TAB) g_wzFocus = g_wzFocus < 0 ? (GetKeyState(VK_SHIFT) < 0 ? n - 1 : 0) : (g_wzFocus + (GetKeyState(VK_SHIFT) < 0 ? n - 1 : 1)) % n;
            else if ((w == VK_SPACE || w == VK_RETURN) && g_wzFocus >= 0) { const int keep = g_wzFocus, s = g_wzStep; WzDo(g_wzHits[keep]); if (g_wz && s == g_wzStep) g_wzFocus = keep; }
            else if (w == VK_RETURN || w == VK_RIGHT) WzNext();
            else if (w == VK_LEFT && g_wzStep > 0) WzGo(g_wzStep - 1);
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        case WM_CLOSE:
            if (!g_wzDone) WzRevert();  // closed or skipped before the end: back to how it was
            DestroyWindow(h);
            return 0;
        case WM_DESTROY: WzDrop(); g_wz = nullptr; PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void WzStart(HINSTANCE inst) {  // the state before the first page
    std::wstring ini = ShimIni();
    for (int i = 0; i < (int)ARRAYSIZE(kWzKeys); i++) {
        WCHAR b[512];
        DWORD n = GetPrivateProfileStringW(L"settings", kWzKeys[i], L"\x1", b, ARRAYSIZE(b), ini.c_str());
        g_wzHad[i] = !(n == 1 && b[0] == 1);
        g_wzOrig[i] = g_wzHad[i] ? b : L"";
    }
    g_wzAutoOrig = AutostartOn();
    WzRead();
    if (g_wzSt.theme < 0) { g_wzMine = {L"mine", WzOn(SW_COLOURS) ? L"Wallpaper" : L"Yours", g_wzSt.col[0], g_wzSt.col[1], g_wzSt.col[2]}; g_wzSt.theme = 7; }
    BOOL anim = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &anim, 0);
    g_wzStill = !anim;
    Gdiplus::GdiplusStartupInput gsi;
    Gdiplus::GdiplusStartup(&g_gdipTok, &gsi, nullptr);
    if (HRSRC r = FindResourceW(inst, MAKEINTRESOURCEW(2), RT_RCDATA))
        if (IStream* st = SHCreateMemStream((const BYTE*)LockResource(LoadResource(inst, r)), SizeofResource(inst, r))) {
            g_wzBanner = Gdiplus::Bitmap::FromStream(st);
            if (g_wzBanner && g_wzBanner->GetLastStatus() != Gdiplus::Ok) g_wzBanner = nullptr;
            st->Release();
        }
    SetLook(ShimGet(L"settingsDark") == L"true");  // the same look as the Settings window
    WzGo(0);
}

static int RunWizard(HINSTANCE inst) {
    HANDLE mutex = CreateMutexW(nullptr, TRUE, L"FrameShellWizard");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (HWND w = FindWindowW(L"FrameShellWizard", nullptr)) SetForegroundWindow(w);
        return 0;
    }
    WritePrivateProfileStringW(L"state", L"welcomeDone", L"1", ShimState().c_str());  // asked once, whatever happens next
    if (!WzFormats()) return 1;
    WzStart(inst);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WzProc;
    wc.hInstance = inst;
    wc.lpszClassName = L"FrameShellWizard";
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    RECT wa{}, wr{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    g_wzZ = std::min({Sc(1000) / 1000.f, (wa.bottom - wa.top - 60) / kWzH, (wa.right - wa.left - 40) / kWzW});  // smaller on a small screen, so the buttons are never cut off
    RECT rc{0, 0, (LONG)(kWzW * g_wzZ), (LONG)(kWzH * g_wzZ)};
    AdjustWindowRect(&rc, WS_CAPTION | WS_SYSMENU, FALSE);
    g_wz = CreateWindowExW(0, wc.lpszClassName, L"Set up FrameShell", WS_CAPTION | WS_SYSMENU, 0, 0, rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, inst, nullptr);
    GetWindowRect(g_wz, &wr);
    SetWindowPos(g_wz, HWND_TOP, wa.left + (wa.right - wa.left - (wr.right - wr.left)) / 2, wa.top + (wa.bottom - wa.top - (wr.bottom - wr.top)) / 2, 0, 0, SWP_NOSIZE);
    DarkFrame(g_wz);
    COLORREF cap = kBg;
    DwmSetWindowAttribute(g_wz, 35, &cap, sizeof(cap));
    ShowWindow(g_wz, SW_SHOW);
    SetForegroundWindow(g_wz);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    CloseHandle(mutex);
    return 0;
}
