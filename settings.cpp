// The settings window of settings.exe: dark, custom-drawn (GDI, double-buffered) with a page list on the left.
// Native EDIT controls are used only where text is typed; everything else is painted here.
// Values live in g_fields while the window is open and are written to sidebar.ini by Save.
#include <dwmapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <commdlg.h>
#include <uxtheme.h>
#include <gdiplus.h>
#include <memory>
#include <map>
#include <memory>
#include <functional>
#include "version.h"

static const WCHAR kVerW[] = L"v" FS_VERSION;
static const WCHAR kSiteUrl[] = L"https://limat3.github.io/aurelia-business-systems/";

struct Opt { PCWSTR val, label; };
static const Opt kCorner[] = {
    {L"none", L"Nothing"}, {L"activities", L"Activities overview"}, {L"spotlight", L"Spotlight search"},
    {L"taskview", L"Task View"}, {L"desktop", L"Show desktop"}, {L"start", L"Start menu"}, {L"lock", L"Lock the PC"},
    {L"displayoff", L"Turn the display off"}, {L"prevapp", L"Previous app"}, {L"screenshot", L"Screenshot"},
    {L"pinnedapps", L"Pinned apps list"}, {L"pinnedfiles", L"Pinned files list"}, {L"nextwall", L"Next wallpaper"},
    {L"notes", L"Notes window"}, {L"meetings", L"Meetings window"}, {L"rewrite", L"Rewrite (AI writing)"}, {L"gaming", L"Gaming mode"}, {L"workspaces", L"Workspaces"}};
static const Opt kTrans[] = {{L"random", L"Random"}, {L"fade", L"Fade"}, {L"wipe", L"Wipe"}, {L"grow", L"Grow from the pointer"}, {L"slide", L"Slide"}};
static const Opt kOverview[] = {{L"wallpaper", L"Blurred wallpaper"}, {L"solid", L"Flat colour"}};
static const Opt kEngine[] = {{L"builtin", L"Built-in window"}, {L"startmenu", L"Start-menu search mod (Win+S)"}};
static const Opt kDate[] = {{L"d_mmm", L"3 Dec"}, {L"mmm_d", L"Dec 3"}, {L"dd_mm", L"03/12"}, {L"mm_dd", L"12/03"}};
static const Opt kIconStyle[] = {{L"macos", L"macOS"}, {L"hyprland", L"Hyprland"}, {L"arch", L"Arch Linux"}, {L"gnome", L"GNOME"}, {L"phosphor", L"Phosphor (rounded)"},
    {L"lucide", L"Lucide (thin lines)"}, {L"material", L"Material You"}, {L"pixel", L"Pixel art"}, {L"glyph", L"Windows"}};
static const Opt kLiveStyle[] = {{L"number", L"Icon with the live number"}, {L"icon", L"Icon only, tinted by load"}, {L"ring", L"Ring gauge with the number inside"}};
static const Opt kNameSpeed[] = {{L"slow", L"Slow"}, {L"medium", L"Medium"}, {L"fast", L"Fast"}};
static const Opt kLiveRate[] = {{L"1", L"1 second"}, {L"2", L"2 seconds"}, {L"5", L"5 seconds"}};
#define GEST_COMMON \
    {L"none", L"Nothing"}, {L"windows", L"Windows default (app switcher; Windows takes all swipes of these fingers)"}, {L"activities", L"Activities overview"}, {L"spotlight", L"Spotlight search"}, \
    {L"taskview", L"Task View"}, {L"desktop", L"Show desktop"}, {L"start", L"Start menu"}, {L"lock", L"Lock the PC"}, \
    {L"displayoff", L"Turn the display off"}, {L"prevapp", L"Previous app"}, {L"screenshot", L"Screenshot"}, \
    {L"nextwall", L"Next wallpaper"}, \
    {L"switcher", L"Window switcher (follows your fingers)"}, {L"nextwin", L"Next window (switches straight away)"}, {L"prevwin", L"Previous window (switches straight away)"}, \
    {L"volup", L"Volume up (Windows volume)"}, {L"voldown", L"Volume down (Windows volume)"}, {L"mute", L"Mute or unmute"}, \
    {L"desknext", L"Next virtual desktop"}, {L"deskprev", L"Previous virtual desktop"}, \
    {L"middleclick", L"Middle mouse button click"}, {L"playpause", L"Play or pause media"}, \
    {L"focus", L"Focus mode (silence notifications and start the timer)"}, {L"notes", L"Quick notes (the notes tab)"}, {L"meetings", L"Meetings (the meetings tab)"}, {L"clipboard", L"Clipboard history"}, \
    {L"ocr", L"Screenshot and read its text"}, \
    {L"meeting", L"Meeting mode (calendar and notes)"}, {L"research", L"Research mode (browser and notes)"}, {L"workspaces", L"Workspaces (saved sets of windows)"}

static const Opt kGest3[] = {GEST_COMMON, {L"alttab", L"Alt+Tab (the Windhawk Alt+Tab mod)"}, {L"alttabprev", L"Alt+Shift+Tab (the same, backwards)"}};
static const Opt kGest4[] = {GEST_COMMON, {L"briup", L"Brightness up"}, {L"bridown", L"Brightness down"}};
static const Opt kSwStyle[] = {{L"carousel", L"Card carousel"}, {L"coverflow", L"Coverflow"}, {L"strip", L"Icon strip"}, {L"deck", L"Stacked deck"},
    {L"flip3d", L"Flip 3D"}, {L"fan", L"Fan"}, {L"filmstrip", L"Filmstrip"},
    {L"tunnel", L"Time tunnel"}, {L"orbit", L"Orbit"}, {L"wheel", L"Vertical wheel"}, {L"stairs", L"Staircase"}, {L"spotlight", L"Spotlight stage"}, {L"sidestage", L"Side stage"}, {L"cinema", L"Cinema"}, {L"duo", L"Then and now"}, {L"grid", L"Grid"}, {L"mosaic", L"Mosaic"}, {L"list", L"Title list"}, {L"dock", L"Magnifying dock"}};
static const Opt kSwSpeed[] = {{L"slow", L"Slow"}, {L"normal", L"Normal"}, {L"fast", L"Fast"}, {L"instant", L"Instant (hardly any animation)"}};
static const Opt kWgStyle[] = {{L"bigclock", L"Date poster (tall day number, month and day)"}, {L"card", L"Glass card"}, {L"disc", L"Music disc (round, with the song and play, next, previous)"}};
static const Opt kWgColors[] = {{L"wallpaper", L"From the wallpaper (gradient, light or dark to suit it)"}, {L"accent", L"Your accent colour"}, {L"plain", L"Plain light or dark"}};
static const Opt kSoundTheme[] = {{L"off", L"Off"}, {L"soft", L"Soft"}, {L"glass", L"Glass"}, {L"retro", L"Retro"}};
static const Opt kSearchBtn[] = {{L"off", L"Off"}, {L"icon", L"Search icon"}, {L"box", L"Search box (a wide button on a horizontal bar)"}};
static const Opt kBarStyle[] = {{L"solid", L"One solid bar"}, {L"islands", L"Floating islands"}, {L"hyprland", L"Hyprland"}};
static const Opt kOtherStyle[] = {{L"same", L"Same as the main screen"}, {L"solid", L"One solid bar"}, {L"islands", L"Floating islands"}, {L"hyprland", L"Hyprland"}};
static const Opt kPlace[] = {{L"start", L"Start of the bar (left / top)"}, {L"center", L"Centre of the bar"}, {L"end", L"End of the bar (right / bottom)"}};
static const Opt kMeetPos[] = {{L"stack", L"Beside the clock"}, {L"start", L"Start of the bar (left / top)"}, {L"center", L"Centre of the bar"}, {L"end", L"End of the bar (right / bottom)"}};
static const Opt kClockPos[] = {{L"end", L"End of the bar (right / bottom)"}, {L"start", L"Start of the bar (left / top)"}, {L"center", L"Centre of the bar"}};
static const Opt kTrailStyle[] = {{L"neon", L"Neon glow"}, {L"rainbow", L"Rainbow ribbon"}, {L"lightning", L"Lightning"}, {L"comet", L"Comet"}};
static const Opt kTrailLen[] = {{L"short", L"Short"}, {L"medium", L"Medium"}, {L"long", L"Long"}};
static const Opt kDlLayout[] = {{L"datesite", L"Date, then website"}, {L"sitedate", L"Website, then date"}};
static const Opt kSwWins[] = {{L"all", L"Every window"}, {L"app", L"One per app"}, {L"desktop", L"This virtual desktop only"}};
static const Opt kGestSens[] = {{L"low", L"Low (long swipe)"}, {L"medium", L"Medium"}, {L"high", L"High (short swipe)"}};
static const Opt kNetUnit[] = {{L"bytes", L"Bytes per second (MB/s)"}, {L"bits", L"Bits per second (Mbps)"}};
static const Opt kWxUnit[] = {{L"c", L"Celsius"}, {L"f", L"Fahrenheit"}};

static const Opt kVisColor[] = {{L"white", L"White"}, {L"rainbow", L"Rainbow"}, {L"wallpaper", L"Wallpaper colour"}};
static const Opt kBuddy[] = {{L"orb", L"Glowing orb"}, {L"cat", L"Little cat"}, {L"robot", L"Tiny robot"}, {L"eyes", L"Just two eyes"}};
static const Opt kDock[] = {{L"off", L"Off (apps stay on the bar)"}, {L"left", L"At the left"}, {L"bottom", L"At the bottom"}};
static const Opt kSpeed3[] = {{L"fast", L"Fast"}, {L"medium", L"Medium"}, {L"slow", L"Slow"}};
static const Opt kBuddyFx[] = {{L"next", L"A different one each click"}, {L"snow", L"Snow"}, {L"rain", L"Rain"}, {L"leaves", L"Autumn leaves"}, {L"petals", L"Spring petals"}, {L"matrix", L"Matrix"}, {L"comet", L"Comets"}, {L"lightning", L"Lightning"}, {L"bubbles", L"Soap bubbles"}, {L"fireflies", L"Fireflies"}, {L"off", L"None"}};
static const Opt kDockShape[] = {{L"full", L"Full length"}, {L"plank", L"Floating plank (hides until you touch the edge)"}};
static const Opt kSide[] = {{L"left", L"Left"}, {L"right", L"Right"}, {L"top", L"Top"}, {L"bottom", L"Bottom"}};
static const Opt kTheme[] = {{L"custom", L"Custom (use the colours)"}, {L"catppuccin", L"Catppuccin Mocha"}, {L"nord", L"Nord"},
    {L"gruvbox", L"Gruvbox"}, {L"dracula", L"Dracula"}, {L"tokyonight", L"Tokyo Night"}, {L"rosepine", L"Rose Pine"},
    {L"light", L"Light"}};

static const Opt kGlass[] = {{L"off", L"Off"}, {L"frosted", L"Frosted glass (acrylic)"}, {L"clear", L"Clear glass"},
    {L"liquid", L"Liquid glass (Apple style)"}, {L"mica", L"Mica / tinted glass"}};

enum { T_NUM, T_TXT, T_CHK, T_CMB, T_CLR, T_BTN, T_LAY };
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
    {L"otherScreens", L"Bar and frame on your other screens (new)", T_CHK, nullptr, 0, 0},
    {L"otherStyle", L"Look of the bar there", T_CMB, OPTS(kOtherStyle), 0},
    {L"otherDots", L"Workspace dots there", T_CHK, nullptr, 0, 0},
    {L"otherApps", L"The apps open on that screen", T_CHK, nullptr, 0, 0},
    {L"otherClock", L"Clock there", T_CHK, nullptr, 0, 0},
    {L"frameWidth", L"Frame thickness", T_NUM, nullptr, 0, 0, 0, 100},
    {L"cornerRadius", L"Inner corner radius", T_NUM, nullptr, 0, 0, 0, 80},
    {L"iconSize", L"Icon size", T_NUM, nullptr, 0, 0, 12, 100},
    {L"iconStyle", L"Icon style", T_CMB, OPTS(kIconStyle), 2},
    {L"showCpu", L"CPU button (solid bar and islands)", T_CHK, nullptr, 0, 14},
    {L"showRam", L"Memory button (solid bar and islands)", T_CHK, nullptr, 0, 14},
    {L"showDisk", L"Disk button (solid bar and islands)", T_CHK, nullptr, 0, 14},
    {L"showTemp", L"Temperature button", T_CHK, nullptr, 0, 14},
    {L"showWatt", L"Power button (watts used now)", T_CHK, nullptr, 0, 14},
    {L"hyprCpu", L"CPU gauge", T_CHK, nullptr, 0, 11},
    {L"hyprRam", L"Memory (RAM) gauge", T_CHK, nullptr, 0, 11},
    {L"hyprBattery", L"Battery gauge", T_CHK, nullptr, 0, 11},
    {L"hyprDisk", L"Disk gauge", T_CHK, nullptr, 0, 11},
    {L"showNet", L"Network speed button", T_CHK, nullptr, 0, 14},
    {L"showWeather", L"Weather button", T_CHK, nullptr, 0, 14},
    {L"dock", L"Dock for your apps (the bar moves to the top)", T_CMB, OPTS(kDock), 0},
    {L"dockStyle", L"Dock shape", T_CMB, OPTS(kDockShape), 0},
    {L"dockSize", L"Icon size", T_NUM, nullptr, 0, 0, 24, 64},
    {L"dockSpacing", L"Space between icons", T_NUM, nullptr, 0, 0, 0, 32},
    {L"dockZoom", L"Magnification % (0 = off)", T_NUM, nullptr, 0, 0, 0, 100},
    {L"dockBounce", L"Icons jump when clicked", T_CHK, nullptr, 0, 0},
    {L"localSendButton", L"LocalSend button on the bar", T_CHK, nullptr, 0, 11},
    {L"localSendStart", L"Start LocalSend with FrameShell, hidden in the tray", T_CHK, nullptr, 0, 11},
    {L"localSendAutoClose", L"Close LocalSend after 5 idle minutes once files have been shared", T_CHK, nullptr, 0, 11},
    {L"localSendInstall", L"Install LocalSend if this PC does not have it (once)", T_CHK, nullptr, 0, 11},
    {L"musicPlayer", L"Music player: middle-click play for search and songs", T_CHK, nullptr, 0, 11},
    {L"quickLook", L"Quick Look: Space previews the selected file", T_CHK, nullptr, 0, 11},
    {L"showDownloads", L"Search button: Downloads tab (your newest downloads)", T_CHK, nullptr, 0, 11},
    {L"showShelf", L"Search button: Shelf tab (send files to your phone with LocalSend)", T_CHK, nullptr, 0, 11},
    {L"showLaunch", L"Quick-launch button", T_CHK, nullptr, 0, 14},
    {L"liveStyle", L"Look of the live buttons", T_CMB, OPTS(kLiveStyle), 11},
    {L"liveRate", L"Refresh every", T_CMB, OPTS(kLiveRate), 11},
    {L"netUnit", L"Network speed units", T_CMB, OPTS(kNetUnit), 11},
    {L"weatherUnit", L"Temperature unit", T_CMB, OPTS(kWxUnit), 11},
    {L"weatherCity", L"Weather city (empty = automatic)", T_TXT, nullptr, 0, 11},
    {L"launchPath", L"Quick-launch app (name or path)", T_TXT, nullptr, 0, 11},
    {L"gestOn", L"Use touchpad gestures", T_CHK, nullptr, 0, 12},
    {L"gestWin", L"Turn off Windows gestures for these", T_CHK, nullptr, 0, 12},
    {L"gestSens", L"Swipe sensitivity", T_CMB, OPTS(kGestSens), 12},
    {L"gestReload", L"Make Windows use the change now", T_BTN, nullptr, 0, 12, 0, 0, L"Restart Explorer"},
    {L"g3Tap", L"Three-finger tap", T_CMB, OPTS(kGest3), 12},
    {L"g3Left", L"Three-finger swipe left", T_CMB, OPTS(kGest3), 12},
    {L"g3Right", L"Three-finger swipe right", T_CMB, OPTS(kGest3), 12},
    {L"g3Up", L"Three-finger swipe up", T_CMB, OPTS(kGest3), 12},
    {L"g3Down", L"Three-finger swipe down", T_CMB, OPTS(kGest3), 12},
    {L"g4Tap", L"Four-finger tap", T_CMB, OPTS(kGest4), 12},
    {L"g4Left", L"Four-finger swipe left", T_CMB, OPTS(kGest4), 12},
    {L"g4Right", L"Four-finger swipe right", T_CMB, OPTS(kGest4), 12},
    {L"g4Up", L"Four-finger swipe up", T_CMB, OPTS(kGest4), 12},
    {L"g4Down", L"Four-finger swipe down", T_CMB, OPTS(kGest4), 12},
    {L"swAltTab", L"Use this switcher for Alt+Tab", T_CHK, nullptr, 0, 12},
    {L"swStyle", L"Switcher style (touchpad gestures)", T_CMB, OPTS(kSwStyle), 12},
    {L"swAltSame", L"Alt+Tab uses the same style as the gestures", T_CHK, nullptr, 0, 12},
    {L"swAltStyle", L"Alt+Tab switcher style", T_CMB, OPTS(kSwStyle), 12},
    {L"swSpeed", L"Switcher animation speed", T_CMB, OPTS(kSwSpeed), 12},
    {L"swThumbs", L"Live window previews", T_CHK, nullptr, 0, 12},
    {L"swWins", L"Windows to switch between", T_CMB, OPTS(kSwWins), 12},
    {L"autoHide", L"Auto-hide the bar", T_CHK, nullptr, 0, 1},
    {L"smartHide", L"Smart hide (only on empty desktop)", T_CHK, nullptr, 0, 1},
    {L"hideOnDesktop", L"Hide on empty desktop, show with apps", T_CHK, nullptr, 0, 1},
    {L"buttonSize", L"Button size", T_NUM, nullptr, 0, 1, 16, 48},
    {L"barOpacity", L"Bar opacity %", T_NUM, nullptr, 0, 0, 10, 100},
    {L"fontName", L"Font", T_CMB, nullptr, 0, 0},
    {L"hideTaskbar", L"Hide the Windows taskbar", T_CHK, nullptr, 0, 1},
    {L"showClock", L"Show the clock", T_CHK, nullptr, 0, 1},
    {L"clockPos", L"Clock position", T_CMB, OPTS(kClockPos), 14},
    {L"barStyle", L"Look of the bar", T_CMB, OPTS(kBarStyle), 1},
    {L"widgetOn", L"Show the desktop clock widget", T_CHK, nullptr, 0, 16},
    {L"widgetStyle", L"Widget style", T_CMB, OPTS(kWgStyle), 16},
    {L"widgetSeconds", L"Show seconds", T_CHK, nullptr, 0, 16},
    {L"widgetSong", L"Show the song and artist in the disc", T_CHK, nullptr, 0, 16},
    {L"widgetPins", L"Pinned apps button (folder icon)", T_CHK, nullptr, 0, 16},
    {L"widgetStatus", L"Battery percentage and volume button", T_CHK, nullptr, 0, 16},
    {L"widgetWeather", L"Show the weather", T_CHK, nullptr, 0, 16},
    {L"widgetColors", L"Widget colours", T_CMB, OPTS(kWgColors), 16},
    {L"widgetFont", L"Widget font", T_CMB, nullptr, 0, 16},
    {L"widgetOutline", L"Outline the text", T_CHK, nullptr, 0, 16},
    {L"visWidget", L"Music visualizer in the widget", T_CHK, nullptr, 0, 16},
    {L"visGain", L"Visualizer sensitivity (%)", T_NUM, nullptr, 0, 16, 20, 300},
    {L"showVisualizer", L"Visualizer on the bar (move it in Positions)", T_CHK, nullptr, 0, 16},
    {L"visColor", L"Visualizer colour", T_CMB, OPTS(kVisColor), 16},
    {L"showPrivacy", L"Dot while the mic or camera is in use", T_CHK, nullptr, 0, 2},
    {L"showNotices", L"Charger, battery and headphone notices", T_CHK, nullptr, 0, 2},
    {L"islandAccent", L"Fill the floating islands with the accent colour", T_CHK, nullptr, 0, 1},
    {L"islandFloat", L"Islands float inside a full frame", T_CHK, nullptr, 0, 1},
    {L"hyprApps", L"Hyprland look: show the app icons too", T_CHK, nullptr, 0, 1},
    {L"appsPos", L"Apps position", T_CMB, OPTS(kPlace), 14},
    {L"qsPos", L"Quick-settings buttons position", T_CMB, OPTS(kPlace), 14},
    {L"squeezeBar", L"Bar at the side: quick settings in one button", T_CHK, nullptr, 0, 14},
    {L"meetingPos", L"Where the button sits on the bar", T_CMB, OPTS(kMeetPos), 14},
    {L"searchButton", L"Search button before the apps", T_CMB, OPTS(kSearchBtn), 1},
    {L"clock24h", L"24-hour clock", T_CHK, nullptr, 0, 1},
    {L"clockAmPm", L"Show AM or PM (12-hour clock)", T_CHK, nullptr, 0, 1},
    {L"clockSeconds", L"Show seconds", T_CHK, nullptr, 0, 1},
    {L"clockShowDay", L"Clock shows the day of the week", T_CHK, nullptr, 0, 1},
    {L"clockShowDate", L"Clock shows the date", T_CHK, nullptr, 0, 1},
    {L"clockDateFormat", L"Clock date format", T_CMB, OPTS(kDate), 1},
    {L"showMedia", L"Now-playing button", T_CHK, nullptr, 0, 2},
    {L"showCaffeine", L"Caffeine button", T_CHK, nullptr, 0, 14},
    {L"showMic", L"Microphone button", T_CHK, nullptr, 0, 14},
    {L"showVolume", L"Volume button", T_CHK, nullptr, 0, 14},
    {L"showBrightness", L"Brightness button", T_CHK, nullptr, 0, 14},
    {L"showBluetooth", L"Bluetooth button", T_CHK, nullptr, 0, 14},
    {L"showWifi", L"Wi-Fi button", T_CHK, nullptr, 0, 14},
    {L"showBattery", L"Battery button (solid bar and islands)", T_CHK, nullptr, 0, 14},
    {L"hotCornerTopLeft", L"Top-left corner", T_CMB, OPTS(kCorner), 3},
    {L"hotCornerTopRight", L"Top-right corner", T_CMB, OPTS(kCorner), 3},
    {L"hotCornerBottomLeft", L"Bottom-left corner", T_CMB, OPTS(kCorner), 3},
    {L"hotCornerBottomRight", L"Bottom-right corner", T_CMB, OPTS(kCorner), 3},
    {L"hotCornerDelayMs", L"Dwell time (ms)", T_NUM, nullptr, 0, 3, 0, 1000},
    {L"buttonOrder", L"Button order (names, commas)", T_TXT, nullptr, 0, 14},
    {L"barBlur", L"Blur behind a see-through bar", T_CHK, nullptr, 0, 1},
    {L"nameSpeed", L"App name morph speed", T_CMB, OPTS(kNameSpeed), 1},
    {L"accentButtons", L"Accent buttons behind the bar icons", T_CHK, nullptr, 0, 1},
    {L"overviewBackground", L"Overview backdrop", T_CMB, OPTS(kOverview), 1},
    {L"windowFrame", L"Frame round the active window and snapped apps", T_CHK, nullptr, 0, 1},
    {L"wheelCycle", L"Wheel over the bar cycles windows", T_CHK, nullptr, 0, 4},
    {L"wheelSkipMinimized", L"Skip minimized windows", T_CHK, nullptr, 0, 4},
    {L"wheelWrapAround", L"Wrap around at the ends", T_CHK, nullptr, 0, 4},
    {L"wheelReverse", L"Reverse the direction", T_CHK, nullptr, 0, 4},
    {L"wheelBrowserTabs", L"Step through browser tabs", T_CHK, nullptr, 0, 4},
    {L"wheelBrowsers", L"Browsers (program names)", T_TXT, nullptr, 0, 4},
    {L"appClose", L"Show an X to close apps (beside apps behind; on the front app, rest on its icon)", T_CHK, nullptr, 0, 4},
    {L"heliumTabs", L"Your browser's tabs on the bar, each with an X", T_CHK, nullptr, 0, 4},
    {L"heliumSetup", L"Add the small extension to Helium or Chrome (once)", T_BTN, nullptr, 0, 4, 0, 0, L"Add to Helium"},
    {L"edgeSetup", L"Add the small extension to Edge (once)", T_BTN, nullptr, 0, 4, 0, 0, L"Add to Edge"},
    {L"showTray", L"Tray apps button", T_CHK, nullptr, 0, 14},
    {L"showPomodoro", L"Focus timer button", T_CHK, nullptr, 0, 14},
    {L"showWallpaper", L"Wallpaper button", T_CHK, nullptr, 0, 14},
    {L"showGaming", L"Gaming mode button", T_CHK, nullptr, 0, 14},
    {L"showWorkspaces", L"Workspace dots (right-click them for saved workspaces)", T_CHK, nullptr, 0, 14},
    {L"workspaceHotkey", L"Win+Ctrl+W opens Workspaces", T_CHK, nullptr, 0, 2},
    {L"gameApps", L"Freeze these programs (exe names, commas)", T_TXT, nullptr, 0, 2},
    {L"gameAuto", L"Start by itself in a full-screen game", T_CHK, nullptr, 0, 2},
    {L"gamePower", L"Best-performance power mode", T_CHK, nullptr, 0, 2},
    {L"gameDnd", L"Turn Do Not Disturb on", T_CHK, nullptr, 0, 2},
    {L"pomodoroWork", L"Focus minutes", T_NUM, nullptr, 0, 13, 1, 180},
    {L"pomodoroBreak", L"Break minutes", T_NUM, nullptr, 0, 13, 1, 60},
    {L"pomodoroDnd", L"Do Not Disturb while focusing", T_CHK, nullptr, 0, 13},
    {L"breakRemind", L"Remind me to drink water and stand up", T_CHK, nullptr, 0, 13},
    {L"breakMinutes", L"Minutes of use between reminders", T_NUM, nullptr, 0, 13, 1, 240},
    {L"showDoNotDisturb", L"Do Not Disturb button", T_CHK, nullptr, 0, 14},
    {L"showMeeting", L"Show the Meetings button", T_CHK, nullptr, 0, 17},
    {L"calendarFeeds", L"Calendar links (.ics), separated by spaces", T_TXT, nullptr, 0, 17},
    {L"meetingNotify", L"Remind me before a meeting", T_CHK, nullptr, 0, 17},
    {L"meetingLeadMin", L"Minutes before, for calendar meetings", T_NUM, nullptr, 0, 17, 1, 120},
    {L"clipHistory", L"Remember what I copy (for the Clipboard history gesture)", T_CHK, nullptr, 0, 13},
    {L"snippets", L"Text snippets: type a key such as ;sig and it becomes your text", T_CHK, nullptr, 0, 13},
    {L"editSnippets", L"The list of snippets (one \"key = text\" a line)", T_BTN, nullptr, 0, 13, 0, 0, L"Edit snippets"},
    {L"soundTheme", L"Sounds for the switcher, overview and focus timer", T_CMB, OPTS(kSoundTheme), 10},
    {L"soundVolume", L"Sound volume", T_NUM, nullptr, 0, 10, 0, 100},
    {L"typeSound", L"Typing sounds (a click for every key)", T_CHK, nullptr, 0, 10},
    {L"clipKeep", L"Clipboard entries to keep", T_NUM, nullptr, 0, 13, 5, 200},
    {L"meetingCalendar", L"Meeting mode calendar page (empty = Calendar app)", T_TXT, nullptr, 0, 13},
    {L"researchUrl", L"Page Research mode opens", T_TXT, nullptr, 0, 13},
    {L"spotlightEngine", L"Spotlight engine", T_CMB, OPTS(kEngine), 5},
    {L"spotlightHotkey", L"Alt+Space opens Spotlight", T_CHK, nullptr, 0, 5},
    {L"spotlightEverything", L"Spotlight lists files from anywhere", T_CHK, nullptr, 0, 5},
    {L"spotlightHideSystem", L"Hide Windows system folders from file search", T_CHK, nullptr, 0, 5},
    {L"setupIndex", L"Set up the index helper (asks for administrator once)", T_BTN, nullptr, 0, 5, 0, 0, L"Set up"},
    {L"removeIndex", L"Remove the index helper", T_BTN, nullptr, 0, 5, 0, 0, L"Remove"},
    {L"activityIsland", L"Island that fills beside the clock", T_CHK, nullptr, 0, 7},
    {L"activeCharge", L"Battery charging", T_CHK, nullptr, 0, 7},
    {L"activeDownload", L"Downloads", T_CHK, nullptr, 0, 7},
    {L"activeCopy", L"File copy / heavy disk use", T_CHK, nullptr, 0, 7},
    {L"activeMusic", L"Music (how far the song is)", T_CHK, nullptr, 0, 7},
    {L"activeTimer", L"Timer and pomodoro", T_CHK, nullptr, 0, 7},
    {L"wallpaperOn", L"Wallpaper engine (draws behind the icons)", T_CHK, nullptr, 0, 8},
    {L"wallpaperFolder", L"Folder of pictures (or one picture)", T_TXT, nullptr, 0, 8},
    {L"wallpaperMinutes", L"Change every (minutes, 0 = manual)", T_NUM, nullptr, 0, 8, 0, 1440},
    {L"wallpaperTransition", L"Transition", T_CMB, OPTS(kTrans), 8},
    {L"wallpaperSpeed", L"Change speed", T_CMB, OPTS(kSpeed3), 8},
    {L"wallpaperShuffle", L"Shuffle the pictures", T_CHK, nullptr, 0, 8},
    {L"autoColors", L"Colours follow the wallpaper", T_CHK, nullptr, 0, 8},
    {L"vividText", L"Bright or dark text to suit the background", T_CHK, nullptr, 0, 8},
    {L"glassEffect", L"Glass effect", T_CMB, OPTS(kGlass), 10},
    {L"glassBlur", L"Blur amount", T_NUM, nullptr, 0, 10, 0, 100},
    {L"glassTint", L"Tint strength", T_NUM, nullptr, 0, 10, 0, 100},
    {L"glassEdge", L"Edge highlight", T_NUM, nullptr, 0, 10, 0, 100},
    {L"cursorTrail", L"Cursor trail", T_CHK, nullptr, 0, 10},
    {L"trailStyle", L"Trail style", T_CMB, OPTS(kTrailStyle), 10},
    {L"trailLength", L"Trail length", T_CMB, OPTS(kTrailLen), 10},
    {L"organiseDownloads", L"Put new downloads in Date\\Website or App folders", T_CHK, nullptr, 0, 5},
    {L"downloadsOther", L"Also file downloads with no known source (under Other)", T_CHK, nullptr, 0, 5},
    {L"downloadsLayout", L"Folder layout", T_CMB, OPTS(kDlLayout), 5},
    {L"downloadsFolder", L"Downloads folder (empty = Windows Downloads)", T_TXT, nullptr, 0, 5},
    {L"autostart", L"Start FrameShell with Windows", T_CHK, nullptr, 0, 9},
    {L"copilotRightCtrl", L"Copilot key acts as Right Ctrl", T_CHK, nullptr, 0, 9},
    {L"settingsDark", L"Dark mode for this window (pure black)", T_CHK, nullptr, 0, 0},
    {L"checkUpdates", L"Check GitHub for updates at start", T_CHK, nullptr, 0, 9},
    {L"updateNow", L"Check for an update now", T_BTN, nullptr, 0, 9, 0, 0, L"Check now"},
    {L"lowResource", L"Low resource mode: no cursor trail, sound bars, window frame or charging island", T_CHK, nullptr, 0, 9},
    {L"restartNow", L"Restart FrameShell", T_BTN, nullptr, 0, 9, 0, 0, L"Restart"},
    {L"exportSettings", L"Save all my settings to a file (to back up or move to another PC)", T_BTN, nullptr, 0, 9, 0, 0, L"Export..."},
    {L"importSettings", L"Load settings from a file saved with Export", T_BTN, nullptr, 0, 9, 0, 0, L"Import..."},
    {L"showBuddy", L"Buddy on the bar (eyes follow the mouse)", T_CHK, nullptr, 0, 2},
    {L"buddyStyle", L"Buddy look", T_CMB, OPTS(kBuddy), 2},
    {L"buddyEffect", L"Screen effect when you click it", T_CMB, OPTS(kBuddyFx), 2},
    {L"buddyTalk", L"It says something when you click it", T_CHK, nullptr, 0, 2},
    {L"barLayout", L"Positions on the bar", T_LAY, nullptr, 0, 14},  // the list on the Positions page
    {L"combine", L"Combined button (like Ubuntu): one capsule on every bar", T_LAY, nullptr, 0, 14},  // its switch, and the rows' Combine
    {L"layoutReset", L"Put everything back where the theme had it", T_BTN, nullptr, 0, 21, 0, 0, L"Reset"},
};
static PCWSTR kPages[] = {L"Colours and font", L"Layout and clock", L"Buttons", L"Bar and frame", L"Mouse and corners", L"Search and files", L"Pinned apps", L"Icons and island", L"Wallpaper", L"General", L"Glass and trail", L"Live buttons", L"Touchpad", L"Focus and modes", L"Hidden from search", L"Window switcher", L"Desktop widget", L"Meetings", L"What's new", L"Themes", L"Dock", L"Positions"};
static const int kPageCount = 22, kPinsPage = 6, kHidePage = 14, kMeetingsPage = 17;

// ---- design tokens, after macOS System Settings: neutral greys, white cards, and blue only for what is on or chosen.
//   radius  8 (sidebar row) / 9 (control) / 12 (card)   type  13 small, 14 body, 16 title
// These are the light ones; SetLook swaps in the dark set.
static COLORREF kBg = RGB(245, 245, 247),     // window
                      kNav = RGB(232, 232, 236),    // sidebar
                      kPanel = RGB(255, 255, 255),  // card
                      kCardHi = RGB(247, 247, 249), // row under the pointer
                      kField = RGB(238, 238, 241),  // text boxes
                      kFind = RGB(221, 221, 226),   // search box, tab strip
                      kButton = RGB(229, 229, 234), kHover = RGB(218, 218, 224), kSel = RGB(209, 209, 214),
                      kLine = RGB(229, 229, 234),   // card outline, dividers
                      kOff = RGB(209, 209, 214), kOffHi = RGB(174, 174, 178),  // switches that are off, slider track
                      kText = RGB(29, 29, 31), kDim = RGB(99, 99, 102),
                      kAccent = RGB(0, 122, 255),   // system blue, for shapes
                      kAction = RGB(0, 100, 214),   // the same a step darker, under white text: 5.4:1 contrast
                      kActHi = RGB(0, 86, 186),     // that button under the pointer
                      kLink = RGB(0, 88, 208);
static void SetLook(bool dark) {  // dark: pure black for OLED screens
    static const COLORREF day[] = {kBg, kNav, kPanel, kCardHi, kField, kFind, kButton, kHover, kSel, kLine, kOff, kOffHi, kText, kDim, kAccent, kAction, kActHi, kLink};
    static const COLORREF night[] = {RGB(0, 0, 0), RGB(0, 0, 0), RGB(10, 10, 12), RGB(20, 17, 26), RGB(24, 23, 30), RGB(28, 27, 34), RGB(32, 31, 39), RGB(22, 20, 29), RGB(48, 28, 74),
                                     RGB(38, 36, 46), RGB(66, 64, 76), RGB(96, 92, 112), RGB(240, 238, 245), RGB(166, 162, 178), RGB(10, 132, 255), RGB(0, 100, 214), RGB(0, 112, 230), RGB(100, 176, 255)};
    COLORREF* const to[] = {&kBg, &kNav, &kPanel, &kCardHi, &kField, &kFind, &kButton, &kHover, &kSel, &kLine, &kOff, &kOffHi, &kText, &kDim, &kAccent, &kAction, &kActHi, &kLink};
    for (size_t i = 0; i < ARRAYSIZE(to); i++) *to[i] = (dark ? night : day)[i];
    // the menus and scroll bars Windows draws: these two have no name, only a number (Windows 10 1903 and later)
    static HMODULE ux = LoadLibraryW(L"uxtheme.dll");
    if (auto mode = ux ? (int(WINAPI*)(int))GetProcAddress(ux, MAKEINTRESOURCEA(135)) : nullptr) mode(dark ? 2 : 0);
    if (auto flush = ux ? (void(WINAPI*)())GetProcAddress(ux, MAKEINTRESOURCEA(136)) : nullptr) flush();
}
static void DarkFrame(HWND h) {  // the window's own edge
    const BOOL dark = kBg == 0;
    const COLORREF edge = dark ? kLine : 0xFFFFFFFF;  // the system's
    DwmSetWindowAttribute(h, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(h, 34, &edge, sizeof(edge));
}
static const int kSideW = 240, kHeadH = 48, kL = 264, kR = 964, kWinW = 988, kWinH = 768;  // sidebar, header bar, the column of cards, the window
enum { ID_PINS = 300, ID_HIDE = 301, ID_FIND = 302, ID_EDIT0 = 400 };
static HWND g_setWin, g_pinsEdit, g_hideEdit, g_drop, g_focusEdit;
static HFONT g_font, g_fontB, g_fontT, g_fontS, g_fontI;
// The Alt+Tab style only matters when Alt+Tab is set to differ from the gestures: otherwise its row is greyed out and cannot be opened
static bool Locked(const Field& f) {
    if (wcscmp(f.key, L"swAltStyle")) return false;
    for (auto& o : g_fields) if (!wcscmp(o.key, L"swAltSame")) return o.val == L"true";
    return false;
}
static HICON g_logo;  // the app icon, drawn in the page list header
static int g_hoverCard = -1;  // on the Themes page
static int g_page, g_hoverRow = -1, g_hoverNav = -1, g_hoverBtn, g_dragField = -1, g_dropField = -1, g_dropHover = -1;
static bool g_dirty;
static void Dirty(int ms = 250);
static void SaveSettings();
static std::wstring g_find;  // the search text; results replace the page while it is not empty
static HWND g_findEdit;
static bool OnPage(int p) { return g_find.empty() && g_page == p; }
static ULONG_PTR g_gdipTok;

static int Sc(int v) { return MulDiv(v, (int)GetDpiForSystem(), 96); }
static RECT Dr(int l, int t, int r, int b) { return {Sc(l), Sc(t), Sc(r), Sc(b)}; }
static bool In(RECT r, int x, int y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

// Anti-aliased rounded rectangle (GDI+): fill, optional 1 px outline, optional alpha. rad >= half the size makes a pill / circle.
static void RRX(HDC dc, RECT r, int rad, COLORREF fill, int alpha = 255, COLORREF line = CLR_NONE) {
    Gdiplus::Graphics g(dc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    float w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), x = (float)r.left, y = (float)r.top;
    float d = std::min((float)Sc(rad) * 2, std::min(w, h));
    Gdiplus::GraphicsPath p;
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
    if (fill != CLR_NONE) {
        Gdiplus::SolidBrush b(Gdiplus::Color((BYTE)alpha, GetRValue(fill), GetGValue(fill), GetBValue(fill)));
        g.FillPath(&b, &p);
    }
    if (line != CLR_NONE) {
        Gdiplus::GraphicsPath q;  // outline drawn half a pixel inside so it stays within the rect
        float e = 0.5f, dd = std::max(0.f, d - 1);
        q.AddArc(x + e, y + e, dd, dd, 180, 90);
        q.AddArc(x + w - dd - e, y + e, dd, dd, 270, 90);
        q.AddArc(x + w - dd - e, y + h - dd - e, dd, dd, 0, 90);
        q.AddArc(x + e, y + h - dd - e, dd, dd, 90, 90);
        q.CloseFigure();
        Gdiplus::Pen pen(Gdiplus::Color(255, GetRValue(line), GetGValue(line), GetBValue(line)), 1.f);
        g.DrawPath(&pen, &q);
    }
}
static void RR(HDC dc, RECT r, int rad, COLORREF c) { RRX(dc, r, rad, c); }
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

// Design units (96 dpi): window 940 x 736. Each page is a list of items: small group headings and 40 high setting cards.
// A page is an ordered list: "#TITLE" is a heading, anything else the key of a setting. Search walks the same lists.
static const PCWSTR kR0[] = {L"#SETTINGS WINDOW", L"settingsDark", L"#COLOURS", L"theme", L"backgroundColor", L"accentColor", L"textColor", L"vividText", L"autoColors", L"#FONT", L"fontName"};
static const PCWSTR kR1[] = {L"#BAR ITEMS", L"searchButton", L"#BEHAVIOUR", L"autoHide", L"smartHide", L"hideOnDesktop", L"hideTaskbar",
    L"#CLOCK", L"showClock", L"clock24h", L"clockAmPm", L"clockSeconds", L"clockShowDay", L"clockShowDate", L"clockDateFormat"};
static const PCWSTR kR2[] = {L"#WORKSPACES", L"workspaceHotkey", L"#INDICATORS", L"showPrivacy", L"showNotices", L"#BUDDY", L"showBuddy", L"buddyStyle", L"buddyEffect", L"buddyTalk", L"#MUSIC", L"showMedia", L"musicPlayer", L"#LOCALSEND", L"localSendButton", L"localSendStart", L"localSendAutoClose", L"#GAMING MODE", L"gameApps", L"gameAuto", L"gamePower", L"gameDnd"};
static const PCWSTR kRDock[] = {L"#DOCK", L"dock", L"dockStyle", L"#ICONS", L"dockSize", L"dockSpacing", L"#EFFECTS", L"dockZoom", L"dockBounce"};
static const PCWSTR kR3[] = {L"#POSITION AND SIZE", L"barSide", L"barStyle", L"islandAccent", L"islandFloat", L"hyprApps", L"barWidth", L"frameWidth", L"cornerRadius", L"iconSize", L"buttonSize",
    L"#APP WINDOWS", L"windowFrame", L"#OTHER SCREENS", L"otherScreens", L"otherStyle", L"otherDots", L"otherApps", L"otherClock"};
static const PCWSTR kR4[] = {L"#OVER THE APPS", L"appClose", L"wheelCycle", L"wheelSkipMinimized", L"wheelWrapAround", L"wheelReverse", L"#BROWSERS", L"wheelBrowserTabs", L"wheelBrowsers", L"#BROWSER TABS ON THE BAR", L"heliumTabs", L"heliumSetup", L"edgeSetup",
    L"#HOT CORNERS", L"hotCornerTopLeft", L"hotCornerTopRight", L"hotCornerBottomLeft", L"hotCornerBottomRight", L"hotCornerDelayMs"};
static const PCWSTR kR5[] = {L"#SPOTLIGHT", L"spotlightEngine", L"spotlightHotkey", L"spotlightEverything", L"spotlightHideSystem", L"setupIndex", L"removeIndex",
    L"#SHELF AND QUICK LOOK", L"showShelf", L"showDownloads", L"quickLook", L"#DOWNLOADS", L"organiseDownloads", L"downloadsLayout", L"downloadsOther", L"downloadsFolder"};
static const PCWSTR kR7[] = {L"#ICONS", L"iconStyle", L"accentButtons", L"#ACTIVE APP", L"nameSpeed", L"#ACTIVITY ISLAND", L"activityIsland", L"activeCharge", L"activeDownload", L"activeCopy", L"activeMusic", L"activeTimer"};
static const PCWSTR kR8[] = {L"#ENGINE", L"wallpaperOn", L"wallpaperFolder", L"wallpaperShuffle", L"wallpaperMinutes", L"#TRANSITION", L"wallpaperTransition", L"wallpaperSpeed",
    L"#OVERVIEW", L"overviewBackground"};
static const PCWSTR kR9[] = {L"#STARTUP", L"autostart", L"copilotRightCtrl", L"checkUpdates", L"#PERFORMANCE", L"lowResource", L"#MAINTENANCE", L"updateNow", L"restartNow", L"#BACK UP AND MOVE", L"exportSettings", L"importSettings"};
static const PCWSTR kR10[] = {L"#BAR GLASS", L"glassEffect", L"barOpacity", L"barBlur", L"glassBlur", L"glassTint", L"glassEdge",
    L"#SOUNDS", L"soundTheme", L"soundVolume", L"typeSound",
    L"#MOUSE POINTER", L"cursorTrail", L"trailStyle", L"trailLength"};
static const PCWSTR kR11[] = {L"#HYPRLAND BAR", L"hyprCpu", L"hyprRam", L"hyprBattery", L"hyprDisk", L"#LOOK AND UNITS", L"liveStyle", L"liveRate", L"netUnit", L"weatherUnit",
    L"#WEATHER AND LAUNCH", L"weatherCity", L"launchPath"};
static const PCWSTR kR12[] = {L"#TOUCHPAD GESTURES", L"gestOn", L"gestWin", L"gestSens", L"gestReload", L"#THREE FINGERS", L"g3Tap", L"g3Left", L"g3Right", L"g3Up", L"g3Down",
    L"#FOUR FINGERS", L"g4Tap", L"g4Left", L"g4Right", L"g4Up", L"g4Down"};
static const PCWSTR kR13[] = {L"#FOCUS TIMER", L"pomodoroWork", L"pomodoroBreak", L"pomodoroDnd", L"#BREAK REMINDER", L"breakRemind", L"breakMinutes", L"#MODES", L"meetingCalendar", L"researchUrl",
    L"#QUICK TOOLS", L"clipHistory", L"clipKeep", L"#TEXT SNIPPETS", L"snippets", L"editSnippets"};
static const PCWSTR kR15[] = {L"#ALT+TAB", L"swAltTab", L"swAltSame", L"swAltStyle", L"#LOOK AND FEEL", L"swStyle", L"swSpeed", L"swThumbs", L"swWins"};
static const PCWSTR kR18[] = {L"#START AGAIN", L"layoutReset"};
struct PageRows { int page; const PCWSTR* rows; int n; };
#define PR(p, a) {p, a, (int)ARRAYSIZE(a)}
static const PCWSTR kR16[] = {L"#DESKTOP WIDGET", L"widgetOn", L"widgetStyle", L"widgetSeconds", L"widgetWeather", L"widgetSong", L"widgetPins", L"widgetStatus", L"#WIDGET COLOURS", L"widgetColors", L"widgetFont", L"widgetOutline",
    L"#MUSIC VISUALIZER", L"showVisualizer", L"visColor", L"visWidget", L"visGain"};
static const PCWSTR kR17[] = {L"#BUTTON", L"showMeeting", L"#REMINDERS", L"meetingNotify", L"meetingLeadMin", L"#CALENDAR LINKS", L"calendarFeeds"};
static const PageRows kLay[] = {PR(0, kR0), PR(3, kR3), PR(7, kR7), PR(10, kR10), PR(8, kR8), PR(1, kR1), PR(2, kR2), PR(11, kR11), PR(21, kR18),
                                PR(12, kR12), PR(15, kR15), PR(4, kR4), PR(5, kR5), PR(13, kR13), PR(9, kR9), PR(16, kR16), PR(17, kR17), PR(20, kRDock)};
static PCWSTR kPageDesc[] = {
    L"Theme, the three colours and the font", L"Where the apps, quick settings and clock sit, hiding, and the clock",
    L"Settings for the buddy, music, LocalSend, gaming mode and the indicators", L"Which edge the bar is on, how thick it is, and the look of the bar",
    L"What the mouse wheel does over the bar, and the screen corners", L"Spotlight, finding files anywhere, and download folders",
    L"Programs pinned to the bar", L"Icon look, the active app, and the island beside the clock",
    L"Wallpaper engine, transitions and the overview backdrop", L"Startup, updates and maintenance",
    L"Glass for the bar and panels, the see-through bar, and the cursor trail",
    L"CPU and memory, network speed, weather and a quick-launch button (right-click each for details)",
    L"Swipes and taps on a Precision Touchpad", L"The focus timer, breaks, Do Not Disturb, modes and quick tools",
    L"Files and folders that never show up in Spotlight file search", L"Alt+Tab and the three-finger window switcher",
    L"A clock, day and date on the desktop that follows the wallpaper, and a music visualizer",
    L"The camera button: where it sits, reminders before each meeting, and calendar links that feed it",
    L"Every release and what it added, newest first",
    L"One click changes the bar, frame, icons and colours together. Only LiMaT favorite also sets buttons, gestures and the widget",
    L"Your apps in a dock of their own, at the left or the bottom",
    L"Where each item sits. Arrows change the order. On a side bar, Left is the top and Right the bottom"};
// One plain glyph for each page, as in Ubuntu's sidebar.
static const WCHAR kGlyph[] = {0xE790, 0xE823, 0xE8A9, 0xE7F4, 0xE8B0, 0xE721, 0xE718, 0xE706, 0xE8B9, 0xE713, 0xE794, 0xE8C0, 0xE7C9, 0xE708, 0xE7B3, 0xE7C4, 0xE8A1, 0xE714, 0xE789, 0xE771, 0xE90E, 0xE8CB};
// "FOCUS AND DND" -> "Focus and DND": the small headings in sentence case, a few words kept in capitals
static std::wstring Sentence(PCWSTR s) {
    std::wstring o = s;
    bool start = true;
    for (auto& c : o) { c = start ? towupper(c) : towlower(c); start = c == L'+'; }
    for (PCWSTR w : {L"Ai", L"Dnd", L"dnd", L"Cpu"}) for (size_t p = 0; (p = o.find(w, p)) != std::wstring::npos; p += wcslen(w))
        if ((p == 0 || o[p - 1] == L' ') && (p + wcslen(w) == o.size() || o[p + wcslen(w)] == L' ')) for (size_t k = 0; k < wcslen(w); k++) o[p + k] = towupper(o[p + k]);
    if (o == L"Localsend") o = L"LocalSend";  // a name of its own
    return o;
}

struct Item { int f; PCWSTR head; int y; int kind = 0, h = 0; };  // f = field index, or -1 for a heading; kind 1-3: release, group, line of the What's new page
static std::vector<Item> g_items;            // of the page now shown
static const int kItemTop = 118, kRowH = 46, kRowStep = 46, kHeadStep = 36;  // the rows of a group touch: one rounded block with hairlines between them

// Pages longer than the window scroll with the mouse wheel: items are laid out from the top, then moved up by g_scroll.
static int g_scroll, g_maxScroll;
static const int kViewTop = 112, kViewBot = 762;
static int FieldIdx(PCWSTR key) {
    for (int i = 0; i < (int)ARRAYSIZE(g_fields); i++) if (!wcscmp(g_fields[i].key, key)) return i;
    return -1;
}
// The What's new page: every release from CHANGELOG.md (whatsnew.awk turns it into whatsnew.inc when building)
struct News { int kind; PCWSTR text; };
static const News kNews[] = {
#include "whatsnew.inc"
};
static const int kNewsPage = 18, kNewsW = 650;
static int NewsH(PCWSTR t) {  // height of a wrapped line
    HDC dc = GetDC(nullptr);
    SelectObject(dc, g_font);
    RECT r{0, 0, Sc(kNewsW), 0};
    DrawTextW(dc, t, -1, &r, DT_CALCRECT | DT_WORDBREAK);
    ReleaseDC(nullptr, dc);
    return MulDiv(r.bottom, 96, (int)GetDpiForSystem()) + 6;
}
static int LayoutCards(int y);  // the Themes page
static void ScrollCards(int by);
// The Positions page: every item on the bar, its place (0 start, 1 centre, 2 end) and the setting that shows it
struct LayName { PCWSTR name, label, show; };
static const LayName kLayNames[] = {  // the buttons first, in the bar's own order (kBtnNames), then the rest
    {L"battery", L"Battery", L"showBattery"}, {L"wifi", L"Wi-Fi", L"showWifi"}, {L"bluetooth", L"Bluetooth", L"showBluetooth"}, {L"brightness", L"Brightness", L"showBrightness"},
    {L"volume", L"Volume", L"showVolume"}, {L"mic", L"Microphone", L"showMic"}, {L"caffeine", L"Caffeine", L"showCaffeine"}, {L"dnd", L"Do Not Disturb", L"showDoNotDisturb"},
    {L"pomodoro", L"Focus timer", L"showPomodoro"}, {L"media", L"Music buttons", L"showMedia"}, {L"tray", L"Tray apps", L"showTray"}, {L"cpu", L"CPU", L"showCpu"},
    {L"ram", L"Memory", L"showRam"}, {L"disk", L"Disk", L"showDisk"}, {L"temp", L"Temperature", L"showTemp"}, {L"power", L"Power used", L"showWatt"},
    {L"net", L"Network speed", L"showNet"}, {L"weather", L"Weather", L"showWeather"}, {L"launch", L"Quick launch", L"showLaunch"}, {L"meeting", L"Meetings", L"showMeeting"},
    {L"wallpaper", L"Wallpaper", L"showWallpaper"}, {L"gaming", L"Gaming mode", L"showGaming"}, {L"localsend", L"LocalSend", L"localSendButton"}, {L"buddy", L"Buddy (eyes)", L"showBuddy"},
    {L"visualizer", L"Music visualizer", L"showVisualizer"}, {L"privacy", L"Mic / camera dot", L"showPrivacy"},
    {L"search", L"Search button", L"searchButton"}, {L"apps", L"Apps", nullptr}, {L"workspaces", L"Workspace dots", L"showWorkspaces"}, {L"clock", L"Clock and date", L"showClock"}};
static const int kLayButtons = 26;
static std::vector<std::pair<int, int>> g_lay;  // index into kLayNames and place, sorted by place: the bar read from start to end
static int LayIdx(const std::wstring& n) {
    for (int i = 0; i < (int)ARRAYSIZE(kLayNames); i++) if (n == kLayNames[i].name) return i;
    return -1;
}
static std::vector<std::wstring> Split(const std::wstring& s) {
    std::vector<std::wstring> o;
    std::wstring w;
    for (WCHAR c : s + L",")
        if (c != L',' && c != L' ') w += (WCHAR)towlower(c);
        else if (!w.empty()) { o.push_back(w); w.clear(); }
    return o;
}
static std::wstring StateText(PCWSTR key) {
    WCHAR b[1024];
    GetPrivateProfileStringW(L"state", key, L"", b, ARRAYSIZE(b), ShimState().c_str());
    return b;
}
static void LoadLay() {
    g_lay.clear();
    auto val = [](PCWSTR key) { return g_fields[FieldIdx(key)].val; };
    auto add = [](int i, int r) {
        if (i >= 0 && std::none_of(g_lay.begin(), g_lay.end(), [&](auto& x) { return x.first == i; })) g_lay.push_back({i, r});
    };
    std::wstring list = val(L"barLayout");
    if (!list.empty()) {
        if (const std::wstring o = StateText(L"layoutOver"); !o.empty() && StateText(L"layoutBase") == list) list = o;  // Shift+dragged on the bar since
        for (auto& w : Split(list)) {
            const size_t q = w.find(L':');
            const wchar_t at = q == std::wstring::npos || q + 1 >= w.size() ? L'e' : w[q + 1];
            add(LayIdx(w.substr(0, q)), at == L's' ? 0 : at == L'c' ? 1 : 2);
        }
        for (int i = 0; i < (int)ARRAYSIZE(kLayNames); i++) add(i, 2);
    } else {  // nothing arranged yet: what the bar does with the older settings, as it draws them
        std::wstring order = val(L"buttonOrder");
        if (const std::wstring o = StateText(L"orderOver"); !o.empty() && StateText(L"orderBase") == order) order = o;
        std::vector<int> btns;
        for (auto& w : Split(order)) if (int i = LayIdx(w); i >= 0 && i < kLayButtons && std::find(btns.begin(), btns.end(), i) == btns.end()) btns.push_back(i);
        for (int i = 0; i < kLayButtons; i++) {
            if (std::find(btns.begin(), btns.end(), i) != btns.end()) continue;
            if (i >= 12 && i <= 15) btns.insert(std::find(btns.begin(), btns.end(), i - 1) + 1, i);  // the meters go beside the CPU
            else btns.push_back(i);
        }
        const bool hy = val(L"barStyle") == L"hyprland", docked = val(L"dock") == L"left" || val(L"dock") == L"bottom";
        auto live = [](int i) { return (i >= 11 && i <= 17); };  // with a dock the live buttons sit at the start
        auto at = [&](PCWSTR key, int other) { const std::wstring v = val(key); return v == L"start" ? 0 : v == L"center" ? 1 : v == L"end" ? 2 : other; };
        const int rA = hy ? 0 : at(L"appsPos", 0), rQ = hy ? 2 : at(L"qsPos", 2), rC = docked ? 1 : hy ? 1 : at(L"clockPos", 2), rM = at(L"meetingPos", 3);
        const int meet = LayIdx(L"meeting");
        for (int r = 0; r < 3; r++)
            for (const char* p = r == 0 ? "PLMCAQ" : "AQCM"; *p; p++) {
                if (*p == 'P' && r == 0) add(LayIdx(L"workspaces"), r);
                else if (*p == 'L' && r == 0) { for (int i : btns) if (docked && live(i)) add(i, r); }
                else if (*p == 'M' && rM == r) add(meet, r);
                else if (*p == 'C' && rC == r) add(LayIdx(L"clock"), r);
                else if (*p == 'A' && rA == r) { add(LayIdx(L"search"), r); add(LayIdx(L"apps"), r); }
                else if (*p == 'Q' && rQ == r) for (int i : btns) if ((i != meet || rM == 3) && !(docked && live(i))) add(i, r);
            }
    }
    std::stable_sort(g_lay.begin(), g_lay.end(), [](auto& a, auto& b) { return a.second < b.second; });
}
static void SaveLay() {
    std::wstring s;
    for (auto& [i, r] : g_lay) s += (s.empty() ? L"" : L",") + std::wstring(kLayNames[i].name) + (r == 0 ? L":s" : r == 1 ? L":c" : L":e");
    g_fields[FieldIdx(L"barLayout")].val = s;
    WritePrivateProfileStringW(L"state", L"layoutOver", nullptr, ShimState().c_str());
    Dirty();
}
static bool LayOn(const LayName& n) {
    if (!n.show) return true;
    const std::wstring& v = g_fields[FieldIdx(n.show)].val;
    return !wcscmp(n.show, L"searchButton") ? v != L"off" : v == L"true";
}
static void LayShow(const LayName& n) {  // flip the setting that shows the item
    std::wstring& v = g_fields[FieldIdx(n.show)].val;
    if (!wcscmp(n.show, L"searchButton")) v = v == L"off" ? L"icon" : L"off";
    else v = v == L"true" ? L"false" : L"true";
}
// The buttons in the combined button now. Nothing chosen yet: a squeezed side bar has Wi-Fi, volume and battery in one.
static std::vector<std::wstring> CombNow() {
    const std::wstring v = g_fields[FieldIdx(L"combine")].val, side = g_fields[FieldIdx(L"barSide")].val;
    if (v == L"off") return {};
    if (!v.empty()) return Split(v);
    if ((side == L"left" || side == L"right") && g_fields[FieldIdx(L"squeezeBar")].val == L"true") return {L"wifi", L"volume", L"battery"};
    return {};
}
static void CombSave(const std::vector<std::wstring>& list) {
    std::wstring s;
    for (auto& w : list) s += (s.empty() ? L"" : L",") + w;
    g_fields[FieldIdx(L"combine")].val = s.empty() ? L"off" : s;
    Dirty();
}
static void CombFlip(PCWSTR name) {
    auto list = CombNow();
    if (auto it = std::find(list.begin(), list.end(), name); it != list.end()) list.erase(it);
    else list.push_back(name);
    CombSave(list);
}
static bool CombHas(PCWSTR name) {
    const auto list = CombNow();
    return std::find(list.begin(), list.end(), name) != list.end();
}
static bool CanCombine(int n) { return n < kLayButtons && wcscmp(kLayNames[n].name, L"media") && wcscmp(kLayNames[n].name, L"buddy") && wcscmp(kLayNames[n].name, L"visualizer") && wcscmp(kLayNames[n].name, L"privacy"); }
static RECT CombSwitch(int y) { return Dr(kR - 342, y + 12, kR - 302, y + 34); }
static void Switch(HDC dc, RECT c, bool on) {
    RRX(dc, c, 13, on ? kAccent : kOff);
    const int d = c.bottom - c.top - Sc(6), x = on ? c.right - Sc(3) - d : c.left + Sc(3);
    RRX(dc, RECT{x, c.top + Sc(3), x + d, c.top + Sc(3) + d}, 20, RGB(255, 255, 255));
}
static void LayMove(int row, int by) {  // one step; past the last of its place it joins the next place
    const int to = row + by;
    if (to < 0 || to >= (int)g_lay.size()) {
        g_lay[row].second = std::clamp(g_lay[row].second + by, 0, 2);
    } else if (g_lay[to].second == g_lay[row].second) std::swap(g_lay[row], g_lay[to]);
    else g_lay[row].second += g_lay[to].second > g_lay[row].second ? 1 : -1;
}
static RECT LayUp(int y) { return Dr(kL + 10, y + 9, kL + 38, y + 37); }
static RECT LayDown(int y) { return Dr(kL + 40, y + 9, kL + 68, y + 37); }
static RECT LaySwitch(int y) { return Dr(kR - 196, y + 12, kR - 156, y + 34); }
static RECT LayPlace(int y) { return Dr(kR - 130, y + 7, kR - 14, y + 39); }

static bool g_more[kPageCount];  // "More options" opened on that page, until the window closes
static bool Fine(PCWSTR k) {
    for (PCWSTR n : {L"barWidth", L"frameWidth", L"cornerRadius", L"iconSize", L"buttonSize", L"barOpacity", L"barBlur", L"glassBlur", L"glassTint", L"glassEdge",
                     L"visGain", L"hotCornerDelayMs"})
        if (!wcscmp(k, n)) return true;
    return false;
}
static bool FromWallpaper(PCWSTR k) {
    if (wcscmp(k, L"backgroundColor") && wcscmp(k, L"accentColor") && wcscmp(k, L"textColor")) return false;
    const int a = FieldIdx(L"autoColors");
    return a >= 0 && g_fields[a].val == L"true";
}
static void BuildItems() {
    g_items.clear();
    int y = kItemTop;
    auto head = [&](PCWSTR t) { if (!g_items.empty()) y += 8; g_items.push_back({-1, t, y}); y += kHeadStep; };
    auto add = [&](int fi) { g_items.push_back({fi, nullptr, y}); y += kRowStep; };
    static std::wstring up[kPageCount];  // page names in capitals, the headings of the search results
    if (up[0].empty()) for (int i = 0; i < kPageCount; i++) { up[i] = kPages[i]; for (auto& c : up[i]) c = towupper(c); }
    std::vector<bool> placed(ARRAYSIZE(g_fields));
    for (auto& pl : kLay) for (int r = 0; r < pl.n; r++) if (pl.rows[r][0] != L'#') if (int fi = FieldIdx(pl.rows[r]); fi >= 0) placed[fi] = true;
    if (!g_find.empty()) {
        for (auto& pl : kLay) {
            bool any = false;
            for (int r = 0; r < pl.n; r++) {
                if (pl.rows[r][0] == L'#') continue;
                int fi = FieldIdx(pl.rows[r]);
                if (fi < 0 || (!StrStrIW(g_fields[fi].label, g_find.c_str()) && !StrStrIW(g_fields[fi].key, g_find.c_str()))) continue;
                if (!any) { head(up[pl.page].c_str()); any = true; }
                add(fi);
            }
        }
    } else {
        if (g_page == kNewsPage)
            for (auto& n : kNews) {
                if (n.kind == 1) { if (!g_items.empty()) y += 10; g_items.push_back({-1, n.text, y, 1}); y += 30; }
                else if (n.kind == 2) { g_items.push_back({-1, n.text, y, 2}); y += 24; }
                else { int h = NewsH(n.text); g_items.push_back({-1, n.text, y, 3, h}); y += h; }
            }
        if (g_page == 21) {
            LoadLay();
            const int lf = FieldIdx(L"barLayout");
            g_items.push_back({FieldIdx(L"combine"), nullptr, y, 5});
            y += kRowStep + 34;  // room for the column names
            for (int i = 0; i < (int)g_lay.size(); i++) { g_items.push_back({lf, nullptr, y, 4, i}); y += kRowStep; }
        }
        std::vector<int> fine;
        for (auto& pl : kLay) {
            if (pl.page != g_page) continue;
            PCWSTR pend = nullptr;  // a heading is shown only once a setting under it is
            for (int r = 0; r < pl.n; r++) {
                if (pl.rows[r][0] == L'#') pend = pl.rows[r] + 1;
                else if (int fi = FieldIdx(pl.rows[r]); fi >= 0) {
                    if (FromWallpaper(g_fields[fi].key)) continue;
                    if (Fine(g_fields[fi].key)) { fine.push_back(fi); continue; }
                    if (pend) { head(pend); pend = nullptr; }
                    add(fi);
                }
            }
        }
        if (!fine.empty()) {
            y += 14;
            g_items.push_back({FieldIdx(L"autoColors"), nullptr, y, 6, g_more[g_page]});  // the field is a stand-in: the row only opens
            y += kRowStep;
            if (g_more[g_page]) { y += 10; for (int fi : fine) add(fi); }
        }
        if (g_page == 19) y = LayoutCards(y);
        if (g_page == 9) {  // a setting no page lists is still reachable
            bool any = false;
            for (int i = 0; i < (int)ARRAYSIZE(g_fields); i++) {
                if (placed[i] || g_fields[i].page == kPinsPage || g_fields[i].page == kHidePage) continue;
                if (!any) { head(L"OTHER"); any = true; }
                add(i);
            }
        }
    }
    g_maxScroll = std::max(0, y + 8 - kViewBot);
    g_scroll = std::clamp(g_scroll, 0, g_maxScroll);
    for (auto& it : g_items) it.y -= g_scroll;
    ScrollCards(g_scroll);
}
static RECT RowRect(int y) { return Dr(kL, y, kR, y + kRowH); }
static RECT CtlRect(const Field& f, int y) {  // the interactive part of a card
    switch (f.type) {
        case T_CHK: return Dr(kR - 54, y + 12, kR - 14, y + 34);
        case T_CMB: return Dr(kR - 380, y + 6, kR - 14, y + 40);
        case T_BTN: return Dr(kR - 254, y + 6, kR - 14, y + 40);
        case T_NUM: return Dr(kR - 340, y + 6, kR - 58, y + 40);
        case T_CLR: return Dr(kR - 160, y + 6, kR - 14, y + 40);
        default: return Dr(kR - 330, y + 6, kR - 14, y + 40);
    }
}
static RECT SwatchRect(int y) { return Dr(kR - 152, y + 13, kR - 132, y + 33); }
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

static RECT BtnMenu() { return Dr(kSideW - 42, 8, kSideW - 10, 40); }
static RECT FindBox() { return Dr(12, 52, kSideW - 12, 84); }
static RECT BtnMin() { return Dr(kR - 50, 12, kR - 26, 36); }
static RECT BtnClose() { return Dr(kR - 14, 12, kR + 10, 36); }
static RECT SiteLink() { return Dr(12, 740, kSideW - 12, 760); }
static void Ring(HDC dc, RECT r) {  // two pixels of orange round the box that has the keyboard
    RRX(dc, r, 9, CLR_NONE, 255, kAccent);
    InflateRect(&r, -1, -1);
    RRX(dc, r, 8, CLR_NONE, 255, kAccent);
}

// The sidebar has eight sections; a section's pages are the tabs across the top of it. The numbers are page indexes.
struct Sect { PCWSTR name; WCHAR glyph; COLORREF col; int n, page[4]; };
static const Sect kSects[] = {
    {L"Appearance", 0xE790, RGB(175, 82, 222), 4, {19, 0, 7, 10}},
    {L"Bar and Dock", 0xE7F4, RGB(0, 122, 255), 4, {3, 20, 1, 6}},
    {L"Buttons", 0xE8A9, RGB(255, 149, 0), 4, {21, 2, 11, 17}},
    {L"Desktop", 0xE8B9, RGB(48, 176, 80), 2, {8, 16}},
    {L"Mouse and Touch", 0xE8B0, RGB(99, 99, 102), 3, {12, 15, 4}},
    {L"Search", 0xE721, RGB(0, 150, 200), 2, {5, 14}},
    {L"Focus", 0xE708, RGB(88, 86, 214), 1, {13}},
    {L"General", 0xE713, RGB(142, 142, 147), 2, {9, 18}}};
static PCWSTR kTabName[] = {L"Colours", L"Clock and layout", L"Button options", L"Bar and frame", L"Mouse and corners", L"Search", L"Pinned apps", L"Icons",
    L"Wallpaper", L"General", L"Effects", L"Live buttons", L"Touchpad", L"Focus", L"Hidden", L"Window switcher", L"Widget", L"Meetings", L"What's new", L"Themes", L"Dock", L"Positions"};
static const int kSectCount = (int)ARRAYSIZE(kSects), kNavTop = 96, kNavItem = 36, kTabTop = 50;
static int g_last[kSectCount], g_hoverTab = -1;  // the tab each section was left on
static int SectOf(int page) {
    for (int k = 0; k < kSectCount; k++) for (int i = 0; i < kSects[k].n; i++) if (kSects[k].page[i] == page) return k;
    return 0;
}
static RECT NavRect(int k) { return Dr(10, kNavTop + k * kNavItem, kSideW - 10, kNavTop + k * kNavItem + kNavItem - 2); }
static int NavAt(int x, int y) {  // the section under a point, or -1
    for (int k = 0; k < kSectCount; k++) if (In(NavRect(k), x, y)) return k;
    return -1;
}
static RECT TabRect(int i, int n) {
    const int each = std::min(150, (kR - kL) / n), left = kL + (kR - kL - each * n) / 2;
    return Dr(left + i * each, kTabTop, left + (i + 1) * each, kTabTop + 28);
}
static int TabAt(int x, int y) {  // the page of the tab under a point, or -1
    const Sect& s = kSects[SectOf(g_page)];
    if (g_find.empty() && s.n > 1) for (int i = 0; i < s.n; i++) if (In(TabRect(i, s.n), x, y)) return s.page[i];
    return -1;
}
// A change applies by itself a moment later; typing waits a little longer
static void Dirty(int ms) {
    g_dirty = true;
    if (g_setWin) SetTimer(g_setWin, 7, ms, nullptr);
}

static bool ListEmpty(HWND e) { return !GetWindowTextLengthW(e) && g_focusEdit != e; }
static void LayoutEdits() {
    for (auto& f : g_fields) if (f.edit) ShowWindow(f.edit, SW_HIDE);
    for (auto& it : g_items) {
        if (it.f < 0 || it.kind == 6) continue;
        Field& f = g_fields[it.f];
        if (!f.edit || it.y < kViewTop || it.y + kRowH > kViewBot) continue;  // scrolled out of sight
        RECT c = CtlRect(f, it.y);
        int padL = Sc(f.type == T_CLR ? 36 : 12), h = Sc(20);  // the card around it is painted by Paint; the edit sits inside
        SetWindowPos(f.edit, nullptr, c.left + padL, c.top + ((c.bottom - c.top) - h) / 2, c.right - c.left - padL - Sc(10), h, SWP_NOZORDER | SWP_SHOWWINDOW);
    }
    {
        RECT c = Dr(46, 58, 200, 78);
        SetWindowPos(g_findEdit, nullptr, c.left, c.top, c.right - c.left, c.bottom - c.top, SWP_NOZORDER);
        ShowWindow(g_findEdit, g_find.empty() && g_focusEdit != g_findEdit ? SW_HIDE : SW_SHOW);  // an empty, unused box shows its hint instead
    }
    auto list = [](HWND e, bool on, RECT c) {  // an empty list nobody is typing in gives way to a note saying how to fill it
        if (on) SetWindowPos(e, nullptr, c.left, c.top, c.right - c.left, c.bottom - c.top, SWP_NOZORDER);
        ShowWindow(e, on && !ListEmpty(e) ? SW_SHOW : SW_HIDE);
    };
    list(g_pinsEdit, OnPage(kPinsPage), Dr(kL + 14, 128, kR - 14, 518));
    list(g_hideEdit, OnPage(kHidePage), Dr(kL + 14, 128, kR - 14, 418));
}

static RECT HideFolderBtn() { return Dr(kL, 440, kL + 140, 474); }
static RECT HideFileBtn() { return Dr(kL + 152, 440, kL + 292, 474); }
static RECT PinBtn() { return Dr(kL, 576, kL + 170, 610); }

// The Windows folder or file picker; "" when cancelled
static std::wstring PickPath(HWND owner, bool folder) {
    std::wstring r;
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    IFileOpenDialog* d = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&d)))) {
        DWORD o = 0;
        d->GetOptions(&o);
        d->SetOptions(o | FOS_FORCEFILESYSTEM | (folder ? FOS_PICKFOLDERS : 0));
        if (SUCCEEDED(d->Show(owner))) {
            IShellItem* it = nullptr;
            PWSTR p = nullptr;
            if (SUCCEEDED(d->GetResult(&it))) {
                if (SUCCEEDED(it->GetDisplayName(SIGDN_FILESYSPATH, &p))) { r = p; CoTaskMemFree(p); }
                it->Release();
            }
        }
        d->Release();
    }
    return r;
}

static void PinAdd(const std::wstring& p);
// Adds a line to the hidden-from-search box unless it is already there
static void HideAdd(const std::wstring& p) {
    if (p.empty()) return;
    std::vector<WCHAR> buf(GetWindowTextLengthW(g_hideEdit) + 2);
    GetWindowTextW(g_hideEdit, buf.data(), (int)buf.size());
    std::wstring all = buf.data();
    if (StrStrIW((L"\r\n" + all + L"\r\n").c_str(), (L"\r\n" + p + L"\r\n").c_str())) return;
    if (!all.empty() && all.back() != L'\n') all += L"\r\n";
    SetWindowTextW(g_hideEdit, (all + p + L"\r\n").c_str());
    LayoutEdits();
    Dirty();
}

static void PaintCards(HDC dc);
static const int kThemePage = 19;
static void Paint(HDC dc, int W, int H) {
    auto fill = [&](RECT r, COLORREF c) { HBRUSH b = CreateSolidBrush(c); FillRect(dc, &r, b); DeleteObject(b); };
    auto glyph = [&](WCHAR g, RECT r, COLORREF c) { WCHAR t[2] = {g, 0}; Txt(dc, t, r, c, g_fontI, DT_CENTER); };
    fill({0, 0, W, H}, kBg);
    fill({0, 0, Sc(kSideW), H}, kNav);
    fill({Sc(kSideW), 0, Sc(kSideW) + 1, H}, kLine);
    // the sidebar: name and menu, search, then the pages
    if (g_logo) DrawIconEx(dc, Sc(14), Sc(13), g_logo, Sc(22), Sc(22), 0, nullptr, DI_NORMAL);
    Txt(dc, L"FrameShell", Dr(44, 0, kSideW - 44, kHeadH), kText, g_fontB, DT_CENTER);
    if (g_hoverBtn == 9) RR(dc, BtnMenu(), 8, kHover);
    glyph(0xE700, BtnMenu(), kText);
    {   // the search box: the edit sits inside it
        const bool foc = g_focusEdit == g_findEdit;
        RECT sb = FindBox();
        RRX(dc, sb, 9, foc || !g_find.empty() ? kPanel : kFind);
        if (foc) Ring(dc, sb);
        glyph(0xE721, Dr(20, 52, 40, 84), kDim);
        if (g_find.empty() && !foc) Txt(dc, L"Search   Ctrl+F", Dr(46, 52, 220, 84), kDim, g_font);
        if (!g_find.empty()) glyph(0xE711, Dr(202, 52, 226, 84), kDim);
    }
    for (int k = 0; k < kSectCount; k++) {
        const RECT r = NavRect(k);
        const bool sel = k == SectOf(g_page) && g_find.empty();
        if (sel) RR(dc, r, 8, kAction);
        else if (k == g_hoverNav) RR(dc, r, 8, kHover);
        const int top = kNavTop + k * kNavItem;
        const RECT ic = Dr(18, top + 5, 42, top + 29);
        RR(dc, ic, 7, kSects[k].col);
        glyph(kSects[k].glyph, ic, RGB(255, 255, 255));
        RECT t = r;
        t.left = Sc(52);
        Txt(dc, kSects[k].name, t, sel ? RGB(255, 255, 255) : kText, g_font);
    }
    Txt(dc, (std::wstring(kVerW) + L"  by Aurelia").c_str(), SiteLink(), g_hoverBtn == 4 ? kLink : kDim, g_fontS, DT_CENTER);
    // the header bar: page name, Save and apply, the window buttons
    int found = 0;
    for (auto& it : g_items) if (it.f >= 0) found++;
    WCHAR cnt[64];
    swprintf_s(cnt, found == 1 ? L"1 setting matches" : L"%d settings match", found);
    Txt(dc, g_find.empty() ? kSects[SectOf(g_page)].name : L"Search results", Dr(kL + 100, 0, kR - 100, kHeadH), kText, g_fontT, DT_CENTER);
    if (const Sect& s = kSects[SectOf(g_page)]; g_find.empty() && s.n > 1) {  // the tabs: one segmented control
        RECT all = TabRect(0, s.n);
        all.right = TabRect(s.n - 1, s.n).right;
        RRX(dc, all, 9, kFind);
        for (int i = 0; i < s.n; i++) {
            RECT r = TabRect(i, s.n);
            const bool on = s.page[i] == g_page;
            InflateRect(&r, -Sc(2), -Sc(2));
            if (on || s.page[i] == g_hoverTab) RRX(dc, r, 7, on ? (kBg == 0 ? kSel : kPanel) : kHover);
            Txt(dc, kTabName[s.page[i]], r, kText, on ? g_fontB : g_font, DT_CENTER);
        }
    }
    RRX(dc, BtnMin(), 20, g_hoverBtn == 8 ? kSel : kButton);
    RRX(dc, BtnClose(), 20, g_hoverBtn == 2 ? kSel : kButton);
    {   // drawn, not typed: the font's own signs sit off the middle at this size
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::Pen pen(Gdiplus::Color(255, GetRValue(kText), GetGValue(kText), GetBValue(kText)), Sc(3) / 2.f);
        const RECT a = BtnMin(), b = BtnClose();
        const float s = (float)Sc(4), ax = (a.left + a.right) / 2.f, ay = (a.top + a.bottom) / 2.f, bx = (b.left + b.right) / 2.f;
        g.DrawLine(&pen, ax - s, ay, ax + s, ay);
        g.DrawLine(&pen, bx - s, ay - s, bx + s, ay + s);
        g.DrawLine(&pen, bx - s, ay + s, bx + s, ay - s);
    }
    Txt(dc, g_find.empty() ? kPageDesc[g_page] : cnt, Dr(kL, 84, kR, 106), kDim, g_fontS, DT_CENTER);
    if (!g_find.empty() && !found) Txt(dc, L"No setting has that in its name. Try a shorter word.", Dr(kL, 130, kR, 160), kDim, g_font, DT_CENTER);
    auto box = [&](RECT r, HWND e) { RRX(dc, r, 12, kField); if (g_focusEdit == e) Ring(dc, r); };
    if (OnPage(kPinsPage)) box(Dr(kL, 116, kR, 530), g_pinsEdit);
    if (OnPage(kHidePage)) box(Dr(kL, 116, kR, 428), g_hideEdit);
    auto none = [&](HWND e, PCWSTR head, PCWSTR how, int mid) {
        if (!ListEmpty(e)) return;
        Txt(dc, head, Dr(kL, mid - 26, kR, mid), kText, g_fontB, DT_CENTER);
        Txt(dc, how, Dr(kL, mid + 2, kR, mid + 26), kDim, g_fontS, DT_CENTER);
    };
    if (OnPage(kPinsPage)) none(g_pinsEdit, L"Nothing pinned yet", L"Drag a program or shortcut here, or use the button below.", 323);
    if (OnPage(kHidePage)) none(g_hideEdit, L"Nothing hidden yet", L"Drag a file or folder here, or use the buttons below.", 272);
    HRGN view = CreateRectRgn(Sc(kSideW) + 1, Sc(kViewTop), W, H);  // scrolled items disappear under the header, not over it
    SelectClipRgn(dc, view);
    if (OnPage(kThemePage)) PaintCards(dc);
    for (size_t a = 0; a < g_items.size();) {  // each run of settings is one rounded card, with a hairline between the rows
        if (g_items[a].f < 0) { a++; continue; }
        size_t b = a;
        while (b + 1 < g_items.size() && g_items[b + 1].f >= 0 && g_items[a].kind != 5 && g_items[a].kind != 6 && g_items[b + 1].kind != 6) b++;  // the master switch and "More options" are cards of their own
        const RECT card = Dr(kL, g_items[a].y, kR, g_items[b].y + kRowH);
        RRX(dc, card, 12, kPanel);
        if (g_hoverRow >= (int)a && g_hoverRow <= (int)b) {  // the row under the pointer, square where it meets its neighbours
            RECT r = RowRect(g_items[g_hoverRow].y);
            RR(dc, r, 12, kCardHi);
            const int mid = (r.top + r.bottom) / 2;
            if (g_hoverRow > (int)a) fill({r.left, r.top, r.right, mid}, kCardHi);
            if (g_hoverRow < (int)b) fill({r.left, mid, r.right, r.bottom}, kCardHi);
        }
        for (size_t k = a; k < b; k++) { const int ly = Sc(g_items[k].y + kRowH); fill({card.left, ly, card.right, ly + 1}, kLine); }
        RRX(dc, card, 12, CLR_NONE, 255, kLine);
        a = b + 1;
    }
    for (int idx = 0; idx < (int)g_items.size(); idx++) {
        Item& it = g_items[idx];
        if (it.kind == 1) { Txt(dc, it.head, Dr(kL + 4, it.y, kR, it.y + 28), kText, g_fontB); continue; }
        if (it.kind == 2) { Txt(dc, it.head, Dr(kL + 18, it.y, kR, it.y + 22), kLink, g_fontS); continue; }
        if (it.kind == 3) {
            RRX(dc, Dr(kL + 20, it.y + 9, kL + 24, it.y + 13), 2, kAccent);
            RECT r = Dr(kL + 34, it.y, kL + 34 + kNewsW, it.y + it.h);
            SelectObject(dc, g_font); SetTextColor(dc, kText); SetBkMode(dc, TRANSPARENT);
            DrawTextW(dc, it.head, -1, &r, DT_LEFT | DT_WORDBREAK);
            continue;
        }
        if (it.kind == 6) {
            Txt(dc, L"More options", Dr(kL + 16, it.y, kR - 70, it.y + kRowH), kText, g_font);
            glyph(it.h ? 0xE70E : 0xE70D, Dr(kR - 46, it.y + 12, kR - 16, it.y + 34), kDim);
            continue;
        }
        if (it.kind == 5) {
            Txt(dc, g_fields[it.f].label, Dr(kL + 16, it.y, kR - 70, it.y + kRowH), kText, g_font);
            Switch(dc, Dr(kR - 54, it.y + 12, kR - 14, it.y + 34), !CombNow().empty());
            continue;
        }
        if (it.kind == 4) {
            const auto& [n, r] = g_lay[it.h];
            const bool on = LayOn(kLayNames[n]);
            glyph(0xE70E, LayUp(it.y), it.h || r ? kText : kOff);
            glyph(0xE70D, LayDown(it.y), it.h + 1 < (int)g_lay.size() || r < 2 ? kText : kOff);
            Txt(dc, kLayNames[n].label, Dr(kL + 82, it.y, kR - 270, it.y + kRowH), on ? kText : kDim, g_font);
            if (!it.h) {  // what each column is, once, above the list
                auto col = [&](PCWSTR t, int l, int r) { Txt(dc, t, Dr(l, it.y - 26, r, it.y - 2), kDim, g_fontS, DT_CENTER); };
                if (!CombNow().empty()) col(L"Combine", kR - 362, kR - 282);
                col(L"Visible", kR - 216, kR - 136);
                col(L"Side", kR - 130, kR - 14);
            }
            if (kLayNames[n].show) Switch(dc, LaySwitch(it.y), on);
            if (CanCombine(n) && !CombNow().empty()) Switch(dc, CombSwitch(it.y), CombHas(kLayNames[n].name));
            const RECT p = LayPlace(it.y);
            RRX(dc, p, 9, kButton);
            Txt(dc, r == 0 ? L"Left" : r == 1 ? L"Middle" : L"Right", RECT{p.left + Sc(14), p.top, p.right - Sc(26), p.bottom}, kText, g_font);
            glyph(0xE70D, RECT{p.right - Sc(28), p.top, p.right - Sc(6), p.bottom}, kDim);
            continue;
        }
        if (it.f < 0) {
            Txt(dc, Sentence(it.head).c_str(), Dr(kL + 2, it.y + 6, kR, it.y + 32), kText, g_fontB);
            continue;
        }
        Field& f = g_fields[it.f];
        bool hot = idx == g_hoverRow;
        RECT row = RowRect(it.y), c = CtlRect(f, it.y);
        PCWSTR lbl = f.label;
        int ind = 0;
        while (*lbl == L' ') { lbl++; ind++; }
        RECT lab = row;
        lab.left += Sc(16 + ind * 6);
        SIZE ls{};  // a drop-down has no box, so its value may use whatever the label leaves free
        SelectObject(dc, g_font);
        GetTextExtentPoint32W(dc, lbl, lstrlenW(lbl), &ls);
        lab.right = f.type == T_CMB ? lab.left + ls.cx + Sc(4) : c.left - Sc(12);
        const bool lock = Locked(f);
        Txt(dc, lbl, lab, lock ? kOff : kText, g_font);
        if (f.type == T_CHK) {
            const bool on = f.val == L"true";
            RRX(dc, c, 13, on ? kAccent : (hot ? kOffHi : kOff));
            const int d = c.bottom - c.top - Sc(6), x = on ? c.right - Sc(3) - d : c.left + Sc(3);
            RRX(dc, RECT{x, c.top + Sc(3), x + d, c.top + Sc(3) + d}, 20, RGB(255, 255, 255));
        } else if (f.type == T_CMB) {  // the value and an arrow, with no box: the whole row opens it
            RECT t = c, ar{c.right - Sc(20), c.top, c.right, c.bottom};
            t.left = lab.right + Sc(12);
            t.right -= Sc(28);
            Txt(dc, f.nopts ? f.opts[OptIndex(f)].label : f.val.c_str(), t, lock ? kOff : kDim, g_font, DT_RIGHT);
            glyph(0xE70D, ar, lock ? kOff : kText);
        } else if (f.type == T_NUM) {
            const bool act = g_dragField == it.f;
            const int v = std::clamp(_wtoi(f.val.c_str()), f.lo, f.hi), my = (c.top + c.bottom) / 2;
            RECT tr{c.left, my - Sc(2), c.right - Sc(54), my + Sc(2)};
            RRX(dc, tr, 2, kOff);
            const int kx = tr.left + (int)((tr.right - tr.left) * (v - f.lo) / (double)(f.hi - f.lo));
            if (kx > tr.left) RRX(dc, RECT{tr.left, tr.top, kx, tr.bottom}, 2, kAccent);
            const int kr = Sc(act ? 10 : 9);
            RRX(dc, RECT{kx - kr, my - kr, kx + kr, my + kr}, 20, RGB(255, 255, 255), 255, act || hot ? kAccent : kOffHi);
            WCHAR n[16];
            swprintf_s(n, L"%d", v);
            Txt(dc, n, RECT{c.right - Sc(50), c.top, Sc(kR - 14), c.bottom}, kDim, g_font, DT_RIGHT);
        } else if (f.type == T_BTN) {
            RRX(dc, c, 9, hot ? kSel : kButton);
            Txt(dc, f.val.c_str(), c, kText, g_fontB, DT_CENTER);
        } else {
            RRX(dc, c, 9, kField);
            if (g_focusEdit == f.edit) Ring(dc, c);
            if (f.type == T_CLR) RRX(dc, SwatchRect(it.y), 20, ParseHex(f.val), 255, kOffHi);
        }
    }
    SelectClipRgn(dc, nullptr);
    DeleteObject(view);
    if (g_maxScroll > 0) {  // a thin scroll bar on the right edge of the page
        int trackH = kViewBot - kViewTop - 8, thumbH = std::max(40, trackH * trackH / (trackH + g_maxScroll));
        int ty = kViewTop + 4 + (trackH - thumbH) * g_scroll / g_maxScroll;
        RRX(dc, Dr(kR + 12, ty, kR + 17, ty + thumbH), 3, kOffHi);
    }
    if (OnPage(kPinsPage)) {
        Txt(dc, L"One program per line. You can also drag programs or shortcuts here, or type a path.", Dr(kL, 540, kR, 564), kDim, g_fontS);
        RRX(dc, PinBtn(), 9, g_hoverBtn == 7 ? kSel : kButton);
        Txt(dc, L"Add a program...", PinBtn(), kText, g_fontB, DT_CENTER);
    }
    if (OnPage(kHidePage)) {
        RRX(dc, HideFolderBtn(), 9, g_hoverBtn == 5 ? kSel : kButton);
        Txt(dc, L"Add a folder...", HideFolderBtn(), kText, g_fontB, DT_CENTER);
        RRX(dc, HideFileBtn(), 9, g_hoverBtn == 6 ? kSel : kButton);
        Txt(dc, L"Add a file...", HideFileBtn(), kText, g_fontB, DT_CENTER);
        RECT r = Dr(kL, 484, kR, 580);
        SelectObject(dc, g_fontS); SetTextColor(dc, kDim); SetBkMode(dc, TRANSPARENT);
        DrawTextW(dc, L"One entry per line; drag files and folders onto this window too. Delete a line to show it again.\n"
                      L"A path hides that file or folder and everything in it. A plain name (like node_modules) hides every file or folder with that name.", -1, &r, DT_LEFT | DT_WORDBREAK);
    }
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
    g_last[SectOf(p)] = p;
    g_hoverCard = -1;
    if (!g_find.empty()) { g_find.clear(); SetWindowTextW(g_findEdit, L""); }
    g_hoverRow = -1;
    g_scroll = 0;
    BuildItems();
    LayoutEdits();
    InvalidateRect(g_setWin, nullptr, FALSE);
}

// The Font dropdown lists every installed font family; a value typed into the ini that is not installed (or is a list
// of fallbacks) is shown as its own first entry so nothing is lost.
static std::vector<std::wstring> g_fontNames;

static int CALLBACK FontEnum(const LOGFONTW* lf, const TEXTMETRICW*, DWORD, LPARAM lp) {
    if (lf->lfFaceName[0] != L'@') ((std::vector<std::wstring>*)lp)->push_back(lf->lfFaceName);
    return 1;
}

static void BuildFontOpts() {
    if (g_fontNames.empty()) {
        HDC dc = GetDC(nullptr);
        LOGFONTW lf{};
        lf.lfCharSet = DEFAULT_CHARSET;
        EnumFontFamiliesExW(dc, &lf, FontEnum, (LPARAM)&g_fontNames, 0);
        ReleaseDC(nullptr, dc);
        std::sort(g_fontNames.begin(), g_fontNames.end(), [](const std::wstring& a, const std::wstring& b) { return _wcsicmp(a.c_str(), b.c_str()) < 0; });
        g_fontNames.erase(std::unique(g_fontNames.begin(), g_fontNames.end()), g_fontNames.end());
    }
    static std::vector<std::wstring> keep[2];  // the Opt entries point into these
    static std::vector<Opt> opts[2];
    int n = 0;
    for (PCWSTR key : {L"fontName", L"widgetFont"}) {
        Field* ff = nullptr;
        for (auto& f : g_fields) if (wcscmp(f.key, key) == 0) ff = &f;
        if (!ff) continue;
        if (n == 0 && (ff->val.empty() || ff->val == L"SF Pro Display, Inter, Segoe UI")) ff->val = L"match";  // the old default
        keep[n] = g_fontNames;
        if (!ff->val.empty() && ff->val != L"match" && std::find(keep[n].begin(), keep[n].end(), ff->val) == keep[n].end()) keep[n].insert(keep[n].begin(), ff->val);
        opts[n].clear();
        opts[n].push_back(n ? Opt{L"", L"Same as the bar"} : Opt{L"match", L"Match the icons"});
        for (auto& s : keep[n]) opts[n].push_back({s.c_str(), s.c_str()});
        ff->opts = opts[n].data();
        ff->nopts = (int)opts[n].size();
        n++;
    }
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

// fsindex.exe sits next to this program; /install and /remove need administrator, which Windows asks for here
static void IndexHelper(PCWSTR arg) {
    WCHAR me[MAX_PATH];
    GetModuleFileNameW(nullptr, me, MAX_PATH);
    std::wstring exe = me;
    exe = exe.substr(0, exe.find_last_of(L'\\') + 1) + L"fsindex.exe";
    if (GetFileAttributesW(exe.c_str()) == INVALID_FILE_ATTRIBUTES) {  // an update from an older version does not bring it: fetch the one for this CPU from the latest release
#if defined(__aarch64__)
        PCWSTR cpu = L"arm64";
#elif defined(__x86_64__)
        PCWSTR cpu = L"x64";
#else
        PCWSTR cpu = L"x86";
#endif
        typedef HRESULT(WINAPI * Fn)(LPUNKNOWN, LPCWSTR, LPCWSTR, DWORD, LPVOID);
        HMODULE um = LoadLibraryW(L"urlmon.dll");
        Fn dl = um ? (Fn)GetProcAddress(um, "URLDownloadToFileW") : nullptr;
        std::wstring url = std::wstring(L"https://github.com/limat3/FrameShell/releases/latest/download/fsindex-") + cpu + L".exe";
        HCURSOR old = SetCursor(LoadCursorW(nullptr, IDC_WAIT));
        bool ok = dl && dl(nullptr, url.c_str(), exe.c_str(), 0, nullptr) == S_OK;
        SetCursor(old);
        if (!ok) { DeleteFileW(exe.c_str()); MessageBoxW(nullptr, L"fsindex.exe was not found next to FrameShell and could not be downloaded. Check the internet connection and try again.", L"FrameShell", MB_OK | MB_ICONWARNING); return; }
    }
    ShellExecuteW(nullptr, L"runas", exe.c_str(), arg, nullptr, SW_HIDE);
}

// Windows keeps the touchpad gesture settings in Explorer; it reads them again when Explorer starts. Windows restarts the shell by itself after it is ended.
static void RestartExplorer(HWND owner) {
    if (MessageBoxW(owner, L"Windows applies the touchpad gesture settings when Explorer starts.\n\nRestart Explorer now? Open File Explorer windows will close.",
                    L"Restart Explorer", MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;
    ShellExecuteW(nullptr, L"open", L"taskkill", L"/f /im explorer.exe", nullptr, SW_HIDE);
    // Windows does not always bring the shell back by itself: wait for the taskbar window to go and return, else start Explorer
    for (int i = 0; i < 20 && FindWindowW(L"Shell_TrayWnd", nullptr); i++) Sleep(150);
    for (int i = 0; i < 20 && !FindWindowW(L"Shell_TrayWnd", nullptr); i++) Sleep(150);
    if (!FindWindowW(L"Shell_TrayWnd", nullptr)) ShellExecuteW(nullptr, L"open", L"explorer.exe", nullptr, nullptr, SW_SHOWNORMAL);
}
// Asks the running sidebar to do something (restart, check for an update); starts it if it is not running.
// Opens snippets.txt in Notepad, first writing a short example when there is none yet
static void EditSnippets() {
    WCHAR p[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", p, MAX_PATH)) return;
    std::wstring dir = std::wstring(p) + L"\\FrameShell", path = dir + L"\\snippets.txt";
    CreateDirectoryW(dir.c_str(), nullptr);
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        const char* ex =
            "# Text snippets: type a key anywhere and FrameShell replaces it with its text.\r\n"
            "# One a line:  key = text      \\n starts a new line, \\t is a tab. Lines starting with # are ignored.\r\n"
            "# Start keys with ; so they never come up in normal typing. A change counts as soon as you save.\r\n"
            ";sig = Best regards,\\nYour name\r\n"
            ";mail = you@example.com\r\n"
            ";thx = Thank you for reaching out! I will get back to you shortly.\r\n";
        HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, 0, nullptr);
        if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, ex, (DWORD)strlen(ex), &w, nullptr); CloseHandle(h); }
    }
    ShellExecuteW(nullptr, L"open", L"notepad.exe", (L"\"" + path + L"\"").c_str(), nullptr, SW_SHOWNORMAL);
}

static std::wstring HeliumExe() {
    for (PCWSTR p : {L"%ProgramFiles%\\imput\\Helium\\Application\\chrome.exe", L"%LOCALAPPDATA%\\imput\\Helium\\Application\\chrome.exe"})
        if (WCHAR b[MAX_PATH]; ExpandEnvironmentStringsW(p, b, MAX_PATH) && GetFileAttributesW(b) != INVALID_FILE_ATTRIBUTES) return b;
    return L"";
}
static void CopyText(HWND owner, const std::wstring& s) {
    if (!OpenClipboard(owner)) return;
    EmptyClipboard();
    const size_t n = (s.size() + 1) * sizeof(WCHAR);
    if (HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, n)) {
        memcpy(GlobalLock(g), s.c_str(), n);
        GlobalUnlock(g);
        if (!SetClipboardData(CF_UNICODETEXT, g)) GlobalFree(g);
    }
    CloseClipboard();
}
#include "speedcraft.inc"
// SpeedCraft is carried inside settings.exe: its files are written out, then the browser loads that folder
static bool SpeedCraftWrite(const std::wstring& dir) {
    CreateDirectoryW(dir.substr(0, dir.find_last_of(L'\\')).c_str(), nullptr);
    CreateDirectoryW(dir.c_str(), nullptr);
    bool ok = true;
    for (const auto& f : kSpeedCraft) {
        const std::wstring path = dir + L"\\" + f.name;
        CreateDirectoryW(path.substr(0, path.find_last_of(L'\\')).c_str(), nullptr);
        HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
        DWORD n = 0;
        ok &= h != INVALID_HANDLE_VALUE && WriteFile(h, f.data, f.size, &n, nullptr) && n == f.size;
        if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    }
    return ok;
}
static void SpeedCraftSteps(HWND owner) {
    const std::wstring dir = ShimData(L"SpeedCraft");
    if (!SpeedCraftWrite(dir)) { MessageBoxW(owner, L"SpeedCraft's files could not be written. Close the browser and try again.", L"SpeedCraft", MB_OK | MB_ICONWARNING); return; }
    CopyText(owner, dir);
    MessageBoxW(owner, (L"1.  In your browser, open  edge://extensions  (Edge) or  chrome://extensions  (Chrome, Helium)\n2.  Turn on \"Developer mode\".\n3.  Click \"Load unpacked\", paste this folder (it is already copied) and choose it:\n\n" + dir).c_str(), L"Add SpeedCraft", MB_OK);
}

// The running sidebar writes the extension when the setting is saved; here only the steps, with the folder's path ready to paste
static void TabSteps(HWND owner, bool edge) {
    const std::wstring dir = ShimData(L"Helium tabs");
    if (GetFileAttributesW(dir.c_str()) == INVALID_FILE_ATTRIBUTES) {
        MessageBoxW(owner, L"First turn on \"Your browser's tabs on the bar\" and save, with FrameShell running. Then click here again.", L"Browser tabs", MB_OK | MB_ICONINFORMATION);
        return;
    }
    if (const std::wstring id = edge ? L"" FS_TAB_EDGE : L"" FS_TAB_CHROME; !id.empty()) {  // in the store: one click on Add there
        const std::wstring url = (edge ? L"https://microsoftedge.microsoft.com/addons/detail/" : L"https://chromewebstore.google.com/detail/") + id;
        std::wstring exe = L"msedge.exe";
        if (!edge) {
            exe = HeliumExe().empty() ? L"chrome.exe" : HeliumExe();
        }
        if ((INT_PTR)ShellExecuteW(owner, nullptr, exe.c_str(), url.c_str(), nullptr, SW_SHOWNORMAL) <= 32) ShellExecuteW(owner, nullptr, url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }
    CopyText(owner, dir);
    MessageBoxW(owner, ((edge ? L"1.  In Edge, open  edge://extensions\n2." : L"1.  In Helium (or Chrome), open  chrome://extensions\n2.") + std::wstring(L"  Turn on \"Developer mode\".\n3.  Click \"Load unpacked\", paste this folder (it is already copied) and choose it:\n\n") + dir +
                        L"\n\nThe tabs then appear beside the browser's icon.\n\n" + (edge ? L"" : L"To hide Helium's own tabs: Helium's settings, Appearance, turn on \"Frameless mode\" and turn off \"Always show the sidebar\".\n\n") +
                        L"The extension passes tab titles and icons to FrameShell on this PC, and nowhere else.").c_str(), L"Browser tabs", MB_OK);
}

static void TellSidebar(UINT msg) {
    HWND t = FindWindowExW(HWND_MESSAGE, nullptr, L"YasbSidebarTray", nullptr);
    if (t) PostMessageW(t, msg, 0, 0);
    else ShellExecuteW(nullptr, L"open", (ShimDir() + L"frameshell.exe").c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

static void ApplyLook() {
    for (auto& f : g_fields) if (!wcscmp(f.key, L"settingsDark")) SetLook(f.val == L"true");
    DarkFrame(g_setWin);
    for (HWND e : {g_pinsEdit, g_hideEdit}) SetWindowTheme(e, kBg == 0 ? L"DarkMode_Explorer" : L"Explorer", nullptr);  // their scroll bars
    RedrawWindow(g_setWin, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

static void FillSettings() {
    for (auto& f : g_fields) {
        if (f.type == T_BTN) continue;
        f.val = Unquote(ShimGet(f.key));
        if (!wcscmp(f.key, L"autostart")) f.val = AutostartOn() ? L"true" : L"false";
        else if (!wcscmp(f.key, L"overviewBackground") && f.val == L"acrylic") f.val = L"wallpaper";  // the live-desktop blur is gone
        else if (!wcscmp(f.key, L"iconStyle") && f.val == L"glyphbold") f.val = L"glyph";  // the heavy glyphs of older versions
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
    std::wstring hid = Unquote(ShimGet(L"searchHidden"));
    for (size_t p = 0; (p = hid.find(L'|', p)) != std::wstring::npos; p += 2) hid.replace(p, 1, L"\r\n");
    SetWindowTextW(g_hideEdit, hid.empty() ? L"" : (hid + L"\r\n").c_str());
    BuildFontOpts();
    ApplyLook();
    g_dirty = false;
}

// Export copies sidebar.ini (every setting, pinned apps and hidden list included) to a file the user picks; Import copies one back,
// reloads this window from it and tells the bar. The old file is kept as sidebar.ini.bak.
static void ExportImport(HWND owner, bool imp) {
    WCHAR f[MAX_PATH] = L"FrameShell-settings.ini";
    OPENFILENAMEW o = {sizeof o};
    o.hwndOwner = owner; o.lpstrFile = f; o.nMaxFile = MAX_PATH;
    o.lpstrFilter = L"FrameShell settings (*.ini)\0*.ini\0All files\0*.*\0";
    o.lpstrDefExt = L"ini";
    std::wstring ini = ShimIni();
    if (g_dirty) SaveSettings();
    if (!imp) {
        o.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
        if (!GetSaveFileNameW(&o)) return;
        if (CopyFileW(ini.c_str(), f, FALSE)) MessageBoxW(owner, L"Settings exported.", L"Export settings", MB_ICONINFORMATION);
        else MessageBoxW(owner, L"Could not write that file.", L"Export settings", MB_ICONERROR);
        return;
    }
    o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (!GetOpenFileNameW(&o)) return;
    WCHAR probe[8];
    if (!GetPrivateProfileSectionW(L"settings", probe, ARRAYSIZE(probe), f)) {
        MessageBoxW(owner, L"That file has no FrameShell settings in it.", L"Import settings", MB_ICONWARNING);
        return;
    }
    if (MessageBoxW(owner, L"Replace all your current settings with the ones in this file?\n\nYour current settings are kept as sidebar.ini.bak.", L"Import settings", MB_YESNO | MB_ICONQUESTION) != IDYES) return;
    CopyFileW(ini.c_str(), (ini + L".bak").c_str(), FALSE);
    if (!CopyFileW(f, ini.c_str(), FALSE)) { MessageBoxW(owner, L"Could not read that file.", L"Import settings", MB_ICONERROR); return; }
    FillSettings();
    BuildItems();  // the looks came with the file
    LayoutEdits();
    InvalidateRect(owner, nullptr, FALSE);
    HWND t = FindWindowExW(HWND_MESSAGE, nullptr, L"YasbSidebarTray", nullptr);
    if (t) PostMessageW(t, WM_APP + 21, 0, 0);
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
        // a choice made in a bar button's right-click menu (Hide this button, units, refresh) gives way to what is saved here, even when the value is the same
        WritePrivateProfileStringW(L"state", (std::wstring(L"ovr_") + f.key).c_str(), nullptr, ShimState().c_str());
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
    {   // the hidden list is one value, entries joined by |
        std::vector<WCHAR> hb(GetWindowTextLengthW(g_hideEdit) + 2);
        GetWindowTextW(g_hideEdit, hb.data(), (int)hb.size());
        std::wstring joined, ln;
        for (WCHAR c : std::wstring(hb.data()) + L"\n") {
            if (c != L'\n') { if (c != L'\r') ln += c; continue; }
            while (!ln.empty() && (ln.front() == L' ' || ln.front() == L'"')) ln.erase(ln.begin());
            while (!ln.empty() && (ln.back() == L' ' || ln.back() == L'"')) ln.pop_back();
            if (!ln.empty()) joined += (joined.empty() ? L"" : L"|") + ln;
            ln.clear();
        }
        WritePrivateProfileStringW(L"settings", L"searchHidden", joined.c_str(), ini.c_str());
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

// ---------------------------------------------------------------- the Themes page
// A look is the settings below written as key=value;... The ready-made ones start from kLookBase and name only what differs.
// Your own looks are kept in sidebar.ini under [looks], so exporting the settings takes them along.
static const WCHAR kLookBase[] =
    L"barSide=top;barStyle=solid;islandAccent=true;islandFloat=false;hyprApps=true;barWidth=30;frameWidth=8;cornerRadius=16;iconSize=20;buttonSize=26;iconStyle=macos;accentButtons=true;activityIsland=true;"
    L"theme=custom;backgroundColor=#1E1E2E;accentColor=#89B4FA;textColor=#FFFFFF;vividText=true;glassEffect=off;barOpacity=100;glassBlur=50;glassTint=45;glassEdge=40;"
    L"appsPos=start;qsPos=end;clockPos=end;widgetColors=wallpaper;fontName=match;widgetFont=";
struct Theme { PCWSTR name, about, set; };
static const Theme kThemes[] = {
    {L"LiMaT favorite", L"Full setup",  // the maker's own: also the buttons, positions, gestures, switcher and widget; nothing private, no files or folders
     L"theme=custom;backgroundColor=#1E1E22;accentColor=#E8E8EA;textColor=#FFFFFF;barSide=top;barWidth=28;otherScreens=true;otherStyle=same;otherDots=true;"
     L"otherApps=true;otherClock=true;frameWidth=7;cornerRadius=8;iconSize=18;iconStyle=macos;showCpu=false;showRam=false;showDisk=false;showTemp=true;"
     L"showWatt=true;hyprCpu=false;hyprRam=false;hyprBattery=false;hyprDisk=false;showNet=true;showWeather=false;dock=off;dockStyle=plank;dockSize=24;"
     L"dockSpacing=10;dockZoom=31;dockBounce=true;localSendButton=true;localSendStart=true;musicPlayer=true;quickLook=true;showDownloads=true;showShelf=true;"
     L"showLaunch=true;liveStyle=number;liveRate=1;netUnit=bytes;weatherUnit=c;gestOn=true;gestWin=true;gestSens=medium;g3Tap=middleclick;g3Left=switcher;"
     L"g3Right=switcher;g3Up=activities;g3Down=desktop;g4Tap=playpause;g4Left=meeting;g4Right=focus;g4Up=volup;g4Down=voldown;swAltTab=true;swStyle=spotlight;"
     L"swAltSame=true;swAltStyle=carousel;swSpeed=normal;swThumbs=true;swWins=all;autoHide=false;smartHide=false;hideOnDesktop=false;buttonSize=24;"
     L"barOpacity=100;fontName=match;hideTaskbar=true;showClock=true;clockPos=end;barStyle=solid;widgetOn=true;widgetStyle=bigclock;widgetSeconds=false;"
     L"widgetSong=false;widgetPins=true;widgetStatus=true;widgetWeather=true;widgetColors=wallpaper;widgetFont=;widgetOutline=true;visWidget=true;visGain=100;"
     L"showVisualizer=true;visColor=rainbow;showPrivacy=true;showNotices=true;islandAccent=true;islandFloat=false;hyprApps=true;appsPos=start;qsPos=end;"
     L"squeezeBar=false;meetingPos=center;searchButton=icon;clock24h=false;clockAmPm=false;clockSeconds=false;clockShowDay=true;clockShowDate=true;"
     L"clockDateFormat=dd_mm;showMedia=true;showCaffeine=false;showMic=true;showVolume=true;showBrightness=true;showBluetooth=false;showWifi=true;"
     L"showBattery=true;hotCornerTopLeft=activities;hotCornerTopRight=meetings;hotCornerBottomLeft=start;hotCornerBottomRight=desktop;hotCornerDelayMs=150;"
     L"barBlur=false;nameSpeed=medium;accentButtons=false;overviewBackground=wallpaper;windowFrame=true;wheelCycle=true;wheelSkipMinimized=false;wheelWrapAround=true;"
     L"wheelReverse=false;wheelBrowserTabs=true;wheelBrowsers=msedge.exe,firefox.exe,helium.exe;showTray=true;showPomodoro=false;showWallpaper=true;"
     L"showGaming=false;showWorkspaces=false;workspaceHotkey=false;gameAuto=true;gamePower=true;gameDnd=true;pomodoroWork=25;pomodoroBreak=5;"
     L"pomodoroDnd=false;showDoNotDisturb=false;showMeeting=false;meetingNotify=true;meetingLeadMin=10;soundTheme=soft;soundVolume=60;typeSound=true;"
     L"spotlightHotkey=true;activityIsland=true;activeCharge=true;activeDownload=true;activeCopy=true;activeMusic=true;activeTimer=true;wallpaperOn=true;"
     L"wallpaperMinutes=1440;wallpaperTransition=grow;wallpaperSpeed=medium;wallpaperShuffle=true;autoColors=true;vividText=true;glassEffect=clear;"
     L"glassBlur=50;glassTint=30;glassEdge=20;cursorTrail=true;trailStyle=neon;trailLength=medium;settingsDark=false;lowResource=false;showBuddy=true;"
     L"buddyStyle=orb;buddyEffect=next;"
     L"barLayout=workspaces:s,localsend:s,launch:s,search:s,apps:s,buddy:c,clock:c,meeting:c,privacy:c,media:c,visualizer:c,tray:e,net:e,wallpaper:e,temp:e,power:e,battery:e,gaming:e,pomodoro:e,dnd:e,caffeine:e,cpu:e,ram:e,disk:e,bluetooth:e,wifi:e,volume:e,mic:e,brightness:e,weather:e;"
     L"appClose=true;heliumTabs=true;"
     L"combine=wifi,volume,battery,meeting,caffeine,dnd,cpu,ram,disk,mic,brightness,weather,pomodoro,gaming,bluetooth"},
    {L"macOS", L"Thin clear glass", L"barWidth=28;frameWidth=0;cornerRadius=0;iconSize=18;buttonSize=24;accentButtons=false;backgroundColor=#1E1E22;accentColor=#E8E8EA;glassEffect=clear;glassTint=30;glassEdge=20"},
    {L"Ubuntu", L"Bar on the left, orange", L"barSide=left;barWidth=56;frameWidth=6;cornerRadius=14;iconSize=32;buttonSize=36;iconStyle=gnome;accentButtons=false;backgroundColor=#2C001E;accentColor=#E95420;widgetColors=accent"},
    {L"Hyprland", L"Glass, dots, gauges", L"barStyle=hyprland;iconSize=18;buttonSize=24;iconStyle=hyprland;accentButtons=false;backgroundColor=#11111B;accentColor=#33CCFF;glassEffect=liquid;clockPos=center"},
    {L"Arch", L"Dark blue islands", L"barStyle=islands;islandAccent=false;barWidth=32;frameWidth=6;cornerRadius=14;iconStyle=arch;accentButtons=false;backgroundColor=#0F1B2D;accentColor=#1793D1;clockPos=center;widgetColors=accent"},
    {L"Minimal", L"Very thin, no frame", L"barWidth=24;frameWidth=0;cornerRadius=0;iconSize=16;buttonSize=20;iconStyle=lucide;accentButtons=false;activityIsland=false;backgroundColor=#16171A;accentColor=#ABABAE;vividText=false;widgetColors=plain"},
    {L"AMOLED", L"Black and purple", L"barSide=bottom;barWidth=40;frameWidth=6;cornerRadius=18;iconSize=26;buttonSize=32;iconStyle=phosphor;backgroundColor=#000000;accentColor=#BF00FF;appsPos=center;widgetColors=accent"},
    {L"Pastel", L"Soft Material You islands", L"barSide=bottom;barStyle=islands;islandFloat=true;barWidth=58;frameWidth=10;cornerRadius=28;iconSize=30;buttonSize=36;iconStyle=material;backgroundColor=#F3EDF7;accentColor=#CDB9F5;textColor=#1D1B20;appsPos=center"},
    {L"Neon", L"Dark glass, bright glow", L"barSide=left;barWidth=52;frameWidth=4;cornerRadius=22;iconSize=28;buttonSize=34;iconStyle=phosphor;backgroundColor=#0A0A18;accentColor=#00F5D4;glassEffect=frosted;glassTint=75;glassEdge=80;widgetColors=accent"}};

typedef std::vector<std::pair<std::wstring, std::wstring>> Look;
static Look ParseLook(const std::wstring& t) {  // a later value replaces an earlier one; a name that is not a setting is left out
    Look o;
    for (size_t p = 0; p < t.size();) {
        size_t e = std::min(t.find(L';', p), t.size()), q = t.find(L'=', p);
        if (q < e) {
            const std::wstring k = t.substr(p, q - p), v = t.substr(q + 1, e - q - 1);
            auto it = std::find_if(o.begin(), o.end(), [&](auto& x) { return x.first == k; });
            if (it != o.end()) it->second = v;
            else if (FieldIdx(k.c_str()) >= 0) o.push_back({k, v});
        }
        p = e + 1;
    }
    return o;
}
static Look ThemeLook(int i) { return ParseLook(std::wstring(kLookBase) + L";" + kThemes[i].set); }
static std::wstring FieldNow(const Field& f) {  // what is typed or picked now, saved or not
    if (!f.edit) return f.val;
    WCHAR b[512];
    GetWindowTextW(f.edit, b, ARRAYSIZE(b));
    return b;
}
static std::wstring LookNow(const Look& l = ParseLook(kLookBase)) {  // the settings that l names, as they are now
    std::wstring o;
    for (auto& [k, v] : l) if (int f = FieldIdx(k.c_str()); f >= 0) o += (o.empty() ? L"" : L";") + k + L"=" + FieldNow(g_fields[f]);
    return o;
}
static bool IsNow(const Look& l) {
    for (auto& [k, v] : l) if (int f = FieldIdx(k.c_str()); f >= 0 && _wcsicmp(FieldNow(g_fields[f]).c_str(), v.c_str())) return false;
    return !l.empty();
}

static const int kMyLooks = 12, kCardW = 224, kCardH = 160, kPrevH = 126;
enum { C_THEME, C_MINE, C_BEFORE, C_ADD };
struct Card { int kind, idx, x, y; std::wstring name; Look look; bool now; };
static std::vector<Card> g_cards;
static void ScrollCards(int by) { for (auto& c : g_cards) c.y -= by; }
static std::wstring LookKey(int i) { return i < 0 ? L"before" : L"look" + std::to_wstring(i + 1); }
static Look LoadLook(int i) {
    WCHAR b[8192];
    GetPrivateProfileStringW(L"looks", LookKey(i).c_str(), L"", b, ARRAYSIZE(b), ShimIni().c_str());
    Look l = ParseLook(b);
    if (!l.empty() && std::none_of(l.begin(), l.end(), [](auto& x) { return x.first == L"islandFloat"; })) l.push_back({L"islandFloat", L"false"});  // saved before there was a choice
    return l;
}
static void StoreLook(int i, PCWSTR v) { WritePrivateProfileStringW(L"looks", LookKey(i).c_str(), v, ShimIni().c_str()); }
static RECT CardRect(const Card& c) { return Dr(c.x, c.y, c.x + kCardW, c.y + kCardH); }
static RECT CardX(const Card& c) { return Dr(c.x + kCardW - 32, c.y + 8, c.x + kCardW - 8, c.y + 32); }  // takes a look of your own away
static int CardAt(int x, int y) {
    if (OnPage(kThemePage) && y >= Sc(kViewTop)) for (int i = 0; i < (int)g_cards.size(); i++) if (In(CardRect(g_cards[i]), x, y)) return i;
    return -1;
}
static int LayoutCards(int y) {  // fills g_cards and the headings; returns where they end
    g_cards.clear();
    auto head = [&](PCWSTR t) { g_items.push_back({-1, t, y}); y += kHeadStep; };
    auto row = [&](std::vector<Card> v) {
        for (size_t i = 0; i < v.size(); i++) {
            v[i].x = kL + (int)(i % 3) * (kCardW + 14);
            v[i].y = y + (int)(i / 3) * (kCardH + 14);
            g_cards.push_back(v[i]);
        }
        y += ((int)v.size() + 2) / 3 * (kCardH + 14);
    };
    std::vector<Card> ready, mine;
    bool known = false;
    auto put = [&](std::vector<Card>& to, int kind, int idx, std::wstring name, Look l) { const bool now = IsNow(l); known |= now; to.push_back({kind, idx, 0, 0, name, l, now}); };
    for (int i = 0; i < (int)ARRAYSIZE(kThemes); i++) put(ready, C_THEME, i, kThemes[i].name, ThemeLook(i));
    if (Look l = LoadLook(-1); !l.empty()) put(mine, C_BEFORE, -1, L"The look you had before", l);
    int n = 0;
    for (int i = 0; i < kMyLooks; i++) if (Look l = LoadLook(i); !l.empty()) { put(mine, C_MINE, i, L"My look " + std::to_wstring(i + 1), l); n++; }
    if (n < kMyLooks) mine.push_back({C_ADD, 0, 0, 0, L"Save the look I have now", {}, false});
    for (auto* a : {&ready, &mine}) for (auto& c : *a) if (c.now) for (auto* b : {&ready, &mine}) for (auto& d : *b) if (d.look.size() < c.look.size()) d.now = false;  // a full setup outranks the plain look inside it
    head(L"READY-MADE");
    row(ready);
    y += 8;
    head(L"YOUR OWN");
    row(mine);
    return y;
}
static void UseLook(const Look& l) {
    bool known = false;  // a look that is kept nowhere is remembered, so there is always a way back
    for (auto& c : g_cards) known |= c.now;
    if (!known) StoreLook(-1, LookNow(l).c_str());
    else if (const Look plain = ParseLook(kLookBase); l.size() > plain.size() && std::none_of(g_cards.begin(), g_cards.end(), [&](auto& c) { return c.now && c.look.size() >= l.size(); })) {
        std::wstring b = LookNow(l);  // a full setup also changes what a plain look does not keep: remember those, and the look already kept
        const Look old = LoadLook(-1);
        for (auto& [k, v] : old) if (std::any_of(plain.begin(), plain.end(), [&](auto& x) { return x.first == k; })) b += L";" + k + L"=" + v;
        StoreLook(-1, b.c_str());
    }
    for (auto& [k, v] : l) if (int f = FieldIdx(k.c_str()); f >= 0) {
        g_fields[f].val = v;
        if (g_fields[f].edit) SetWindowTextW(g_fields[f].edit, v.c_str());
    }
    SaveSettings();
    BuildItems();
    ApplyLook();  // a full setup can switch dark mode
}
static void CardClick(int i, int x, int y) {
    const Card c = g_cards[i];
    if (c.kind == C_ADD) {
        for (int k = 0; k < kMyLooks; k++) if (LoadLook(k).empty()) { StoreLook(k, LookNow().c_str()); break; }
        BuildItems();
    } else if (c.kind == C_MINE && In(CardX(c), x, y)) {
        if (MessageBoxW(g_setWin, (L"Remove \"" + c.name + L"\"? This cannot be undone.").c_str(), L"FrameShell settings", MB_YESNO | MB_ICONQUESTION) != IDYES) return;
        StoreLook(c.idx, nullptr);
        BuildItems();
    } else if (!c.now) UseLook(c.look);
    InvalidateRect(g_setWin, nullptr, FALSE);
}

// A little desktop in that look: its bar on its side, the frame, the corners, the colours and the widget
static void DrawPreview(HDC dc, RECT box, const Look& l) {
    using namespace Gdiplus;
    auto get = [&](PCWSTR k) -> std::wstring { for (auto& [a, b] : l) if (a == k) return b; return L""; };
    auto num = [&](PCWSTR k) { return (float)_wtoi(get(k).c_str()); };
    auto col = [](COLORREF c, int a = 255) { return Color((BYTE)a, GetRValue(c), GetGValue(c), GetBValue(c)); };
    const COLORREF bgc = ParseHex(get(L"backgroundColor")), acc = ParseHex(get(L"accentColor"));
    const std::wstring side = get(L"barSide"), style = get(L"barStyle");
    const float u = Sc(100) / 100.f, X = (float)box.left, Y = (float)box.top, W = (float)(box.right - box.left), H = (float)(box.bottom - box.top);
    float B = std::clamp(num(L"barWidth") * .55f, 15.f, 30.f) * u, shift = 0;  // larger than life: it is what tells the looks apart
    const float F = num(L"frameWidth") * .35f * u, R = num(L"cornerRadius") * .4f * u;
    const bool hz = side == L"top" || side == L"bottom", far_ = side == L"right" || side == L"bottom", isl = style == L"islands", hy = style == L"hyprland", flt = isl && F > 0 && get(L"islandFloat") == L"true", glass = get(L"glassEffect") != L"off";
    Graphics g(dc);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    auto rounded = [](GraphicsPath& p, float x, float y, float w, float h, float r) {
        const float d = std::max(.1f, std::min(r * 2, std::min(w, h)));
        p.AddArc(x, y, d, d, 180, 90); p.AddArc(x + w - d, y, d, d, 270, 90); p.AddArc(x + w - d, y + h - d, d, d, 0, 90); p.AddArc(x, y + h - d, d, d, 90, 90);
        p.CloseFigure();
    };
    // everything is drawn into a picture first, so its own corners come out smooth
    // and is kept: a hover repaints the page, not the previews
    static std::map<std::wstring, std::unique_ptr<Bitmap>> made;
    const std::wstring wg = FieldNow(g_fields[FieldIdx(L"widgetStyle")]);  // the clock style picked for it: no look changes that
    std::wstring key = wg;
    for (auto& [k, v] : l) key += v + L";";
    if (made.size() > 60) made.clear();
    auto& pic = made[key];
    if (!pic) {
        pic = std::make_unique<Bitmap>((INT)W, (INT)H, PixelFormat32bppPARGB);
        Graphics q(pic.get());
        q.SetSmoothingMode(SmoothingModeAntiAlias);
        LinearGradientBrush sky(PointF(0, 0), PointF(W, H), Color(255, 74, 92, 142), Color(255, 226, 148, 128));
        q.FillRectangle(&sky, 0.f, 0.f, W, H);
        SolidBrush hill(Color(90, 40, 40, 80));
        q.FillEllipse(&hill, -W * .2f, H * .62f, W * .9f, H * .9f);
        q.FillEllipse(&hill, W * .35f, H * .72f, W, H * .8f);
        const float along = hz ? W : H, across = hz ? H : W;
        auto rc = [&](float a, float c, float la, float lc) { c += shift; if (far_) c = across - c - lc; return hz ? RectF(a, c, la, lc) : RectF(c, a, lc, la); };  // along the bar, across from its edge
        auto blob = [&](RectF r, const Color& c, float rad) { GraphicsPath p; rounded(p, r.X, r.Y, r.Width, r.Height, rad); SolidBrush b(c); q.FillPath(&b, &p); };
        {   // the frame and a full bar: all of the screen but the opening in the middle
            const float edge = flt ? F : isl ? 0 : B;
            GraphicsPath p(FillModeAlternate);
            p.AddRectangle(RectF(-1, -1, W + 2, H + 2));
            const RectF in = rc(F, edge, along - 2 * F, across - edge - F);
            rounded(p, in.X, in.Y, in.Width, in.Height, R);
            SolidBrush b(col(bgc, glass ? 135 : 255));
            q.FillPath(&b, &p);
        }
        if (flt) { shift = F + 1.5f * u; B -= F + 3 * u; }  // the islands, between the frame and the windows
        const bool fill = isl && get(L"islandAccent") == L"true";
        const COLORREF on = fill ? acc : bgc;
        const bool light = !glass && GetRValue(on) * 299 + GetGValue(on) * 587 + GetBValue(on) * 114 > 140000;
        const Color ink = light ? Color(230, 25, 25, 32) : Color(235, 255, 255, 255), hot = fill ? ink : col(acc);
        const float s = std::min(B * .5f, along * (hz ? .042f : .058f)), c0 = (B - s) / 2, gap = s * .5f, pad = std::max(F, 3 * u) + (flt ? 6 : 3) * u;
        const int n = hz ? 4 : 3;  // a bar on the side is shorter
        const float lA = s * n + gap * (n - 1), lQ = s * .8f * n + gap * (n - 1), lC = hz ? 24 * u : 15 * u, lD = hy ? s * 3 : 0;
        auto place = [&](const std::wstring& p, float len, float before, float after) { return p == L"center" ? (along - len) / 2 : p == L"end" ? along - pad - after - len : pad + before; };
        const std::wstring aP = get(L"appsPos"), qP = get(L"qsPos"), cP = get(L"clockPos");
        const float c = place(cP, lC, 0, 0), qx = place(qP, lQ, cP == L"start" ? lC + gap * 2 : 0, cP == L"end" ? lC + gap * 2 : 0), ax = place(aP, lA, lD + (cP == L"start" ? lC + gap * 2 : 0), 0);
        if (isl) {
            auto cap = [&](float a, float len) { blob(rc(a - 4 * u, 0, len + 8 * u, B), col(on, glass ? 150 : 255), B * (flt ? .5f : .4f)); };
            cap(ax, lA);
            if (qP == cP) cap(std::min(c, qx), lC + lQ + gap * 2); else { cap(c, lC); cap(qx, lQ); }
        }
        if (hy) for (int i = 0; i < 3; i++) blob(rc(pad + i * s * .85f, (B - s * .5f) / 2, s * .5f, s * .5f), i ? Color(130, 255, 255, 255) : hot, s);
        static const COLORREF apps[] = {RGB(255, 189, 68), RGB(76, 175, 230), RGB(120, 200, 120), RGB(240, 110, 120)};
        for (int i = 0; i < n; i++) {
            const float a = ax + i * (s + gap);
            if (i == 1) blob(rc(a - gap * .45f, c0 - gap * .45f, s + gap * .9f, s + gap * .9f), Color(120, hot.GetR(), hot.GetG(), hot.GetB()), s * .35f);
            blob(rc(a, c0, s, s), col(apps[i]), s * .28f);
        }
        const bool acb = get(L"accentButtons") == L"true" && !hy;
        for (int i = 0; i < n; i++) {
            const float d = s * .8f, a = qx + i * (d + gap);
            if (hy) { Pen p(i == 2 ? hot : ink, 1.2f * u); q.DrawEllipse(&p, rc(a, (B - d) / 2, d, d)); }
            else blob(rc(a, (B - d) / 2, d, d), acb && i < 2 ? hot : ink, d);
        }
        for (int i = 0; i < 2; i++) if (hz) blob(rc(c + i * lC * .55f, (B - 2.6f * u) / 2, lC * .42f, 2.6f * u), ink, 2 * u); else blob(rc(c + i * lC * .45f, B * .25f, 2.6f * u, B * .5f), ink, 2 * u);
        // the desktop widget
        const Color wc = get(L"widgetColors") == L"accent" ? col(acc) : Color(235, 255, 255, 255);
        const float mx = W / 2 + (hz ? 0 : far_ ? -B / 2 : B / 2), my = H / 2 + (hz ? far_ ? -B / 2 : B / 2 : 0);
        if (wg == L"disc") {
            Pen p(wc, 3 * u), thin(Color(110, wc.GetR(), wc.GetG(), wc.GetB()), 1.4f * u);
            q.DrawArc(&p, mx - 19 * u, my - 19 * u, 38 * u, 38 * u, -90, 250);
            q.DrawEllipse(&thin, mx - 24 * u, my - 24 * u, 48 * u, 48 * u);
        } else if (wg == L"card") blob(RectF(mx - 34 * u, my - 19 * u, 68 * u, 38 * u), Color(80, 255, 255, 255), 8 * u);
        if (wg != L"disc") { blob(RectF(mx - 22 * u, my - 9 * u, 44 * u, 9 * u), wc, 3 * u); blob(RectF(mx - 14 * u, my + 5 * u, 28 * u, 3.4f * u), Color(190, wc.GetR(), wc.GetG(), wc.GetB()), 2 * u); }
        else blob(RectF(mx - 9 * u, my - 3 * u, 18 * u, 6 * u), wc, 2 * u);
    }
    TextureBrush t(pic.get());
    t.TranslateTransform(X, Y);
    GraphicsPath out;
    rounded(out, X, Y, W, H, 8 * u);
    g.FillPath(&t, &out);
}
static void PaintCards(HDC dc) {
    for (int i = 0; i < (int)g_cards.size(); i++) {
        const Card& c = g_cards[i];
        const RECT r = CardRect(c);
        if (r.bottom < Sc(kViewTop) || r.top > Sc(kWinH)) continue;
        const bool hot = i == g_hoverCard;
        RRX(dc, r, 12, hot ? kCardHi : kPanel, 255, kLine);
        if (c.now) Ring(dc, r);
        const RECT p = Dr(c.x + 6, c.y + 6, c.x + kCardW - 6, c.y + kPrevH);
        if (c.kind == C_ADD) {
            RRX(dc, p, 8, kField);
            Txt(dc, L"\xE710", p, kDim, g_fontI, DT_CENTER);
        } else DrawPreview(dc, p, c.look);
        PCWSTR sub = c.kind == C_THEME ? kThemes[c.idx].about : L"";
        SIZE n{};
        SelectObject(dc, g_fontB);
        GetTextExtentPoint32W(dc, c.name.c_str(), (int)c.name.size(), &n);
        RECT t = Dr(c.x + 12, c.y + kPrevH + 2, c.x + kCardW - 10, c.y + kCardH - 2);
        Txt(dc, c.name.c_str(), t, kText, g_fontB);
        t.left += n.cx + Sc(10);
        if (*sub) Txt(dc, sub, t, kDim, g_fontS, DT_RIGHT);
        if (c.now) {
            const RECT k = Dr(c.x + kCardW - 34, c.y + 12, c.x + kCardW - 12, c.y + 34);
            RRX(dc, k, 20, kAction);
            Txt(dc, L"\xE73E", k, RGB(255, 255, 255), g_fontI, DT_CENTER);
        } else if (hot && c.kind == C_MINE) {
            RRX(dc, CardX(c), 20, kPanel, 255, kLine);
            Txt(dc, L"\xE711", CardX(c), kText, g_fontI, DT_CENTER);
        }
    }
}

// ---- the dropdown list
static void PickOpt(Field& f, int i) {
    f.val = f.opts[i].val;
    Dirty();
    if (wcscmp(f.key, L"iconStyle")) return;
    // an icon style brings its own font, and the accent rounds only where they belong to it; both can be changed again before saving
    g_fields[FieldIdx(L"fontName")].val = L"match";
    g_fields[FieldIdx(L"widgetFont")].val = L"";
    g_fields[FieldIdx(L"accentButtons")].val = f.val == L"phosphor" || f.val == L"material" || f.val == L"glyph" ? L"true" : L"false";
}
static int g_dropTop;  // first visible entry of a long list
static int kDropMax = 12;  // rows shown; shrinks when the screen is short
static LRESULT CALLBACK DropProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    Field& f = g_fields[g_dropField];
    switch (m) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            HBRUSH b = CreateSolidBrush(kPanel);
            FillRect(dc, &rc, b);
            DeleteObject(b);
            for (int k = 0; k < std::min(f.nopts, kDropMax); k++) {
                int i = g_dropTop + k;
                RECT r{Sc(4), Sc(4) + k * Sc(30), rc.right - Sc(4), Sc(4) + (k + 1) * Sc(30)};
                if (i == g_dropHover) RR(dc, r, 8, kButton);
                RECT t = r;
                t.left += Sc(10);
                t.right -= Sc(30);
                Txt(dc, f.opts[i].label, t, kText, g_font);
                if (f.val == f.opts[i].val) Txt(dc, L"\xE73E", RECT{r.right - Sc(30), r.top, r.right, r.bottom}, kLink, g_fontI, DT_CENTER);  // a tick on the current one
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
            if (i >= 0 && i < f.nopts) PickOpt(f, i);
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
    POINT p{c.left, c.bottom + Sc(4)}, pt{c.left, c.top - Sc(4)};
    ClientToScreen(g_setWin, &p);
    ClientToScreen(g_setWin, &pt);
    MONITORINFO mi{sizeof mi};
    GetMonitorInfoW(MonitorFromWindow(g_setWin, MONITOR_DEFAULTTONEAREST), &mi);
    int w = c.right - c.left, row30 = Sc(30);
    int below = mi.rcWork.bottom - p.y - Sc(8), above = pt.y - mi.rcWork.top - Sc(8);
    bool up = below < std::min(f.nopts, 12) * row30 + Sc(8) && above > below;  // open upward when it does not fit below
    kDropMax = std::clamp(((up ? above : below) - Sc(8)) / row30, 3, 12);
    int h = std::min(f.nopts, kDropMax) * row30 + Sc(8);
    if (up) p.y = pt.y - h;
    g_dropTop = std::clamp(g_dropHover - kDropMax / 2, 0, std::max(0, f.nopts - kDropMax));
    g_drop = CreateWindowExW(WS_EX_TOOLWINDOW, L"YasbDrop", L"", WS_POPUP | WS_BORDER, p.x, p.y, w, h, g_setWin, nullptr,
                             GetModuleHandle(nullptr), nullptr);
    const int round = 2;
    DwmSetWindowAttribute(g_drop, 33, &round, sizeof(round));
    DarkFrame(g_drop);
    ShowWindow(g_drop, SW_SHOW);
    SetFocus(g_drop);
}

static void SetNum(Field& f, int x, int row) {
    RECT c = CtlRect(f, row);
    int l = c.left, r = c.right - Sc(54);
    int v = f.lo + (int)((x - l) * (double)(f.hi - f.lo) / (r - l) + 0.5);
    f.val = std::to_wstring(std::clamp(v, f.lo, f.hi));
    Dirty();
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
// Adds a program to the pinned box unless it is already there; a shortcut gives its program
static void PinAdd(const std::wstring& p) {
    const std::wstring exe = !_wcsicmp(PathFindExtensionW(p.c_str()), L".lnk") ? LnkTarget(p.c_str()) : p;
    if (exe.size() < 5 || _wcsicmp(exe.c_str() + exe.size() - 4, L".exe")) return;
    std::vector<WCHAR> buf(GetWindowTextLengthW(g_pinsEdit) + 2);
    GetWindowTextW(g_pinsEdit, buf.data(), (int)buf.size());
    std::wstring all = buf.data();
    if (StrStrIW((L"\r\n" + all + L"\r\n").c_str(), (L"\r\n" + exe + L"\r\n").c_str())) return;
    if (!all.empty() && all.back() != L'\n') all += L"\r\n";
    SetWindowTextW(g_pinsEdit, (all + exe + L"\r\n").c_str());
    LayoutEdits();
    Dirty();
}
static void DropPins(HDROP d) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (OnPage(kHidePage)) {  // on the hidden-from-search page everything dropped is added as it is
        for (UINT i = 0, n = DragQueryFileW(d, 0xFFFFFFFF, nullptr, 0); i < n; i++) {
            WCHAR p[MAX_PATH];
            if (DragQueryFileW(d, i, p, ARRAYSIZE(p))) HideAdd(p);
        }
        DragFinish(d);
        return;
    }
    UINT n = DragQueryFileW(d, 0xFFFFFFFF, nullptr, 0);
    for (UINT i = 0; i < n; i++) {
        WCHAR p[MAX_PATH];
        if (!DragQueryFileW(d, i, p, ARRAYSIZE(p))) continue;
        PinAdd(p);
    }
    DragFinish(d);
    SetPage(kPinsPage);
}

// The system colour dialog for a colour field; the hex box follows.
static void PickColour(Field& f) {
    static COLORREF custom[16];
    CHOOSECOLORW cc{sizeof(cc)};
    cc.hwndOwner = g_setWin;
    cc.rgbResult = ParseHex(f.val);
    cc.lpCustColors = custom;
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (!ChooseColorW(&cc)) return;
    WCHAR b[16];
    swprintf_s(b, L"#%02X%02X%02X", GetRValue(cc.rgbResult), GetGValue(cc.rgbResult), GetBValue(cc.rgbResult));
    f.val = b;
    if (f.edit) SetWindowTextW(f.edit, b);
    Dirty();
}

static void CloseWin(HWND h) {
    if (g_dirty) SaveSettings();  // the last change, if it has not been applied yet
    DestroyWindow(h);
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
        case WM_TIMER:
            if (w != 7 || g_dragField >= 0) return 0;  // wait until the slider is let go
            KillTimer(h, 7);
            if (g_dirty) SaveSettings();
            return 0;
        case WM_NCCALCSIZE: return 0;  // no Windows title bar: the header bar is ours
        case WM_NCHITTEST: {
            POINT p{x, y};
            ScreenToClient(h, &p);
            for (RECT b : {BtnMenu(), BtnMin(), BtnClose()}) if (In(b, p.x, p.y)) return HTCLIENT;
            return p.y < Sc(kHeadH) ? HTCAPTION : HTCLIENT;  // drag it by the header
        }
        case WM_CTLCOLOREDIT: {
            const COLORREF c = (HWND)l == g_findEdit ? kPanel : kField;
            SetTextColor((HDC)w, kText);
            SetBkColor((HDC)w, c);
            SetDCBrushColor((HDC)w, c);
            return (LRESULT)GetStockObject(DC_BRUSH);
        }
        case WM_COMMAND:
            if (HIWORD(w) == EN_SETFOCUS || HIWORD(w) == EN_KILLFOCUS) {  // the card around an edit shows the focus ring
                g_focusEdit = HIWORD(w) == EN_SETFOCUS ? (HWND)l : nullptr;
                ShowWindow(g_findEdit, g_find.empty() && g_focusEdit != g_findEdit ? SW_HIDE : SW_SHOW);
                if ((HWND)l == g_pinsEdit || (HWND)l == g_hideEdit) LayoutEdits();
                InvalidateRect(h, nullptr, FALSE);
            } else if (HIWORD(w) == EN_CHANGE && (HWND)l == g_findEdit) {  // typing in the search box changes the view, not a setting
                WCHAR q[128];
                GetWindowTextW(g_findEdit, q, ARRAYSIZE(q));
                g_find = q;
                g_scroll = 0;
                g_hoverRow = -1;
                BuildItems();
                LayoutEdits();
                InvalidateRect(h, nullptr, FALSE);
            } else if (HIWORD(w) == EN_CHANGE) {
                Dirty(900);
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
            if (const int t = TabAt(x, y); t != g_hoverTab) { g_hoverTab = t; InvalidateRect(h, nullptr, FALSE); }
            nav = NavAt(x, y);
            for (int i = 0; i < (int)g_items.size(); i++) if (g_items[i].f >= 0 && y >= Sc(kViewTop) && In(RowRect(g_items[i].y), x, y)) row = i;
            if (In(BtnClose(), x, y)) btn = 2;
            else if (In(BtnMin(), x, y)) btn = 8;
            else if (In(BtnMenu(), x, y)) btn = 9;
            else if (In(SiteLink(), x, y)) btn = 4;
            if (const int card = CardAt(x, y); card != g_hoverCard) {
                g_hoverCard = card;
                TRACKMOUSEEVENT tm{sizeof(tm), TME_LEAVE, h, 0};
                TrackMouseEvent(&tm);
                InvalidateRect(h, nullptr, FALSE);
            }
            if (OnPage(kPinsPage) && In(PinBtn(), x, y)) btn = 7;
            if (OnPage(kHidePage) && In(HideFolderBtn(), x, y)) btn = 5;
            else if (OnPage(kHidePage) && In(HideFileBtn(), x, y)) btn = 6;
            if (g_dragField >= 0) {
                for (auto& it : g_items) if (it.f == g_dragField) SetNum(g_fields[g_dragField], x, it.y);
                InvalidateRect(h, nullptr, FALSE);
            } else if (nav != g_hoverNav || row != g_hoverRow || btn != g_hoverBtn) {
                g_hoverNav = nav; g_hoverRow = row; g_hoverBtn = btn;
                TRACKMOUSEEVENT tm{sizeof(tm), TME_LEAVE, h, 0};
                TrackMouseEvent(&tm);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_hoverNav = g_hoverRow = g_hoverCard = g_hoverTab = -1; g_hoverBtn = 0;
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_LBUTTONDOWN: {
            SetFocus(h);  // takes the focus (and its ring) off any edit
            if (!g_find.empty() && In(Dr(200, 52, 228, 84), x, y)) { SetWindowTextW(g_findEdit, L""); return 0; }  // the cross in the search box
            if (In(FindBox(), x, y)) { ShowWindow(g_findEdit, SW_SHOW); SetFocus(g_findEdit); return 0; }
            if (const int k = NavAt(x, y); k >= 0) { SetPage(g_last[k]); return 0; }
            if (const int pg = TabAt(x, y); pg >= 0) { SetPage(pg); return 0; }
            if (In(BtnMin(), x, y)) { ShowWindow(h, SW_MINIMIZE); return 0; }
            if (In(BtnMenu(), x, y)) {
                const RECT b = BtnMenu();
                POINT p{b.left, b.bottom + Sc(4)};
                ClientToScreen(h, &p);
                HMENU pm = CreatePopupMenu();
                AppendMenuW(pm, MF_STRING, 4, L"Restart FrameShell");
                AppendMenuW(pm, MF_STRING, 1, L"Quit FrameShell");
                AppendMenuW(pm, MF_STRING, 2, L"Uninstall FrameShell...");
                AppendMenuW(pm, MF_SEPARATOR, 0, nullptr);
                AppendMenuW(pm, MF_STRING, 3, L"Aurelia Business Solutions website");
                const int id = TrackPopupMenu(pm, TPM_RETURNCMD | TPM_NONOTIFY, p.x, p.y, 0, h, nullptr);
                DestroyMenu(pm);
                if (id == 1) {  // quit the bar itself, then this window
                    HWND t = FindWindowExW(HWND_MESSAGE, nullptr, L"YasbSidebarTray", nullptr);
                    if (t) PostMessageW(t, WM_APP + 26, 0, 0);
                    CloseWin(h);
                } else if (id == 4) TellSidebar(WM_APP + 23);
                else if (id == 2) Uninstall(h);
                else if (id == 3) ShellExecuteW(nullptr, L"open", kSiteUrl, nullptr, nullptr, SW_SHOWNORMAL);
                return 0;
            }
            if (In(SiteLink(), x, y)) { ShellExecuteW(nullptr, L"open", kSiteUrl, nullptr, nullptr, SW_SHOWNORMAL); return 0; }
            if (In(BtnClose(), x, y)) { CloseWin(h); return 0; }
            if (OnPage(kPinsPage) && In(PinBtn(), x, y)) { PinAdd(PickPath(h, false)); InvalidateRect(h, nullptr, FALSE); return 0; }
            for (auto [e, on, box] : {std::tuple(g_pinsEdit, OnPage(kPinsPage), Dr(kL, 116, kR, 530)), std::tuple(g_hideEdit, OnPage(kHidePage), Dr(kL, 116, kR, 428))})
                if (on && ListEmpty(e) && In(box, x, y)) { ShowWindow(e, SW_SHOW); SetFocus(e); return 0; }  // a click on the note: type
            if (OnPage(kHidePage) && In(HideFolderBtn(), x, y)) { HideAdd(PickPath(h, true)); InvalidateRect(h, nullptr, FALSE); return 0; }
            if (OnPage(kHidePage) && In(HideFileBtn(), x, y)) { HideAdd(PickPath(h, false)); InvalidateRect(h, nullptr, FALSE); return 0; }
            if (const int card = CardAt(x, y); card >= 0) { CardClick(card, x, y); return 0; }
            for (auto& it : g_items) {
                if (it.f < 0 || y < Sc(kViewTop) || !In(RowRect(it.y), x, y)) continue;
                Field& f = g_fields[it.f];
                if (it.kind == 6) {
                    g_more[g_page] = !g_more[g_page];
                    BuildItems();
                    LayoutEdits();
                    InvalidateRect(h, nullptr, FALSE);
                    return 0;
                }
                if (it.kind == 5) {
                    CombSave(CombNow().empty() ? std::vector<std::wstring>{L"wifi", L"volume", L"battery"} : std::vector<std::wstring>{});
                    InvalidateRect(h, nullptr, FALSE);
                    return 0;
                }
                if (it.kind == 4) {  // a row of the Positions list
                    const int row = it.h, n = g_lay[row].first;
                    if (In(LayUp(it.y), x, y)) { LayMove(row, -1); SaveLay(); }
                    else if (In(LayDown(it.y), x, y)) { LayMove(row, 1); SaveLay(); }
                    else if (kLayNames[n].show && In(LaySwitch(it.y), x, y)) { LayShow(kLayNames[n]); SaveLay(); }
                    else if (CanCombine(n) && !CombNow().empty() && In(CombSwitch(it.y), x, y)) CombFlip(kLayNames[n].name);
                    else if (In(LayPlace(it.y), x, y)) {
                        const RECT b = LayPlace(it.y);
                        POINT p{b.left, b.bottom + Sc(4)};
                        ClientToScreen(h, &p);
                        HMENU pm = CreatePopupMenu();
                        for (int i = 0; i < 3; i++) AppendMenuW(pm, MF_STRING | (g_lay[row].second == i ? MF_CHECKED : 0), i + 1, i == 0 ? L"Left (top)" : i == 1 ? L"Middle (centre)" : L"Right (bottom)");
                        const int id = TrackPopupMenu(pm, TPM_RETURNCMD | TPM_NONOTIFY, p.x, p.y, 0, h, nullptr);
                        DestroyMenu(pm);
                        if (!id || id - 1 == g_lay[row].second) return 0;
                        g_lay[row].second = id - 1;
                        SaveLay();
                    } else return 0;
                    BuildItems();  // the list is kept in bar order
                    InvalidateRect(h, nullptr, FALSE);
                    return 0;
                }
                if (f.type == T_CHK) {
                    f.val = f.val == L"true" ? L"false" : L"true";
                    if (!wcscmp(f.key, L"settingsDark")) {  // seen and kept at once: the bar has nothing to reload for it
                        WritePrivateProfileStringW(L"settings", f.key, f.val.c_str(), ShimIni().c_str());
                        ApplyLook();
                        return 0;
                    }
                    Dirty();
                    if (!wcscmp(f.key, L"autostart")) SetAutostart(f.val == L"true");  // takes effect at once
                    if (!wcscmp(f.key, L"autoColors")) {  // the colour boxes come and go with it
                        BuildItems();
                        LayoutEdits();
                        InvalidateRect(h, nullptr, FALSE);
                        return 0;
                    }
                }
                else if (f.type == T_BTN && In(CtlRect(f, it.y), x, y)) {
                    if (!wcscmp(f.key, L"layoutReset")) {
                        g_fields[FieldIdx(L"barLayout")].val.clear();
                        WritePrivateProfileStringW(L"state", L"layoutOver", nullptr, ShimState().c_str());
                        Dirty();
                        BuildItems();
                        InvalidateRect(h, nullptr, FALSE);
                        return 0;
                    }
                    else if (!wcscmp(f.key, L"exportSettings")) ExportImport(h, false);
                    else if (!wcscmp(f.key, L"importSettings")) ExportImport(h, true);
                    else if (!wcscmp(f.key, L"gestReload")) RestartExplorer(h);
                    else if (!wcscmp(f.key, L"editSnippets")) EditSnippets();
                    else if (!wcscmp(f.key, L"heliumSetup") || !wcscmp(f.key, L"edgeSetup")) TabSteps(h, f.key[0] == L'e');
                    else if (!wcscmp(f.key, L"setupIndex")) IndexHelper(L"/install");
                    else if (!wcscmp(f.key, L"removeIndex")) IndexHelper(L"/remove");
                    else TellSidebar(!wcscmp(f.key, L"restartNow") ? WM_APP + 23 : WM_APP + 24);
                }
                else if (f.type == T_CMB && !Locked(f)) OpenDrop(it.f, it.y);
                else if (f.type == T_NUM && In(CtlRect(f, it.y), x, y)) { g_dragField = it.f; SetCapture(h); SetNum(f, x, it.y); }
                else if (f.type == T_CLR && In(SwatchRect(it.y), x, y)) PickColour(f);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (g_dragField >= 0) { g_dragField = -1; ReleaseCapture(); InvalidateRect(h, nullptr, FALSE); }
            return 0;
        case WM_SETCURSOR: {  // a hand over everything that can be clicked
            POINT cp;
            GetCursorPos(&cp);
            ScreenToClient(h, &cp);
            bool hand = In(SiteLink(), cp.x, cp.y) || In(BtnMenu(), cp.x, cp.y) || TabAt(cp.x, cp.y) >= 0;
            hand = hand || CardAt(cp.x, cp.y) >= 0 || NavAt(cp.x, cp.y) >= 0 || (OnPage(kPinsPage) && In(PinBtn(), cp.x, cp.y)) || (OnPage(kHidePage) && (In(HideFolderBtn(), cp.x, cp.y) || In(HideFileBtn(), cp.x, cp.y)));
            for (auto& it : g_items) {
                if (it.f < 0 || hand || cp.y < Sc(kViewTop) || !In(RowRect(it.y), cp.x, cp.y)) continue;
                int t = it.kind == 6 ? (int)T_CHK : g_fields[it.f].type;
                hand = t == T_CHK || (t == T_CMB && !Locked(g_fields[it.f])) || ((t == T_BTN || t == T_NUM) && In(CtlRect(g_fields[it.f], it.y), cp.x, cp.y)) ||
                       (t == T_CLR && In(SwatchRect(it.y), cp.x, cp.y));
            }
            if (LOWORD(l) == HTCLIENT && hand) { SetCursor(LoadCursor(nullptr, IDC_HAND)); return TRUE; }
            break;
        }
        case WM_MOUSEWHEEL: {  // over a slider row, the wheel moves it: about 2.5 % of its range a notch, at least 1
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            ScreenToClient(h, &p);
            if (g_maxScroll > 0 && GetKeyState(VK_CONTROL) >= 0) {  // a long page scrolls; hold Ctrl to move a slider with the wheel
                g_scroll = std::clamp(g_scroll - GET_WHEEL_DELTA_WPARAM(w) / 120 * 66, 0, g_maxScroll);
                BuildItems();
                LayoutEdits();
                g_hoverRow = g_hoverCard = -1;
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            for (auto& it : g_items) {
                if (it.f < 0 || it.kind == 6) continue;
                Field& f = g_fields[it.f];
                if (f.type != T_NUM || !In(RowRect(it.y), p.x, p.y)) continue;
                int step = std::max(1, (f.hi - f.lo) / 40), v = std::clamp(_wtoi(f.val.c_str()), f.lo, f.hi);
                v = std::clamp(v + (GET_WHEEL_DELTA_WPARAM(w) > 0 ? step : -step), f.lo, f.hi);
                f.val = std::to_wstring(v);
                Dirty();
                InvalidateRect(h, nullptr, FALSE);
                break;
            }
            return 0;
        }
        case WM_KEYDOWN:
            if (w == 'S' && GetKeyState(VK_CONTROL) < 0) SaveSettings();  // Ctrl+S
            if (w == 'F' && GetKeyState(VK_CONTROL) < 0) { ShowWindow(g_findEdit, SW_SHOW); SetFocus(g_findEdit); }  // Ctrl+F
            return 0;
        case WM_CLOSE: CloseWin(h); return 0;
        case WM_DESTROY:
            g_setWin = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static int CALLBACK FontFound(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM p) { *(bool*)p = true; return 0; }
static void ShowSettings(HINSTANCE inst) {
    if (g_setWin) { SetForegroundWindow(g_setWin); return; }
    WNDCLASSW wc{};
    wc.lpfnWndProc = SettingsProc;
    wc.hInstance = inst;
    wc.lpszClassName = L"YasbSettings";
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    WNDCLASSW dc{};
    dc.lpfnWndProc = DropProc;
    dc.hInstance = inst;
    dc.lpszClassName = L"YasbDrop";
    dc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&dc);
    {   // Ubuntu's own font where it is installed
        bool ubuntu = false;
        LOGFONTW lf{};
        lf.lfCharSet = DEFAULT_CHARSET;
        wcscpy_s(lf.lfFaceName, L"Ubuntu");
        HDC sdc = GetDC(nullptr);
        EnumFontFamiliesExW(sdc, &lf, FontFound, (LPARAM)&ubuntu, 0);
        ReleaseDC(nullptr, sdc);
        auto mk = [&](int px, int wt) { return CreateFontW(-Sc(px), 0, 0, 0, wt, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, ubuntu ? L"Ubuntu" : L"Segoe UI Variable Text"); };
        g_font = mk(14, FW_NORMAL); g_fontB = mk(14, FW_SEMIBOLD); g_fontT = mk(16, FW_SEMIBOLD); g_fontS = mk(13, FW_NORMAL);
    }
    g_fontI = CreateFontW(-Sc(15), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe Fluent Icons");
    g_logo = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(1), IMAGE_ICON, Sc(22), Sc(22), 0);
    Gdiplus::GdiplusStartupInput gsi;
    Gdiplus::GdiplusStartup(&g_gdipTok, &gsi, nullptr);
    RECT rc{0, 0, Sc(kWinW), Sc(kWinH)};
    g_setWin = CreateWindowExW(0, wc.lpszClassName, L"FrameShell settings", WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, CW_USEDEFAULT,
                               CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, inst, nullptr);
    {   // centred on the screen, never pushed below the bottom edge by the default cascade
        RECT wa{}, wr{};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
        GetWindowRect(g_setWin, &wr);
        int w = wr.right - wr.left, h = wr.bottom - wr.top;
        SetWindowPos(g_setWin, nullptr, std::max((int)wa.left, (int)(wa.left + (wa.right - wa.left - w) / 2)),
                     std::max((int)wa.top, (int)(wa.top + (wa.bottom - wa.top - h) / 2)), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    }
    const int round = 2;
    DwmSetWindowAttribute(g_setWin, 33, &round, sizeof(round));  // Windows rounds the corners of a window without a title bar only when asked
    auto mkEdit = [&](DWORD style, int id) {
        HWND e = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | style, 0, 0, 10, 10, g_setWin, (HMENU)(INT_PTR)id, inst, nullptr);
        SendMessageW(e, WM_SETFONT, (WPARAM)g_font, TRUE);
        return e;
    };
    int id = ID_EDIT0;
    for (auto& f : g_fields) f.edit = (f.type == T_TXT || f.type == T_CLR) ? mkEdit(ES_AUTOHSCROLL, id++) : nullptr;
    g_findEdit = mkEdit(ES_AUTOHSCROLL, ID_FIND);
    g_pinsEdit = mkEdit(ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL, ID_PINS);
    g_hideEdit = mkEdit(ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL, ID_HIDE);
    FillSettings();
    for (int k = 0; k < kSectCount; k++) g_last[k] = kSects[k].page[0];
    g_page = kSects[0].page[0];
    BuildItems();
    LayoutEdits();
    DragAcceptFiles(g_setWin, TRUE);
    ShowWindow(g_setWin, SW_SHOW);
    SetForegroundWindow(g_setWin);
}
