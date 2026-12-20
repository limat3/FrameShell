// FrameShell Drop: the web page that moves files between the PC and a phone. See fsdrop.h.
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <bcrypt.h>
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <atomic>
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "fsdrop.h"

namespace fsdrop {
namespace {

std::mutex g_mu;
Snapshot g_s;
Config g_cfg;
std::vector<std::wstring> g_events;
std::atomic<bool> g_stop{false};
std::atomic<bool> g_running{false};

void Bump() { g_s.ver++; }

void Log(const char* fmt, ...) {
    std::wstring path;
    { std::lock_guard<std::mutex> l(g_mu); path = g_cfg.logPath; }
    if (path.empty()) return;
    char b[700];
    va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
    FILE* f = _wfopen(path.c_str(), L"a");
    if (!f) return;
    SYSTEMTIME t; GetLocalTime(&t);
    fprintf(f, "%02d:%02d:%02d.%03d %s\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, b);
    fclose(f);
}

std::wstring W(const std::string& s) { if (s.empty()) return L""; int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), 0, 0); std::wstring w(n, 0); MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n); return w; }
std::string U8(const std::wstring& w) { if (w.empty()) return ""; int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), 0, 0, 0, 0); std::string s(n, 0); WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &s[0], n, 0, 0); return s; }
void Event(const std::wstring& m) { std::lock_guard<std::mutex> l(g_mu); g_events.push_back(m); Bump(); }
std::string Lower(std::string s) { for (auto& c : s) c = (char)tolower((unsigned char)c); return s; }

std::wstring CleanName(const std::wstring& dir, std::string n) {
    size_t sl = n.find_last_of("/\\"); if (sl != std::string::npos) n = n.substr(sl + 1);
    for (auto& c : n) if ((unsigned char)c < 32 || strchr("<>:\"|?*", c)) c = '_';
    while (!n.empty() && (n.back() == '.' || n.back() == ' ')) n.pop_back();
    if (n.empty()) n = "file";
    std::wstring w = W(n), base = w, ext; size_t dot = w.find_last_of(L'.'); if (dot != std::wstring::npos && dot > 0) { base = w.substr(0, dot); ext = w.substr(dot); }
    static const wchar_t* bad[] = {L"CON", L"PRN", L"AUX", L"NUL", L"COM1", L"COM2", L"COM3", L"LPT1", L"LPT2", L"LPT3"};
    for (auto b : bad) if (_wcsicmp(base.c_str(), b) == 0) base = L"_" + base;
    if (base.size() > 120) base.resize(120);
    std::wstring p = dir + L"\\" + base + ext;
    for (int i = 1; GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES && i < 1000; i++) p = dir + L"\\" + base + L" (" + std::to_wstring(i) + L")" + ext;
    return p;
}
void Finish(bool ok, const std::wstring& name, const std::wstring& path, uint64_t size) {
    std::lock_guard<std::mutex> l(g_mu);
    g_s.recent.insert(g_s.recent.begin(), Item{name, path, ok, GetTickCount64(), size});
    if (g_s.recent.size() > 12) g_s.recent.resize(12);
    Bump();
}
uint32_t LanIp() {  // the address the default route would use
    uint32_t ip = 0;
    SOCKET t = socket(AF_INET, SOCK_DGRAM, 0); if (t == INVALID_SOCKET) return 0;
    sockaddr_in d{}; d.sin_family = AF_INET; d.sin_port = htons(53); d.sin_addr.s_addr = inet_addr("1.1.1.1");
    if (connect(t, (sockaddr*)&d, sizeof d) == 0) { sockaddr_in me{}; int l = sizeof me; getsockname(t, (sockaddr*)&me, &l); ip = me.sin_addr.s_addr; }
    closesocket(t); return ip;
}

// ------------------------------------------------------------------------------------------------------ the fast lane (web page)
// Quick Share only carries a small link; the files themselves move over plain HTTP on the local network, which runs at the full
// Wi-Fi speed. A random token in the address is the only key, and it only travels inside the encrypted Quick Share message.
struct Offer { std::wstring path; std::string name; uint64_t size; };
std::vector<Offer> g_offers; std::string g_token; SOCKET g_web = INVALID_SOCKET; uint16_t g_webPort = 0; std::thread g_tWeb;

const char* kPage = R"(<!doctype html><meta name=viewport content="width=device-width,initial-scale=1"><title>FrameShell Drop</title>
<style>body{font:16px system-ui,sans-serif;background:#f2f2f7;color:#1c1c1e;margin:0;padding:20px;max-width:560px;margin:auto}
h1{font-size:22px}h2{font-size:13px;color:#6c6c74;text-transform:uppercase;margin:24px 0 8px}
.c{background:#fff;border-radius:12px;padding:4px 16px}.r{padding:12px 0;border-bottom:1px solid #e5e5ea;display:flex;justify-content:space-between;gap:10px}
.r:last-child{border:0}a{color:#007aff;text-decoration:none;word-break:break-all}.b{display:block;background:#007aff;color:#fff;text-align:center;padding:14px;border-radius:10px;margin-top:8px}
progress{width:100%}small{color:#6c6c74}</style>
<h1>%NAME%</h1><h2>From the PC</h2><div class=c id=l><div class=r><small>Nothing yet</small></div></div>
<h2>To the PC</h2><label class=b>Choose files to send<input id=f type=file multiple hidden></label><div id=u></div>
<script>
const sz=n=>n>1e9?(n/1e9).toFixed(1)+' GB':n>1e6?(n/1e6).toFixed(1)+' MB':Math.ceil(n/1e3)+' KB';
async function load(){try{const j=await (await fetch('list')).json();document.getElementById('l').innerHTML=j.length?j.map(o=>`<div class=r><a href="get/${o.i}" download>${o.n.replace(/</g,'&lt;')}</a><small>${sz(o.s)}</small></div>`).join(''):'<div class=r><small>Nothing yet</small></div>'}catch(e){}}
load();setInterval(load,3000);
document.getElementById('f').onchange=e=>{for(const f of e.target.files){const d=document.createElement('div');d.className='r';d.innerHTML='<span></span><progress max=1 value=0></progress>';d.firstChild.textContent=f.name;document.getElementById('u').prepend(d);
const x=new XMLHttpRequest();x.open('POST','up?n='+encodeURIComponent(f.name));x.upload.onprogress=p=>d.lastChild.value=p.loaded/p.total;x.onload=()=>d.lastChild.replaceWith(x.status==200?'Sent':'Failed');x.onerror=()=>d.lastChild.replaceWith('Failed');x.send(f)}e.target.value=''};
</script>)";

std::string UrlDecode(const std::string& s) {
    std::string o; for (size_t i = 0; i < s.size(); i++) { if (s[i] == '%' && i + 2 < s.size()) { o += (char)strtol(s.substr(i + 1, 2).c_str(), nullptr, 16); i += 2; } else if (s[i] == '+') o += ' '; else o += s[i]; }
    return o;
}
void HttpReply(SOCKET c, int code, const char* type, const std::string& body, const std::string& extra = "") {
    std::string h = "HTTP/1.1 " + std::to_string(code) + (code == 200 ? " OK" : " Error") + "\r\nContent-Type: " + type + "\r\nContent-Length: " + std::to_string(body.size()) + "\r\nConnection: close\r\nCache-Control: no-store\r\n" + extra + "\r\n";
    send(c, h.c_str(), (int)h.size(), 0); if (!body.empty()) send(c, body.data(), (int)body.size(), 0);
}

void WebConn(SOCKET c) {
    DWORD to = 30000; setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to);
    std::string req; char b[8192]; size_t hend = std::string::npos;
    while (req.size() < 16384 && (hend = req.find("\r\n\r\n")) == std::string::npos) { int n = recv(c, b, sizeof b, 0); if (n <= 0) { closesocket(c); return; } req.append(b, n); }
    if (hend == std::string::npos) { closesocket(c); return; }
    std::string head = req.substr(0, hend), body0 = req.substr(hend + 4);
    size_t sp1 = head.find(' '), sp2 = head.find(' ', sp1 + 1);
    std::string method = head.substr(0, sp1), path = sp1 == std::string::npos || sp2 == std::string::npos ? "" : head.substr(sp1 + 1, sp2 - sp1 - 1), query;
    if (size_t q = path.find('?'); q != std::string::npos) { query = path.substr(q + 1); path.resize(q); }
    uint64_t clen = 0; { std::string lh = Lower(head); size_t p = lh.find("content-length:"); if (p != std::string::npos) clen = strtoull(lh.c_str() + p + 15, nullptr, 10); }
    std::string tok; { std::lock_guard<std::mutex> l(g_mu); tok = g_token; }
    std::string pre = "/" + tok + "/";
    if (path == "/" + tok) { HttpReply(c, 302, "text/plain", "", "Location: " + pre + "\r\n"); closesocket(c); return; }
    if (path.compare(0, pre.size(), pre) != 0) { HttpReply(c, 404, "text/plain", "not found"); closesocket(c); return; }
    std::string rest = path.substr(pre.size());
    Config cfg; { std::lock_guard<std::mutex> l(g_mu); cfg = g_cfg; }
    if (method == "GET" && rest.empty()) { std::string pg = kPage, nm = U8(cfg.name.empty() ? L"FrameShell Drop" : cfg.name), esc; for (char ch : nm) { if (ch == '<') esc += "&lt;"; else if (ch == '&') esc += "&amp;"; else esc += ch; } pg.replace(pg.find("%NAME%"), 6, esc); HttpReply(c, 200, "text/html; charset=utf-8", pg); }
    else if (method == "GET" && rest == "list") {
        std::string j = "["; std::lock_guard<std::mutex> l(g_mu);
        for (size_t i = 0; i < g_offers.size(); i++) {
            std::string n; for (char ch : g_offers[i].name) { if (ch == '"' || ch == '\\') n += '\\'; if ((unsigned char)ch >= 32) n += ch; }
            j += (i ? "," : "") + std::string("{\"i\":") + std::to_string(i) + ",\"n\":\"" + n + "\",\"s\":" + std::to_string(g_offers[i].size) + "}";
        }
        HttpReply(c, 200, "application/json", j + "]");
    } else if (method == "GET" && rest.compare(0, 4, "get/") == 0) {
        Offer o; bool ok = false; size_t i = strtoull(rest.c_str() + 4, nullptr, 10);
        { std::lock_guard<std::mutex> l(g_mu); if (i < g_offers.size()) { o = g_offers[i]; ok = true; } }
        HANDLE h = ok ? CreateFileW(o.path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr) : INVALID_HANDLE_VALUE;
        if (h == INVALID_HANDLE_VALUE) { HttpReply(c, 404, "text/plain", "gone"); closesocket(c); return; }
        LARGE_INTEGER sz; GetFileSizeEx(h, &sz);
        std::string enc; for (unsigned char ch : o.name) { char t[4]; if (isalnum(ch) || ch == '.' || ch == '-' || ch == '_') enc += (char)ch; else { snprintf(t, sizeof t, "%%%02X", ch); enc += t; } }
        std::string hd = "HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\nContent-Length: " + std::to_string(sz.QuadPart) + "\r\nContent-Disposition: attachment; filename*=UTF-8''" + enc + "\r\nConnection: close\r\n\r\n";
        send(c, hd.c_str(), (int)hd.size(), 0);
        std::vector<char> buf(256 * 1024); DWORD n; bool good = true; uint64_t sent = 0;
        while (ReadFile(h, buf.data(), (DWORD)buf.size(), &n, nullptr) && n) { for (DWORD o2 = 0; o2 < n;) { int r = send(c, buf.data() + o2, (int)(n - o2), 0); if (r <= 0) { good = false; break; } o2 += r; } if (!good) break; sent += n; }
        CloseHandle(h);
        if (good && sent) Event(L"Sent " + W(o.name) + L" to the phone");
    } else if (method == "POST" && rest == "up") {
        std::string nm; { size_t p = query.find("n="); if (p != std::string::npos) nm = UrlDecode(query.substr(p + 2)); }
        std::wstring path2 = CleanName(cfg.dir, nm.empty() ? "file" : nm);
        CreateDirectoryW(cfg.dir.c_str(), nullptr);
        HANDLE h = CreateFileW(path2.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE) { HttpReply(c, 500, "text/plain", "cannot save"); closesocket(c); return; }
        uint64_t got = 0; DWORD w; WriteFile(h, body0.data(), (DWORD)body0.size(), &w, nullptr); got += body0.size();
        bool good = true; DWORD to2 = 60000; setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to2, sizeof to2);
        std::vector<char> buf(256 * 1024);
        while (got < clen) { int n = recv(c, buf.data(), (int)std::min<uint64_t>(buf.size(), clen - got), 0); if (n <= 0) { good = false; break; } WriteFile(h, buf.data(), n, &w, nullptr); got += n; }
        CloseHandle(h);
        if (!good) DeleteFileW(path2.c_str());
        size_t sl = path2.find_last_of(L'\\'); std::wstring base = path2.substr(sl + 1);
        if (good) { Finish(true, base, path2, got); Event(L"Received " + base + L" from the phone"); }
        HttpReply(c, good ? 200 : 500, "text/plain", good ? "ok" : "failed");
    } else HttpReply(c, 404, "text/plain", "not found");
    shutdown(c, SD_SEND); closesocket(c);
}

void WebLoop() {
    while (!g_stop) {
        SOCKET c = accept(g_web, nullptr, nullptr);
        if (c == INVALID_SOCKET) { if (g_stop) break; Sleep(100); continue; }
        std::thread(WebConn, c).detach();
    }
}

bool WebStart() {
    { uint8_t r[8]; BCryptGenRandom(nullptr, r, 8, BCRYPT_USE_SYSTEM_PREFERRED_RNG); static const char* hx = "0123456789abcdef"; std::string t; for (int i = 0; i < 5; i++) { t += hx[r[i] >> 4]; t += hx[r[i] & 15]; } std::lock_guard<std::mutex> l(g_mu); g_token = t; }
    g_web = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    for (int p = 47800; p < 47810; p++) {
        sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons((uint16_t)p); a.sin_addr.s_addr = INADDR_ANY;
        if (bind(g_web, (sockaddr*)&a, sizeof a) == 0 && listen(g_web, 8) == 0) { g_webPort = (uint16_t)p; g_tWeb = std::thread(WebLoop); Log("web page on TCP %d", p); return true; }
        closesocket(g_web); g_web = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    }
    closesocket(g_web); g_web = INVALID_SOCKET; Log("web page: no free port"); return false;
}

void AddOffers(const std::vector<std::wstring>& paths) {
    std::lock_guard<std::mutex> l(g_mu);
    for (auto& p : paths) {
        WIN32_FILE_ATTRIBUTE_DATA fa; if (!GetFileAttributesExW(p.c_str(), GetFileExInfoStandard, &fa) || (fa.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
        size_t sl = p.find_last_of(L"\\/");
        g_offers.push_back({p, U8(sl == std::wstring::npos ? p : p.substr(sl + 1)), ((uint64_t)fa.nFileSizeHigh << 32) | fa.nFileSizeLow});
    }
    if (g_offers.size() > 60) g_offers.erase(g_offers.begin(), g_offers.begin() + (g_offers.size() - 60));
    g_s.offered = g_offers.size(); Bump();
}

std::wstring PageUrl() {
    in_addr ia; ia.s_addr = LanIp();
    return W("http://" + std::string(inet_ntoa(ia)) + ":" + std::to_string(g_webPort) + "/" + g_token + "/");
}


}  // namespace

void Configure(const Config& c) { std::lock_guard<std::mutex> l(g_mu); g_cfg = c; }

void Start(const Config& c) {
    if (g_running.exchange(true)) { Configure(c); return; }
    { std::lock_guard<std::mutex> l(g_mu); g_cfg = c; g_s.on = true; g_s.listening = false; g_s.err.clear(); Bump(); }
    g_stop = false;
    WSADATA w; WSAStartup(MAKEWORD(2, 2), &w);
    if (!WebStart()) { g_running = false; std::lock_guard<std::mutex> l(g_mu); g_s.on = false; g_s.err = L"No free port for FrameShell Drop"; Bump(); return; }
    std::wstring u = PageUrl();
    std::lock_guard<std::mutex> l(g_mu); g_s.listening = true; g_s.url = u; Bump();
}

void Stop() {
    if (!g_running.exchange(false)) return;
    g_stop = true;
    if (g_web != INVALID_SOCKET) { closesocket(g_web); g_web = INVALID_SOCKET; }
    if (g_tWeb.joinable()) g_tWeb.join();
    std::lock_guard<std::mutex> l(g_mu); g_s.on = false; g_s.listening = false; g_s.url.clear(); Bump();
}

Snapshot Snap() { std::lock_guard<std::mutex> l(g_mu); return g_s; }
std::vector<std::wstring> TakeEvents() { std::lock_guard<std::mutex> l(g_mu); auto e = std::move(g_events); g_events.clear(); return e; }
void Offer(const std::vector<std::wstring>& paths) { AddOffers(paths); }
void ClearOffers() { std::lock_guard<std::mutex> l(g_mu); g_offers.clear(); g_s.offered = 0; Bump(); }

}  // namespace fsdrop
