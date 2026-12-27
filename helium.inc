// A browser's tabs on the bar (Helium, Edge, Chrome), the part outside it: a small extension reads the tabs and hands them to this program, which the browser starts for it
// (Chromium's "native messaging": a pipe between the two, no network port). Turning the setting on writes the extension to
// %APPDATA%\FrameShell\Helium tabs, for "Load unpacked" (tools/store-pack.mjs packs the same one for the stores), and tells Chromium browsers where this program is; off takes both back.
#pragma once
#include <tlhelp32.h>

#define FS_TAB_EXT "lilikhajhgdmdknolbppgmfkkfdbdlme"  // follows from the key below
static const char kTabManifest[] =
    R"js({
  "manifest_version": 3,
  "name": "FrameShell tabs",
  "version": "1.1",
  "description": "Shows this browser's tabs on the FrameShell bar. Titles and icons go to FrameShell on this PC and nowhere else.",
  "minimum_chrome_version": "116",
  "permissions": ["tabs", "favicon", "nativeMessaging", "alarms"],
  "incognito": "not_allowed",
  "action": { "default_title": "FrameShell tabs" },
  "background": { "service_worker": "tabs.js" },
  "key": ")js"
    "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEArfqg+2PkEPnnIfMyNbvElbnj5sqQ09TfBvvurWw8OoUz022FbP6xoxdP3GDsmRTdqAUDI6/yNLQc"
    "lcZ7kpIcocDMZswURZoICt9bOqqVLj+gFYOMc+nFKzUx3qmrBK0kBW67DUpsEOc1vsWFcJnsMFKIdol8IX4Ja7jifCsrs81Bv4txxhklKN68n7ysvKo7u1fl"
    "GquowuO0GcCt2z8WdVwUgt3P2Lq/CyfPgOWwNtYMZ85tVGfd4p1I78LqUqtxAv+coHGSR4zUSK6kLbVgr7T79buySe7I51i6GB88GNSQDAsqG/KAiHwDWV4q"
    "o5AGIcnEPHpgmMqEt2dO+VgirQIDAQAB"
    "\"\n}\n";

static const char kTabScript[] = R"js(// Sends the front window's tab titles and icons to FrameShell, and does what a click on its bar asks. Addresses are not sent.
let port = null, wait = 0, last = '', next = 1;
const icons = new Map();  // icon address -> its number, for the tabs in the last list

async function sendIcon(url, page, n) {
  try {
    const r = await fetch(chrome.runtime.getURL('/_favicon/') + '?size=32&pageUrl=' + encodeURIComponent(page));  // from the browser's own cache
    const b = new Uint8Array(await (await r.blob()).arrayBuffer());
    if (b.length < 60000 && icons.get(url) === n) port?.postMessage(['I', n, Array.from(b, x => x.toString(16).padStart(2, '0')).join('')].join('\x1f'));
  } catch {}
}
async function push() {
  wait = 0;
  if (!port) return;
  const w = await chrome.windows.getLastFocused({ populate: true, windowTypes: ['normal'] }).catch(() => null);
  if (!port) return;
  const used = new Set(), fresh = [];
  const rows = (w?.tabs || []).filter(t => !t.incognito).map(t => {
    const url = t.favIconUrl || '';
    if (url) {
      used.add(url);
      if (!icons.has(url)) { icons.set(url, next++); fresh.push([url, t.url, icons.get(url)]); }
    }
    return [t.id, t.active ? 1 : 0, url ? icons.get(url) : 0, (t.title || '').replace(/[\x00-\x20]+/g, ' ').slice(0, 120)].join('\x1f');
  });
  for (const u of [...icons.keys()]) if (!used.has(u)) icons.delete(u);
  const text = [w?.focused ? 'T1' : 'T', ...rows].join('\x1e');
  if (text !== last) port.postMessage(last = text);
  for (const f of fresh) sendIcon(...f);
}
function soon() { if (port && !wait) wait = setTimeout(push, 40); }

async function command(m) {
  try {
    if (m.c === 'go') {
      const t = await chrome.tabs.update(m.id, { active: true });
      await chrome.windows.update(t.windowId, { focused: true });
    } else if (m.c === 'x') await chrome.tabs.remove(m.id);
    else if (m.c === 'new') await chrome.tabs.create({});
  } catch {}  // the tab went away meanwhile
}
function connect() {
  if (port) return;
  last = ''; next = 1; icons.clear();
  port = chrome.runtime.connectNative('com.frameshell.tabs');
  chrome.action.setTitle({ title: 'FrameShell tabs: on' });
  port.onMessage.addListener(command);
  port.onDisconnect.addListener(() => { void chrome.runtime.lastError; if (port) { port = null; setTimeout(connect, 5000); chrome.action.setTitle({ title: 'FrameShell tabs: FrameShell is not running, or its browser tabs are switched off' }); } });  // FrameShell restarts: once more soon, then every minute
  soon();
}

for (const e of ['onCreated', 'onUpdated', 'onActivated', 'onMoved', 'onRemoved', 'onAttached', 'onDetached', 'onReplaced']) chrome.tabs[e].addListener(soon);
chrome.windows.onFocusChanged.addListener(soon);
chrome.windows.onRemoved.addListener(soon);
chrome.action.onClicked.addListener(() => chrome.tabs.create({ url: 'https://limat3.github.io/FrameShell/' }));
chrome.runtime.onStartup.addListener(connect);
chrome.runtime.onInstalled.addListener(connect);
chrome.alarms.onAlarm.addListener(connect);
chrome.alarms.get('link').then(a => a || chrome.alarms.create('link', { periodInMinutes: 1 }));
)js";

static std::wstring TabDir() { return ShimData(L"Helium tabs"); }
static const PCWSTR kTabHosts[] = {L"Software\\Chromium\\NativeMessagingHosts\\com.frameshell.tabs", L"Software\\Microsoft\\Edge\\NativeMessagingHosts\\com.frameshell.tabs",
                                   L"Software\\Google\\Chrome\\NativeMessagingHosts\\com.frameshell.tabs"};
static const PCSTR kTabIds[] = {FS_TAB_EXT, FS_TAB_EDGE, FS_TAB_CHROME};  // loaded by hand, and from each store

static void TabLink(bool on) {
    const std::wstring dir = TabDir(), host = ShimData(L"helium-tabs.json");
    if (!on) {
        for (PCWSTR k : kTabHosts) RegDeleteKeyW(HKEY_CURRENT_USER, k);
        for (PCWSTR n : {L"\\manifest.json", L"\\tabs.js"}) DeleteFileW((dir + n).c_str());
        RemoveDirectoryW(dir.c_str());
        DeleteFileW(host.c_str());
        return;
    }
    auto write = [](const std::wstring& p, const std::string& s) {
        HANDLE f = CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (f == INVALID_HANDLE_VALUE) return;
        DWORD n;
        WriteFile(f, s.data(), (DWORD)s.size(), &n, nullptr);
        CloseHandle(f);
    };
    CreateDirectoryW(dir.c_str(), nullptr);
    write(dir + L"\\manifest.json", kTabManifest);
    write(dir + L"\\tabs.js", kTabScript);
    WCHAR me[MAX_PATH];
    GetModuleFileNameW(nullptr, me, MAX_PATH);
    std::string path;
    char u[MAX_PATH * 3];
    WideCharToMultiByte(CP_UTF8, 0, me, -1, u, sizeof u, nullptr, nullptr);
    for (const char* c = u; *c; c++) { if (*c == '\\') path += '\\'; path += *c; }
    std::string ids;
    for (PCSTR id : kTabIds) if (*id) ids += std::string(ids.empty() ? "" : ", ") + "\"chrome-extension://" + id + "/\"";
    write(host, "{\"name\": \"com.frameshell.tabs\", \"description\": \"FrameShell tabs\", \"type\": \"stdio\", \"path\": \"" + path +
                    "\", \"allowed_origins\": [" + ids + "]}");
    for (PCWSTR name : kTabHosts) if (HKEY k; RegCreateKeyExW(HKEY_CURRENT_USER, name, 0, nullptr, 0, KEY_WRITE, nullptr, &k, nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(k, nullptr, 0, REG_SZ, (const BYTE*)host.c_str(), (DWORD)((host.size() + 1) * sizeof(WCHAR)));
        RegCloseKey(k);
    }
}

// The browser started this program: pass its messages to the bar's window and the bar's clicks back, until either side is gone.
struct TabPipe { HWND me, bar; };
static DWORD WINAPI TabRead(LPVOID p) {
    const TabPipe t = *(TabPipe*)p;
    const HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    auto read = [&](void* to, DWORD want) {
        DWORD got = 0, n = 0;
        while (got < want && ReadFile(in, (BYTE*)to + got, want - got, &n, nullptr) && n) got += n;
        return got == want;
    };
    for (DWORD len; read(&len, 4) && len && len <= 1 << 20;) {
        std::string s(len, 0);
        if (!read(s.data(), len)) break;
        COPYDATASTRUCT c{1, len, s.data()};
        DWORD_PTR r = 0;
        if (!SendMessageTimeoutW(t.bar, WM_COPYDATA, (WPARAM)t.me, (LPARAM)&c, SMTO_NORMAL, 5000, &r) && !IsWindow(t.bar)) break;
    }
    PostMessageW(t.me, WM_CLOSE, 0, 0);
    return 0;
}
static LRESULT CALLBACK TabPipeProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_APP) {  // from the bar: 0 show the tab, 1 close it, 2 a new one
        char s[64];
        const DWORD n = sprintf_s(s, "{\"c\":\"%s\",\"id\":%d}", w == 0 ? "go" : w == 1 ? "x" : "new", (int)l);
        DWORD o;
        const HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
        if (!WriteFile(out, &n, 4, &o, nullptr) || !WriteFile(out, s, n, &o, nullptr)) PostQuitMessage(0);
        return 0;
    }
    if (m == WM_CLOSE) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(h, m, w, l);
}
static std::wstring TabBrowser() {  // the program that started this one; Chromium may put a cmd.exe in between
    std::wstring path;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return path;
    DWORD pid = GetCurrentProcessId();
    for (int up = 0; up < 4; up++) {
        PROCESSENTRY32W e{sizeof(e)};
        DWORD parent = 0;
        for (BOOL ok = Process32FirstW(snap, &e); ok; ok = Process32NextW(snap, &e)) if (e.th32ProcessID == pid) { parent = e.th32ParentProcessID; break; }
        HANDLE p = parent ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, parent) : nullptr;
        if (!p) break;
        WCHAR b[1024];
        DWORD n = 1024;
        path = QueryFullProcessImageNameW(p, 0, b, &n) ? b : L"";
        CloseHandle(p);
        if (path.size() < 8 || _wcsicmp(path.c_str() + path.size() - 8, L"\\cmd.exe")) break;
        pid = parent;
    }
    CloseHandle(snap);
    return path;
}
static bool TabRelay() {  // false: a normal start
    if (!wcsstr(GetCommandLineW(), L"chrome-extension://")) return false;  // the browser lets only the extensions in the file above start it
    TabPipe t{nullptr, FindWindowExW(HWND_MESSAGE, nullptr, L"FrameShellTabs", nullptr)};
    if (!t.bar) return true;  // the bar is not running, or the setting is off: the extension asks again later
    WNDCLASSW wc{};
    wc.lpfnWndProc = TabPipeProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"FrameShellTabPipe";
    RegisterClassW(&wc);
    t.me = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    const std::wstring who = TabBrowser();
    COPYDATASTRUCT c{2, (DWORD)(who.size() * sizeof(WCHAR)), (void*)who.data()};
    DWORD_PTR r = 0;
    SendMessageTimeoutW(t.bar, WM_COPYDATA, (WPARAM)t.me, (LPARAM)&c, SMTO_NORMAL, 5000, &r);
    DWORD pid = 0;
    GetWindowThreadProcessId(t.bar, &pid);
    HANDLE bar = OpenProcess(SYNCHRONIZE, FALSE, pid), th = CreateThread(nullptr, 0, TabRead, &t, 0, nullptr);
    for (bool on = bar && th; on;) {
        if (MsgWaitForMultipleObjects(1, &bar, FALSE, INFINITE, QS_ALLINPUT) != WAIT_OBJECT_0 + 1) break;  // the bar has ended: so an update can replace this file
        for (MSG m; PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE);) {
            if (m.message == WM_QUIT) { on = false; break; }
            DispatchMessageW(&m);
        }
    }
    PostMessageW(t.bar, WM_APP + 1, (WPARAM)t.me, 0);
    return true;
}
