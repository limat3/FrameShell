// The first-run setup wizard (settings.exe --welcome): five short pages that set the few things most people change first.
// Every choice is written to sidebar.ini at once and the running bar reloads, so the bar changes behind the window as you pick.
// Skipping (or closing the window) puts back what was there before. It reuses the look and helpers of settings.cpp.

struct WzOpt { PCWSTR key, val, label, sub; };
static const WzOpt kWzSide[] = {{L"barSide", L"left", L"Left", nullptr}, {L"barSide", L"right", L"Right", nullptr},
                                {L"barSide", L"top", L"Top", nullptr}, {L"barSide", L"bottom", L"Bottom", nullptr}};
static const WzOpt kWzStyle[] = {{L"barStyle", L"solid", L"One solid bar", nullptr}, {L"barStyle", L"islands", L"Floating islands", nullptr}};
struct WzTheme { PCWSTR id, name; UINT bg, accent, text; };
static const WzTheme kWzThemes[] = {
    {L"catppuccin", L"Catppuccin", 0x11111b, 0x89b4fa, 0xcdd6f4}, {L"nord", L"Nord", 0x2e3440, 0x88c0d0, 0xeceff4},
    {L"gruvbox", L"Gruvbox", 0x282828, 0xfabd2f, 0xebdbb2},       {L"dracula", L"Dracula", 0x282a36, 0xbd93f9, 0xf8f8f2},
    {L"tokyonight", L"Tokyo Night", 0x1a1b26, 0x7aa2f7, 0xc0caf5}, {L"rosepine", L"Rose Pine", 0x191724, 0xc4a7e7, 0xe0def4},
    {L"light", L"Light", 0xeff1f5, 0x1e66f5, 0x4c4f69}};
static const WzOpt kWzGlass[] = {{L"glassEffect", L"off", L"Off", nullptr}, {L"glassEffect", L"frosted", L"Frosted", nullptr},
                                 {L"glassEffect", L"clear", L"Clear", nullptr}, {L"glassEffect", L"liquid", L"Liquid", nullptr},
                                 {L"glassEffect", L"mica", L"Mica", nullptr}};
// "val" is null for a switch: on or off
static const WzOpt kWzDropPos[] = {{L"dropPos", L"stack", L"Beside the clock", nullptr}, {L"dropPos", L"start", L"Start", nullptr},
                                  {L"dropPos", L"center", L"Centre", nullptr}, {L"dropPos", L"end", L"End", nullptr}};
static const WzOpt kWzDrop[] = {
    {L"showDrop", nullptr, L"Show the FrameShell Drop button", L"Receive files and text from an Android phone with Quick Share. No app needed."},
    {L"dropAuto", nullptr, L"Accept without asking", L"Otherwise the bar asks Accept or Decline for each transfer."},
    {L"dropNotify", nullptr, L"Pop up when something arrives", L"A short message when a file is saved or text is copied."}};
static const WzOpt kWzSwitch[] = {
    {L"autostart", nullptr, L"Start FrameShell with Windows", L"So the bar is there every time you sign in."},
    {L"hideTaskbar", nullptr, L"Hide the Windows taskbar", L"FrameShell's bar takes its place. Turn off to keep both."},
    {L"widgetOn", nullptr, L"Show the desktop clock widget", L"A clock, a music disc or a glass card that follows your wallpaper."},
    {L"spotlightHotkey", nullptr, L"Alt+Space opens Spotlight search", L"Apps, files and quick answers from one box."},
    {L"gestOn", nullptr, L"Use touchpad gestures", L"Three and four finger swipes. Needs a Precision Touchpad."},
    {L"checkUpdates", nullptr, L"Check GitHub for updates", L"One quiet check at start. Nothing is installed without asking."}};

static const PCWSTR kWzKeys[] = {L"barSide", L"barStyle", L"theme", L"glassEffect", L"hideTaskbar", L"widgetOn", L"spotlightHotkey", L"gestOn", L"checkUpdates", L"showDrop", L"dropAuto", L"dropNotify", L"dropPos", L"dropName"};
struct WzHit { RECT r; int id; const WzOpt* o; };
enum { WZ_BACK = 1, WZ_NEXT, WZ_SKIP, WZ_OPT, WZ_THEME };
static HWND g_wz, g_wzEdit;
static int g_wzStep, g_wzHover = -1;
static const int kWzSteps = 6;
static bool g_wzDone;
static std::vector<WzHit> g_wzHits;
static std::wstring g_wzOrig[ARRAYSIZE(kWzKeys)];
static bool g_wzHad[ARRAYSIZE(kWzKeys)], g_wzAutoOrig;

static COLORREF Hx(UINT c) { return RGB((c >> 16) & 255, (c >> 8) & 255, c & 255); }
static void WzNotify() {
    if (HWND t = FindWindowExW(HWND_MESSAGE, nullptr, L"YasbSidebarTray", nullptr)) PostMessageW(t, WM_APP + 21, 0, 0);
}
static void WzSet(PCWSTR key, PCWSTR val) {
    std::wstring ini = ShimIni();
    WritePrivateProfileStringW(L"settings", key, val, ini.c_str());
    WritePrivateProfileStringW(L"state", (std::wstring(L"ovr_") + key).c_str(), nullptr, ShimState().c_str());  // as the settings window does
    WzNotify();
}
static bool WzOn(PCWSTR key) {
    if (!wcscmp(key, L"autostart")) return AutostartOn();
    std::wstring v = ShimGet(key);
    if (v.empty() && (!wcscmp(key, L"checkUpdates") || !wcscmp(key, L"dropNotify"))) return true;  // on unless set to false, as the bar and the settings window read it
    return v == L"true" || v == L"1";
}
static bool WzIs(const WzOpt& o) {
    std::wstring v = Unquote(ShimGet(o.key));
    if (v.empty() && !wcscmp(o.key, L"dropPos")) v = L"stack";
    return v == o.val;
}

static void WzRevert() {
    std::wstring ini = ShimIni();
    for (int i = 0; i < (int)ARRAYSIZE(kWzKeys); i++)
        WritePrivateProfileStringW(L"settings", kWzKeys[i], g_wzHad[i] ? g_wzOrig[i].c_str() : nullptr, ini.c_str());
    SetAutostart(g_wzAutoOrig);
    WzNotify();
}

static void WzPick(const WzOpt* o, int id) {
    if (id == WZ_THEME) { WzSet(L"theme", o->key); WzSet(L"autoColors", L"false"); return; }  // o is really a WzTheme, whose first field is the id
    if (o->val) { WzSet(o->key, o->val); return; }
    bool on = !WzOn(o->key);
    if (!wcscmp(o->key, L"autostart")) SetAutostart(on);
    else WzSet(o->key, on ? L"true" : L"false");
}

static void WzCard(HDC dc, RECT r, bool sel, bool hov) {
    if (sel) { RRX(dc, r, 10, kAccent); RECT i = r; InflateRect(&i, -Sc(2), -Sc(2)); RRX(dc, i, 8, kPanel); }
    else RRX(dc, r, 10, hov ? kCardHi : kPanel, 255, kLine);
}
static void WzPara(HDC dc, PCWSTR t, RECT r, COLORREF c, HFONT f) {
    SelectObject(dc, f);
    SetTextColor(dc, c);
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, t, -1, &r, DT_LEFT | DT_TOP | DT_WORDBREAK);
}

static void WzPaint(HDC dc, RECT rc) {
    HBRUSH bg = CreateSolidBrush(kBg);
    FillRect(dc, &rc, bg);
    DeleteObject(bg);
    g_wzHits.clear();
    auto hit = [&](RECT r, int id, const WzOpt* o = nullptr) { g_wzHits.push_back({r, id, o}); };
    auto hov = [&](RECT r) { POINT p; GetCursorPos(&p); ScreenToClient(g_wz, &p); return In(r, p.x, p.y); };
    static const PCWSTR kTitle[] = {L"Welcome to FrameShell", L"Where should the bar sit?", L"Pick a look", L"Switch on what you want", L"FrameShell Drop", L"You are all set"};
    static const PCWSTR kSub[] = {L"A bar and a thin frame for your screen, in a minute.", L"Choose an edge and a style. The real bar moves as you click.",
                                  L"A colour theme and an optional glass effect. Everything can be changed later.",
                                  L"These are the choices people usually look at first.", L"Send files and text from your Android phone to this PC. No app on either side.", L"Here is where things live."};
    RECT t = Dr(40, 32, 600, 66), s = Dr(40, 68, 600, 92);
    if (g_wzStep == 0) { t.top += Sc(76); t.bottom += Sc(76); s.top += Sc(76); s.bottom += Sc(76); }
    Txt(dc, kTitle[g_wzStep], t, kText, g_fontT);
    Txt(dc, kSub[g_wzStep], s, kDim, g_font);

    switch (g_wzStep) {
        case 0: {
            if (g_logo) DrawIconEx(dc, Sc(40), Sc(30), g_logo, Sc(64), Sc(64), 0, nullptr, DI_NORMAL);
            WzPara(dc, L"This takes about a minute. We will choose:", Dr(40, 190, 600, 214), kText, g_font);
            static const PCWSTR b[] = {L"Which edge of the screen the bar sits on", L"A colour theme and glass effect", L"A few features to switch on or off", L"FrameShell Drop: receive files from your phone"};
            for (int i = 0; i < 4; i++) {
                RECT d = Dr(44, 228 + i * 32, 52, 236 + i * 32);
                RRX(dc, d, 4, kAccent);
                RECT l = Dr(64, 220 + i * 32, 600, 244 + i * 32);
                Txt(dc, b[i], l, kText, g_font);
            }
            WzPara(dc, L"Nothing is final. You can open the settings window any time from the bar or the tray icon, or run this wizard again from the tray menu.", Dr(40, 360, 600, 420), kDim, g_fontS);
            break;
        }
        case 1: {
            for (int i = 0; i < 4; i++) {
                RECT c = Dr(40 + i * 142, 116, 40 + i * 142 + 130, 116 + 128);
                bool sel = WzIs(kWzSide[i]), h = hov(c);
                WzCard(dc, c, sel, h);
                hit(c, WZ_OPT, &kWzSide[i]);
                RECT scr = Dr(40 + i * 142 + 20, 132, 40 + i * 142 + 110, 132 + 56);  // a small screen with the bar on its edge
                RRX(dc, scr, 4, kBg, 255, kBorder);
                int w = scr.right - scr.left, ht = scr.bottom - scr.top, th = Sc(8);
                RECT bar = i == 0 ? RECT{scr.left, scr.top, scr.left + th, scr.bottom} : i == 1 ? RECT{scr.right - th, scr.top, scr.right, scr.bottom}
                         : i == 2 ? RECT{scr.left, scr.top, scr.right, scr.top + th} : RECT{scr.left, scr.bottom - th, scr.right, scr.bottom};
                (void)w; (void)ht;
                RRX(dc, bar, 2, sel ? kAccent : kBorder);
                RECT lb = Dr(40 + i * 142, 204, 40 + i * 142 + 130, 232);
                Txt(dc, kWzSide[i].label, lb, sel ? kAccentHi : kText, g_fontB, DT_CENTER);
            }
            RECT hd = Dr(40, 276, 600, 296);
            Txt(dc, L"STYLE", hd, kDim, g_fontH);
            for (int i = 0; i < 2; i++) {
                RECT c = Dr(40 + i * 290, 300, 40 + i * 290 + 280, 300 + 56);
                bool sel = WzIs(kWzStyle[i]);
                WzCard(dc, c, sel, hov(c));
                hit(c, WZ_OPT, &kWzStyle[i]);
                RECT l = c;
                l.left += Sc(16);
                Txt(dc, kWzStyle[i].label, l, sel ? kAccentHi : kText, g_fontB);
            }
            break;
        }
        case 2: {
            std::wstring cur = Unquote(ShimGet(L"theme"));
            for (int i = 0; i < 7; i++) {
                int col = i % 4, row = i / 4;
                RECT c = Dr(40 + col * 142, 112 + row * 108, 40 + col * 142 + 130, 112 + row * 108 + 96);
                bool sel = cur == kWzThemes[i].id;
                WzCard(dc, c, sel, hov(c));
                hit(c, WZ_THEME, (const WzOpt*)&kWzThemes[i]);
                RECT sw = c;
                InflateRect(&sw, -Sc(8), -Sc(8));
                sw.bottom -= Sc(28);
                RRX(dc, sw, 6, Hx(kWzThemes[i].bg), 255, kBorder);
                RECT dot{sw.left + Sc(10), sw.top + Sc(10), sw.left + Sc(26), sw.top + Sc(26)};
                RRX(dc, dot, 8, Hx(kWzThemes[i].accent));
                RECT ln{sw.left + Sc(10), sw.bottom - Sc(18), sw.right - Sc(30), sw.bottom - Sc(12)};
                RRX(dc, ln, 3, Hx(kWzThemes[i].text));
                RECT lb = c;
                lb.top = c.bottom - Sc(28);
                Txt(dc, kWzThemes[i].name, lb, sel ? kAccentHi : kText, g_font, DT_CENTER);
            }
            RECT hd = Dr(40 + 3 * 142 + 4, 232, 600, 300);  // the empty slot after the seventh theme
            WzPara(dc, L"Your own colours are in the settings window.", hd, kDim, g_fontS);
            RECT gh = Dr(40, 338, 600, 358);
            Txt(dc, L"GLASS EFFECT", gh, kDim, g_fontH);
            for (int i = 0; i < 5; i++) {
                RECT c = Dr(40 + i * 112, 362, 40 + i * 112 + 104, 362 + 44);
                bool sel = WzIs(kWzGlass[i]);
                WzCard(dc, c, sel, hov(c));
                hit(c, WZ_OPT, &kWzGlass[i]);
                Txt(dc, kWzGlass[i].label, c, sel ? kAccentHi : kText, g_fontB, DT_CENTER);
            }
            break;
        }
        case 3: {
            for (int i = 0; i < (int)ARRAYSIZE(kWzSwitch); i++) {
                RECT c = Dr(40, 108 + i * 52, 600, 108 + i * 52 + 46);
                bool on = WzOn(kWzSwitch[i].key);
                WzCard(dc, c, false, hov(c));
                hit(c, WZ_OPT, &kWzSwitch[i]);
                RECT a = c, b = c;
                a.left += Sc(16); a.right -= Sc(70); a.bottom = a.top + Sc(26); a.top += Sc(4);
                b.left += Sc(16); b.right -= Sc(70); b.top = b.top + Sc(24); b.bottom -= Sc(2);
                Txt(dc, kWzSwitch[i].label, a, kText, g_fontB);
                Txt(dc, kWzSwitch[i].sub, b, kDim, g_fontS);
                RECT tr{c.right - Sc(60), c.top + Sc(13), c.right - Sc(20), c.top + Sc(33)};
                RRX(dc, tr, 10, on ? kGreen : kBorder);
                int kx = on ? tr.right - Sc(18) : tr.left + Sc(2);
                RECT kn{kx, tr.top + Sc(2), kx + Sc(16), tr.top + Sc(18)};
                RRX(dc, kn, 8, on ? RGB(255, 255, 255) : kPanel);
            }
            break;
        }
        case 4: {
            for (int i = 0; i < 3; i++) {
                RECT c = Dr(40, 108 + i * 52, 600, 108 + i * 52 + 46);
                bool on = WzOn(kWzDrop[i].key);
                WzCard(dc, c, false, hov(c));
                hit(c, WZ_OPT, &kWzDrop[i]);
                RECT a = c, b = c;
                a.left += Sc(16); a.right -= Sc(70); a.bottom = a.top + Sc(26); a.top += Sc(4);
                b.left += Sc(16); b.right -= Sc(70); b.top = b.top + Sc(24); b.bottom -= Sc(2);
                Txt(dc, kWzDrop[i].label, a, kText, g_fontB);
                Txt(dc, kWzDrop[i].sub, b, kDim, g_fontS);
                RECT tr{c.right - Sc(60), c.top + Sc(13), c.right - Sc(20), c.top + Sc(33)};
                RRX(dc, tr, 10, on ? kGreen : kBorder);
                int kx = on ? tr.right - Sc(18) : tr.left + Sc(2);
                RECT kn{kx, tr.top + Sc(2), kx + Sc(16), tr.top + Sc(18)};
                RRX(dc, kn, 8, on ? RGB(255, 255, 255) : kPanel);
            }
            Txt(dc, L"WHERE THE BUTTON SITS", Dr(40, 268, 600, 288), kDim, g_fontH);
            for (int i = 0; i < 4; i++) {
                RECT c = Dr(40 + i * 142, 292, 40 + i * 142 + 130, 292 + 40);
                bool sel = WzIs(kWzDropPos[i]);
                WzCard(dc, c, sel, hov(c));
                hit(c, WZ_OPT, &kWzDropPos[i]);
                Txt(dc, kWzDropPos[i].label, c, sel ? kAccentHi : kText, g_fontB, DT_CENTER);
            }
            Txt(dc, L"YOUR NAME ON THE PHONE", Dr(40, 342, 600, 362), kDim, g_fontH);
            WzPara(dc, L"Phones list this PC under that name in Quick Share. To send to the PC, tap Share in an app, then Quick Share. Files land in Downloads, FrameShell Drop; text goes to the clipboard.", Dr(40, 400, 600, 440), kDim, g_fontS);
            break;
        }
        case 5: {
            static const PCWSTR h[] = {L"Right-click the bar", L"Alt+Space", L"The tray icon", L"Settings"};
            static const PCWSTR d[] = {L"Opens every setting, with a search box. Changes show as soon as you save.", L"Spotlight: apps, files, maths and the web in one box.",
                                       L"Left-click opens settings. Right-click for reload, next wallpaper, updates and this wizard.", L"There are 17 pages: widget, glow, wallpaper engine, hot corners, switcher and more."};
            for (int i = 0; i < 4; i++) {
                RECT c = Dr(40, 112 + i * 70, 600, 112 + i * 70 + 62);
                WzCard(dc, c, false, false);
                RECT a = c, b = c;
                a.left += Sc(16); a.bottom = a.top + Sc(26); a.top += Sc(6);
                b.left += Sc(16); b.right -= Sc(16); b.top += Sc(28);
                Txt(dc, h[i], a, kText, g_fontB);
                WzPara(dc, d[i], b, kDim, g_fontS);
            }
            break;
        }
    }

    // footer: step dots, Skip, Back and Next
    for (int i = 0; i < kWzSteps; i++) {
        int cx = 320 - (kWzSteps - 1) * 8 + i * 16;
        RECT d = Dr(cx - 4, 456, cx + 4, 464);
        RRX(dc, d, 4, i == g_wzStep ? kAccent : kBorder);
    }
    if (g_wzStep < kWzSteps - 1) {
        RECT sk = Dr(40, 444, 160, 476);
        Txt(dc, g_wzStep == 0 ? L"Skip setup" : L"Skip the rest", sk, hov(sk) ? kText : kDim, g_font);
        hit(sk, WZ_SKIP);
    }
    if (g_wzStep > 0) {
        RECT b = Dr(396, 444, 496, 480);
        RRX(dc, b, 8, hov(b) ? kCardHi : kPanel, 255, kBorder);
        Txt(dc, L"Back", b, kText, g_fontB, DT_CENTER);
        hit(b, WZ_BACK);
    }
    RECT n = Dr(504, 444, 600, 480);
    RRX(dc, n, 8, hov(n) ? kAccentHi : kAccent);
    Txt(dc, g_wzStep == 0 ? L"Start" : g_wzStep == kWzSteps - 1 ? L"Finish" : L"Next", n, RGB(255, 255, 255), g_fontB, DT_CENTER);
    hit(n, WZ_NEXT);
}

static void WzSyncEdit() {
    if (!g_wzEdit) return;
    bool show = g_wzStep == 4;
    if (show && IsWindowVisible(g_wzEdit) == FALSE && GetWindowTextLengthW(g_wzEdit) == 0) {  // first visit: the Windows account name, unless one is already saved
        std::wstring v = Unquote(ShimGet(L"dropName"));
        if (v.empty()) { WCHAR u[64]; DWORD n = ARRAYSIZE(u); if (GetUserNameW(u, &n)) v = u; }
        SetWindowTextW(g_wzEdit, v.c_str());
    }
    ShowWindow(g_wzEdit, show ? SW_SHOW : SW_HIDE);
}

static void WzFinishOrNext() {
    if (g_wzStep < kWzSteps - 1) { g_wzStep++; InvalidateRect(g_wz, nullptr, FALSE); return; }
    g_wzDone = true;
    DestroyWindow(g_wz);
}

static LRESULT CALLBACK WzProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            WzSyncEdit();
            RECT rc;
            GetClientRect(h, &rc);
            HDC mem = CreateCompatibleDC(dc);
            HBITMAP bm = CreateCompatibleBitmap(dc, rc.right, rc.bottom), old = (HBITMAP)SelectObject(mem, bm);
            WzPaint(mem, rc);
            BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
            SelectObject(mem, old);
            DeleteObject(bm);
            DeleteDC(mem);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_COMMAND:
            if (HIWORD(w) == EN_CHANGE && (HWND)l == g_wzEdit) { WCHAR b[64]; GetWindowTextW(g_wzEdit, b, ARRAYSIZE(b)); WzSet(L"dropName", b); }
            return 0;
        case WM_ERASEBKGND: return 1;
        case WM_MOUSEMOVE: {
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            int hv = -1;
            for (int i = 0; i < (int)g_wzHits.size(); i++) if (In(g_wzHits[i].r, p.x, p.y)) hv = i;
            if (hv != g_wzHover) { g_wzHover = hv; InvalidateRect(h, nullptr, FALSE); }
            TRACKMOUSEEVENT te{sizeof(te), TME_LEAVE, h, 0};
            TrackMouseEvent(&te);
            return 0;
        }
        case WM_MOUSELEAVE: g_wzHover = -1; InvalidateRect(h, nullptr, FALSE); return 0;
        case WM_SETCURSOR:
            if (LOWORD(l) == HTCLIENT && g_wzHover >= 0) { SetCursor(LoadCursor(nullptr, IDC_HAND)); return TRUE; }
            break;
        case WM_LBUTTONUP: {
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            for (auto& hi : g_wzHits) {
                if (!In(hi.r, p.x, p.y)) continue;
                if (hi.id == WZ_NEXT) WzFinishOrNext();
                else if (hi.id == WZ_BACK) { g_wzStep--; InvalidateRect(h, nullptr, FALSE); }
                else if (hi.id == WZ_SKIP) SendMessageW(h, WM_CLOSE, 0, 0);
                else { WzPick(hi.o, hi.id); InvalidateRect(h, nullptr, FALSE); }
                break;
            }
            return 0;
        }
        case WM_KEYDOWN:
            if (w == VK_ESCAPE) SendMessageW(h, WM_CLOSE, 0, 0);
            else if (w == VK_RETURN) WzFinishOrNext();
            else if (w == VK_LEFT && g_wzStep > 0) { g_wzStep--; InvalidateRect(h, nullptr, FALSE); }
            else if (w == VK_RIGHT) WzFinishOrNext();
            return 0;
        case WM_CLOSE:
            if (!g_wzDone) WzRevert();  // closed or skipped before the end: back to how it was
            DestroyWindow(h);
            return 0;
        case WM_DESTROY: g_wz = nullptr; PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static int RunWizard(HINSTANCE inst) {
    HANDLE mutex = CreateMutexW(nullptr, TRUE, L"FrameShellWizard");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (HWND w = FindWindowW(L"FrameShellWizard", nullptr)) SetForegroundWindow(w);
        return 0;
    }
    WritePrivateProfileStringW(L"state", L"welcomeDone", L"1", ShimState().c_str());  // asked once, whatever happens next
    std::wstring ini = ShimIni();
    for (int i = 0; i < (int)ARRAYSIZE(kWzKeys); i++) {
        WCHAR b[512];
        DWORD n = GetPrivateProfileStringW(L"settings", kWzKeys[i], L"\x1", b, ARRAYSIZE(b), ini.c_str());
        g_wzHad[i] = !(n == 1 && b[0] == 1);
        g_wzOrig[i] = g_wzHad[i] ? b : L"";
    }
    g_wzAutoOrig = AutostartOn();
    WNDCLASSW wc{};
    wc.lpfnWndProc = WzProc;
    wc.hInstance = inst;
    wc.lpszClassName = L"FrameShellWizard";
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    auto mk = [&](int px, int wt) { return CreateFontW(-Sc(px), 0, 0, 0, wt, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI"); };
    g_font = mk(14, FW_NORMAL); g_fontB = mk(14, FW_SEMIBOLD); g_fontT = mk(22, FW_SEMIBOLD); g_fontS = mk(13, FW_NORMAL); g_fontH = mk(12, FW_SEMIBOLD);
    g_logo = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(1), IMAGE_ICON, Sc(64), Sc(64), 0);
    Gdiplus::GdiplusStartupInput gsi;
    Gdiplus::GdiplusStartup(&g_gdipTok, &gsi, nullptr);
    RECT rc{0, 0, Sc(640), Sc(500)};
    AdjustWindowRect(&rc, WS_CAPTION | WS_SYSMENU, FALSE);
    g_wz = CreateWindowExW(0, wc.lpszClassName, L"Set up FrameShell", WS_CAPTION | WS_SYSMENU, 0, 0, rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, inst, nullptr);
    RECT wa{}, wr{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    GetWindowRect(g_wz, &wr);
    SetWindowPos(g_wz, HWND_TOP, wa.left + (wa.right - wa.left - (wr.right - wr.left)) / 2, wa.top + (wa.bottom - wa.top - (wr.bottom - wr.top)) / 2, 0, 0, SWP_NOSIZE);
    BOOL dark = FALSE;
    DwmSetWindowAttribute(g_wz, 20, &dark, sizeof(dark));
    COLORREF cap = kBg;
    DwmSetWindowAttribute(g_wz, 35, &cap, sizeof(cap));
    g_wzEdit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, Sc(40), Sc(364), Sc(560), Sc(30), g_wz, nullptr, inst, nullptr);
    SendMessageW(g_wzEdit, WM_SETFONT, (WPARAM)g_fontB, TRUE);
    SendMessageW(g_wzEdit, EM_LIMITTEXT, 30, 0);
    ShowWindow(g_wz, SW_SHOW);
    SetForegroundWindow(g_wz);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    CloseHandle(mutex);
    return 0;
}
