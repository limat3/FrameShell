// FrameShell Drop: the Quick Share receiver. See fsdrop.h and quickshare/NOTES.md.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <bcrypt.h>
#include <shlobj.h>
#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <thread>
#include <atomic>
#include <condition_variable>
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "fsdrop.h"

#ifndef BCRYPT_KDF_RAW_SECRET
#define BCRYPT_KDF_RAW_SECRET L"TRUNCATE"
#endif

namespace fsdrop {
namespace {

typedef std::vector<uint8_t> Bytes;

// ---------------------------------------------------------------------------------------------------- shared state
std::mutex g_mu;
std::condition_variable g_cv;
Snapshot g_s;
Config g_cfg;
std::vector<std::wstring> g_events;
int g_answer = 0;  // 0 waiting, 1 accept, 2 decline
std::atomic<bool> g_stop{false};
std::atomic<bool> g_running{false};
SOCKET g_listen = INVALID_SOCKET;
std::atomic<SOCKET> g_active{INVALID_SOCKET};
std::thread g_tAccept, g_tMdns;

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

std::wstring Size(unsigned long long b) {
    wchar_t t[40];
    if (b >= 1ull << 30) swprintf(t, 40, L"%.1f GB", b / 1073741824.0);
    else if (b >= 1ull << 20) swprintf(t, 40, L"%.0f MB", b / 1048576.0);
    else swprintf(t, 40, L"%.0f KB", std::max(1.0, b / 1024.0));
    return t;
}

// ---------------------------------------------------------------------------------------------------------- protobuf
void PutVar(Bytes& o, uint64_t v) { while (v >= 0x80) { o.push_back((uint8_t)(v | 0x80)); v >>= 7; } o.push_back((uint8_t)v); }
void PutVarF(Bytes& o, int f, uint64_t v) { PutVar(o, (uint64_t)f << 3); PutVar(o, v); }
void PutBytesF(Bytes& o, int f, const Bytes& b) { PutVar(o, ((uint64_t)f << 3) | 2); PutVar(o, b.size()); o.insert(o.end(), b.begin(), b.end()); }

struct Fld { int f = 0, wt = 0; uint64_t v = 0; Bytes b; };
bool ReadVar(const Bytes& d, size_t& p, uint64_t& v) {
    v = 0; int sh = 0;
    while (p < d.size() && sh < 70) { uint8_t c = d[p++]; v |= (uint64_t)(c & 0x7F) << sh; if (!(c & 0x80)) return true; sh += 7; }
    return false;
}
std::vector<Fld> Parse(const Bytes& d) {
    std::vector<Fld> r; size_t p = 0;
    while (p < d.size()) {
        uint64_t tag; if (!ReadVar(d, p, tag)) break;
        Fld x; x.f = (int)(tag >> 3); x.wt = (int)(tag & 7);
        if (x.wt == 0) { if (!ReadVar(d, p, x.v)) break; }
        else if (x.wt == 2) { uint64_t n; if (!ReadVar(d, p, n) || p + n > d.size()) break; x.b.assign(d.begin() + p, d.begin() + p + (size_t)n); p += (size_t)n; }
        else if (x.wt == 1) { if (p + 8 > d.size()) break; p += 8; }
        else if (x.wt == 5) { if (p + 4 > d.size()) break; p += 4; }
        else break;
        r.push_back(std::move(x));
    }
    return r;
}
const Fld* Get(const std::vector<Fld>& v, int f) { for (auto& x : v) if (x.f == f) return &x; return nullptr; }

// ------------------------------------------------------------------------------------------------------------ crypto
BCRYPT_ALG_HANDLE g_sha256, g_sha512, g_hmac, g_aes, g_ecdh;
void CryptoInit() {
    static bool done = false; if (done) return; done = true;
    BCryptOpenAlgorithmProvider(&g_sha256, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
    BCryptOpenAlgorithmProvider(&g_sha512, BCRYPT_SHA512_ALGORITHM, nullptr, 0);
    BCryptOpenAlgorithmProvider(&g_hmac, BCRYPT_SHA256_ALGORITHM, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG);
    BCryptOpenAlgorithmProvider(&g_aes, BCRYPT_AES_ALGORITHM, nullptr, 0);
    BCryptSetProperty(g_aes, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_CBC, sizeof(BCRYPT_CHAIN_MODE_CBC), 0);
    BCryptOpenAlgorithmProvider(&g_ecdh, BCRYPT_ECDH_P256_ALGORITHM, nullptr, 0);
}
Bytes Rand(size_t n) { Bytes b(n); BCryptGenRandom(nullptr, b.data(), (ULONG)n, BCRYPT_USE_SYSTEM_PREFERRED_RNG); return b; }
Bytes Sha(BCRYPT_ALG_HANDLE a, size_t outLen, const Bytes& d) { Bytes o(outLen); BCryptHash(a, nullptr, 0, (PUCHAR)d.data(), (ULONG)d.size(), o.data(), (ULONG)outLen); return o; }
Bytes Hmac(const Bytes& key, const Bytes& d) { Bytes o(32); BCryptHash(g_hmac, (PUCHAR)key.data(), (ULONG)key.size(), (PUCHAR)d.data(), (ULONG)d.size(), o.data(), 32); return o; }
Bytes Str(const char* s) { return Bytes(s, s + strlen(s)); }
Bytes Hkdf(const Bytes& ikm, const Bytes& salt, const Bytes& info) { Bytes prk = Hmac(salt, ikm); Bytes m = info; m.push_back(1); return Hmac(prk, m); }
bool CtEq(const Bytes& a, const Bytes& b) { if (a.size() != b.size()) return false; uint8_t x = 0; for (size_t i = 0; i < a.size(); i++) x |= a[i] ^ b[i]; return x == 0; }

bool AesCbc(bool enc, const Bytes& key, const Bytes& iv, const Bytes& in, Bytes& out) {
    BCRYPT_KEY_HANDLE k = nullptr;
    if (BCryptGenerateSymmetricKey(g_aes, &k, nullptr, 0, (PUCHAR)key.data(), (ULONG)key.size(), 0) < 0) return false;
    Bytes ivc = iv; ULONG n = 0; bool ok = false;
    auto fn = enc ? BCryptEncrypt : BCryptDecrypt;
    if (fn(k, (PUCHAR)in.data(), (ULONG)in.size(), nullptr, ivc.data(), 16, nullptr, 0, &n, BCRYPT_BLOCK_PADDING) >= 0) {
        out.assign(n, 0); ivc = iv;
        if (fn(k, (PUCHAR)in.data(), (ULONG)in.size(), nullptr, ivc.data(), 16, out.data(), n, &n, BCRYPT_BLOCK_PADDING) >= 0) { out.resize(n); ok = true; }
    }
    BCryptDestroyKey(k);
    return ok;
}

Bytes ToSigned(const uint8_t* v32) {  // Java BigInteger.toByteArray
    size_t i = 0; while (i < 31 && v32[i] == 0) i++;
    Bytes o; if (v32[i] & 0x80) o.push_back(0); o.insert(o.end(), v32 + i, v32 + 32); return o;
}
Bytes To32(const Bytes& s) { Bytes o(32, 0); if (s.size() >= 32) std::copy(s.end() - 32, s.end(), o.begin()); else std::copy(s.begin(), s.end(), o.begin() + (32 - s.size())); return o; }

std::string B64Url(const Bytes& d) {
    static const char* t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_"; std::string o;
    size_t i = 0;
    for (; i + 2 < d.size(); i += 3) { uint32_t v = d[i] << 16 | d[i + 1] << 8 | d[i + 2]; o += t[v >> 18]; o += t[(v >> 12) & 63]; o += t[(v >> 6) & 63]; o += t[v & 63]; }
    if (i + 1 == d.size()) { uint32_t v = d[i] << 16; o += t[v >> 18]; o += t[(v >> 12) & 63]; }
    else if (i + 2 == d.size()) { uint32_t v = d[i] << 16 | d[i + 1] << 8; o += t[v >> 18]; o += t[(v >> 12) & 63]; o += t[(v >> 6) & 63]; }
    return o;
}

// ----------------------------------------------------------------------------------------------------------- session
struct Sess {
    SOCKET s = INVALID_SOCKET;
    Bytes encKey, sendHmac, decKey, recvHmac;
    uint32_t sendSeq = 0, recvSeq = 0;
    std::mutex sendMu;

    bool RecvAll(uint8_t* p, size_t n) { while (n) { int r = recv(s, (char*)p, (int)n, 0); if (r <= 0) return false; p += r; n -= r; } return true; }
    bool ReadFrame(Bytes& out) {
        uint8_t h[4]; if (!RecvAll(h, 4)) return false;
        uint32_t n = (uint32_t)h[0] << 24 | h[1] << 16 | h[2] << 8 | h[3];
        if (n > 5u * 1024 * 1024) return false;
        out.resize(n); return n == 0 || RecvAll(out.data(), n);
    }
    bool SendRaw(const Bytes& d) {
        Bytes f; f.push_back((uint8_t)(d.size() >> 24)); f.push_back((uint8_t)(d.size() >> 16)); f.push_back((uint8_t)(d.size() >> 8)); f.push_back((uint8_t)d.size());
        f.insert(f.end(), d.begin(), d.end());
        size_t o = 0; while (o < f.size()) { int r = send(s, (const char*)f.data() + o, (int)(f.size() - o), 0); if (r <= 0) return false; o += r; }
        return true;
    }
    static Bytes Offline(int type, int nestedField, const Bytes& nested) {
        Bytes v1; PutVarF(v1, 1, type); if (nestedField) PutBytesF(v1, nestedField, nested);
        Bytes o; PutVarF(o, 1, 1); PutBytesF(o, 2, v1); return o;
    }
    bool SendSecure(const Bytes& offlineFrame) {
        std::lock_guard<std::mutex> l(sendMu);
        Bytes d2d; PutBytesF(d2d, 1, offlineFrame); PutVarF(d2d, 2, ++sendSeq);
        Bytes iv = Rand(16), ct; if (!AesCbc(true, encKey, iv, d2d, ct)) return false;
        Bytes hdr; PutVarF(hdr, 1, 1); PutVarF(hdr, 2, 2); PutBytesF(hdr, 5, iv);
        Bytes md; PutVarF(md, 1, 13); PutVarF(md, 2, 1); PutBytesF(hdr, 6, md);
        Bytes hb; PutBytesF(hb, 1, hdr); PutBytesF(hb, 2, ct);
        Bytes sm; PutBytesF(sm, 1, hb); PutBytesF(sm, 2, Hmac(sendHmac, hb));
        return SendRaw(sm);
    }
    bool OpenSecure(const Bytes& frame, Bytes& offline) {
        auto sm = Parse(frame); auto* hb = Get(sm, 1); auto* sig = Get(sm, 2);
        if (!hb || !sig) return false;
        if (!CtEq(Hmac(recvHmac, hb->b), sig->b)) { Log("secure: HMAC mismatch"); return false; }
        auto h = Parse(hb->b); auto* hd = Get(h, 1); auto* body = Get(h, 2); if (!hd || !body) return false;
        auto hv = Parse(hd->b); auto* iv = Get(hv, 5); if (!iv || iv->b.size() != 16) return false;
        Bytes plain; if (!AesCbc(false, decKey, iv->b, body->b, plain)) return false;
        auto d = Parse(plain); auto* m = Get(d, 1); auto* sq = Get(d, 2); if (!m || !sq) return false;
        if (sq->v != ++recvSeq) { Log("secure: sequence %llu, expected %u", (unsigned long long)sq->v, recvSeq); return false; }
        offline = m->b; return true;
    }
    bool SendPayload(const Bytes& sharingFrame) {
        int64_t id = 0; { Bytes r = Rand(8); memcpy(&id, r.data(), 8); id &= 0x7FFFFFFFFFFFFFFF; }
        for (int part = 0; part < 2; part++) {
            Bytes hd; PutVarF(hd, 1, (uint64_t)id); PutVarF(hd, 2, 1); PutVarF(hd, 3, sharingFrame.size());
            Bytes ch; PutVarF(ch, 1, part ? 1 : 0); PutVarF(ch, 2, part ? sharingFrame.size() : 0); if (!part) PutBytesF(ch, 3, sharingFrame); else PutBytesF(ch, 3, Bytes());
            Bytes pt; PutVarF(pt, 1, 1); PutBytesF(pt, 2, hd); PutBytesF(pt, 3, ch);
            if (!SendSecure(Offline(3, 4, pt))) return false;
        }
        return true;
    }
    static Bytes Sharing(int type, int nestedField, const Bytes& nested) {
        Bytes v1; PutVarF(v1, 1, type); if (nestedField) PutBytesF(v1, nestedField, nested);
        Bytes o; PutVarF(o, 1, 1); PutBytesF(o, 2, v1); return o;
    }
};

struct FileJob { std::wstring path; HANDLE h = INVALID_HANDLE_VALUE; uint64_t size = 0, got = 0; std::string name; };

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

void Handle(SOCKET sock, std::string peerAddr) {
    Sess S; S.s = sock; g_active = sock;
    DWORD to = 60000; setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to);
    int nd = 1; setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, (const char*)&nd, sizeof nd);
    int rb = 1 << 20; setsockopt(sock, SOL_SOCKET, SO_RCVBUF, (const char*)&rb, sizeof rb);
    Log("connection from %s", peerAddr.c_str());
    std::wstring peerW = L"A phone";
    Config cfg; { std::lock_guard<std::mutex> l(g_mu); cfg = g_cfg; }
    auto cleanup = [&](bool ok) {
        shutdown(sock, SD_SEND); closesocket(sock); g_active = INVALID_SOCKET;
        std::lock_guard<std::mutex> l(g_mu);
        g_s.busy = false; g_s.pending = false; g_s.peer.clear(); g_s.pin.clear(); g_s.curName.clear(); g_s.total = g_s.got = 0; g_s.bps = 0; Bump();
        Log("connection ended (%s)", ok ? "ok" : "failed");
    };
    Bytes f1, f2, f3, f4;
    if (!S.ReadFrame(f1)) { cleanup(false); return; }
    {
        auto o = Parse(f1); auto* v1 = Get(o, 2);
        if (v1) { auto v = Parse(v1->b); auto* cr = Get(v, 2); if (cr) { auto c = Parse(cr->b); auto* ei = Get(c, 6);
            if (ei && ei->b.size() > 18) { size_t n = ei->b[17]; if (18 + n <= ei->b.size()) peerW = W(std::string((const char*)&ei->b[18], n)); } } }
    }
    { std::lock_guard<std::mutex> l(g_mu); g_s.busy = true; g_s.peer = peerW; Bump(); }
    if (!S.ReadFrame(f2)) { cleanup(false); return; }
    Bytes commitment;
    {
        auto m = Parse(f2); auto* t = Get(m, 1); auto* d = Get(m, 2);
        if (!t || t->v != 2 || !d) { cleanup(false); return; }
        auto ci = Parse(d->b);
        for (auto& x : ci) if (x.f == 3) { auto cc = Parse(x.b); auto* cipher = Get(cc, 1); auto* cm = Get(cc, 2); if (cipher && cm && cipher->v == 100) commitment = cm->b; }
        if (commitment.size() != 64) { cleanup(false); return; }
    }
    BCRYPT_KEY_HANDLE kp = nullptr; BCryptGenerateKeyPair(g_ecdh, &kp, 256, 0); BCryptFinalizeKeyPair(kp, 0);
    Bytes blob(8 + 64); ULONG got = 0; BCryptExportKey(kp, nullptr, BCRYPT_ECCPUBLIC_BLOB, blob.data(), (ULONG)blob.size(), &got, 0);
    Bytes serverInit;
    {
        Bytes gk, ec; PutBytesF(ec, 1, ToSigned(&blob[8])); PutBytesF(ec, 2, ToSigned(&blob[8 + 32]));
        PutVarF(gk, 1, 1); PutBytesF(gk, 2, ec);
        Bytes si; PutVarF(si, 1, 1); PutBytesF(si, 2, Rand(32)); PutVarF(si, 3, 100); PutBytesF(si, 4, gk);
        PutVarF(serverInit, 1, 3); PutBytesF(serverInit, 2, si);
    }
    if (!S.SendRaw(serverInit)) { BCryptDestroyKey(kp); cleanup(false); return; }
    if (!S.ReadFrame(f3)) { BCryptDestroyKey(kp); cleanup(false); return; }
    if (!CtEq(Sha(g_sha512, 64, f3), commitment)) { Log("ClientFinish commitment mismatch"); BCryptDestroyKey(kp); cleanup(false); return; }
    Bytes dhs;
    {
        auto m = Parse(f3); auto* d = Get(m, 2); auto cf = d ? Parse(d->b) : std::vector<Fld>(); auto* pk = Get(cf, 1);
        auto gk = pk ? Parse(pk->b) : std::vector<Fld>(); auto* ecb = Get(gk, 2); auto ec = ecb ? Parse(ecb->b) : std::vector<Fld>();
        auto* x = Get(ec, 1); auto* y = Get(ec, 2);
        if (!x || !y) { BCryptDestroyKey(kp); cleanup(false); return; }
        Bytes pb(8, 0); ((ULONG*)pb.data())[0] = BCRYPT_ECDH_PUBLIC_P256_MAGIC; ((ULONG*)pb.data())[1] = 32;
        Bytes X = To32(x->b), Y = To32(y->b); pb.insert(pb.end(), X.begin(), X.end()); pb.insert(pb.end(), Y.begin(), Y.end());
        BCRYPT_KEY_HANDLE peer = nullptr; BCRYPT_SECRET_HANDLE sec = nullptr;
        if (BCryptImportKeyPair(g_ecdh, nullptr, BCRYPT_ECCPUBLIC_BLOB, &peer, pb.data(), (ULONG)pb.size(), 0) < 0) { BCryptDestroyKey(kp); cleanup(false); return; }
        BCryptSecretAgreement(kp, peer, &sec, 0);
        dhs.assign(32, 0); ULONG n = 0; BCryptDeriveKey(sec, BCRYPT_KDF_RAW_SECRET, nullptr, dhs.data(), 32, &n, 0);
        std::reverse(dhs.begin(), dhs.end());  // CNG gives the raw secret little-endian; UKEY2 wants big-endian X (checked against a real phone)
        BCryptDestroySecret(sec); BCryptDestroyKey(peer);
    }
    BCryptDestroyKey(kp);
    Bytes Sx = Sha(g_sha256, 32, dhs), info = f2; info.insert(info.end(), serverInit.begin(), serverInit.end());
    Bytes authKey = Hkdf(Sx, Str("UKEY2 v1 auth"), info), nextSec = Hkdf(Sx, Str("UKEY2 v1 next"), info);
    Bytes d2dSalt = Sha(g_sha256, 32, Str("D2D")), smSalt = Sha(g_sha256, 32, Str("SecureMessage"));
    Bytes dClient = Hkdf(nextSec, d2dSalt, Str("client")), dServer = Hkdf(nextSec, d2dSalt, Str("server"));
    S.decKey = Hkdf(dClient, smSalt, Str("ENC:2")); S.recvHmac = Hkdf(dClient, smSalt, Str("SIG:1"));
    S.encKey = Hkdf(dServer, smSalt, Str("ENC:2")); S.sendHmac = Hkdf(dServer, smSalt, Str("SIG:1"));
    {
        int hash = 0, mult = 1;
        for (uint8_t b : authKey) { int s8 = (int8_t)b; hash = (hash + s8 * mult) % 9973; mult = (mult * 31) % 9973; }
        wchar_t pin[8]; swprintf(pin, 8, L"%04d", abs(hash));
        std::lock_guard<std::mutex> l(g_mu); g_s.pin = pin; Bump();
    }
    if (!S.ReadFrame(f4)) { cleanup(false); return; }
    {
        Bytes os; PutVarF(os, 1, 3); Bytes cr; PutVarF(cr, 1, 0); PutVarF(cr, 3, 1); PutBytesF(cr, 4, os);
        if (!S.SendRaw(Sess::Offline(2, 3, cr))) { cleanup(false); return; }
        Bytes pke; PutBytesF(pke, 1, Rand(72)); PutBytesF(pke, 2, Rand(6));
        if (!S.SendPayload(Sess::Sharing(3, 4, pke))) { cleanup(false); return; }
    }
    std::map<int64_t, Bytes> bytesBuf;
    std::map<int64_t, int> textIds;
    std::map<int64_t, FileJob> files;
    uint64_t grandTotal = 0, grandGot = 0; ULONGLONG t0 = 0;
    std::atomic<bool> stop{false};
    std::thread ka([&] { while (!stop) { for (int i = 0; i < 100 && !stop; i++) Sleep(100); if (!stop) { Bytes k; PutVarF(k, 1, 1); S.SendSecure(Sess::Offline(5, 6, k)); } } });
    bool ok = false;
    auto disconnect = [&] { S.SendSecure(Sess::Offline(6, 7, Bytes())); };
    for (;;) {
        if (g_stop) break;
        Bytes fr; if (!S.ReadFrame(fr)) { Log("connection closed or timed out"); break; }
        Bytes off; if (!S.OpenSecure(fr, off)) break;
        auto o = Parse(off); auto* v1b = Get(o, 2); if (!v1b) continue; auto v1 = Parse(v1b->b); auto* ty = Get(v1, 1); int type = ty ? (int)ty->v : 0;
        if (type == 5) { Bytes k; PutVarF(k, 1, 1); S.SendSecure(Sess::Offline(5, 6, k)); continue; }
        if (type == 6) { ok = true; break; }
        if (type != 3) continue;
        auto* ptb = Get(v1, 4); if (!ptb) continue; auto pt = Parse(ptb->b);
        auto* ph = Get(pt, 2); auto* pc = Get(pt, 3); auto* pkt = Get(pt, 1);
        if (!pkt || pkt->v != 1 || !ph || !pc) continue;
        auto hd = Parse(ph->b); auto ch = Parse(pc->b);
        int64_t id = (int64_t)(Get(hd, 1) ? Get(hd, 1)->v : 0); int ptype = (int)(Get(hd, 2) ? Get(hd, 2)->v : 0);
        int flags = (int)(Get(ch, 1) ? Get(ch, 1)->v : 0); uint64_t offv = Get(ch, 2) ? Get(ch, 2)->v : 0; Bytes body = Get(ch, 3) ? Get(ch, 3)->b : Bytes();
        if (ptype == 2) {  // a file
            auto it = files.find(id); if (it == files.end()) break;
            FileJob& j = it->second;
            if (offv != j.got) { Log("file chunk offset mismatch"); break; }
            if (!body.empty()) {
                DWORD w = 0; if (!WriteFile(j.h, body.data(), (DWORD)body.size(), &w, nullptr) || w != body.size()) { Log("write failed"); break; }
                j.got += body.size(); grandGot += body.size();
                std::lock_guard<std::mutex> l(g_mu);
                g_s.got = grandGot; g_s.curName = W(j.name);
                double secs = (GetTickCount64() - t0) / 1000.0; g_s.bps = secs > 0.2 ? grandGot / secs : 0; Bump();
            }
            if (flags & 1) {
                CloseHandle(j.h); j.h = INVALID_HANDLE_VALUE;
                Finish(true, W(j.name), j.path, j.size); Event(L"Received " + W(j.name));
                files.erase(it);
                if (files.empty() && textIds.empty()) { disconnect(); ok = true; break; }
            }
            continue;
        }
        Bytes& buf = bytesBuf[id];
        if (offv != buf.size()) break;
        buf.insert(buf.end(), body.begin(), body.end());
        if (!(flags & 1)) continue;
        Bytes full = std::move(buf); bytesBuf.erase(id);
        if (textIds.count(id)) {
            textIds.erase(id);
            while (!full.empty() && full.back() == 0x10) full.pop_back();
            std::wstring wt = W(std::string((const char*)full.data(), full.size()));
            Log("text received: %zu bytes", full.size());
            if (OpenClipboard(nullptr)) {
                EmptyClipboard(); HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, (wt.size() + 1) * 2); void* p = GlobalLock(g); memcpy(p, wt.c_str(), (wt.size() + 1) * 2); GlobalUnlock(g);
                SetClipboardData(CF_UNICODETEXT, g); CloseClipboard();
            }
            std::wstring pv = wt.substr(0, 40); for (auto& c : pv) if (c == L'\n' || c == L'\r') c = L' ';
            Finish(true, L"Text: " + pv, L"", wt.size()); Event(L"Text copied to the clipboard");
            if (files.empty() && textIds.empty()) { disconnect(); ok = true; break; }
            continue;
        }
        auto fm = Parse(full); auto* fv1b = Get(fm, 2); if (!fv1b) continue; auto fv1 = Parse(fv1b->b); auto* fty = Get(fv1, 1); int ft = fty ? (int)fty->v : 0;
        if (ft == 3) {  // the phone's paired-key frame: answer "unable" (no Google account here)
            Bytes r; PutVarF(r, 1, 3); if (!S.SendPayload(Sess::Sharing(4, 5, r))) break;
        } else if (ft == 6) { Log("phone cancelled"); break;
        } else if (ft == 1) {  // Introduction: what the phone wants to send
            auto* ib = Get(fv1, 2); auto intro = ib ? Parse(ib->b) : std::vector<Fld>();
            struct F { std::string name; uint64_t size; int64_t pid; }; std::vector<F> offered; std::vector<std::pair<int64_t, int>> texts;
            for (auto& x : intro) {
                if (x.f == 1) { auto m = Parse(x.b); offered.push_back({Get(m, 1) ? std::string((char*)Get(m, 1)->b.data(), Get(m, 1)->b.size()) : "file", Get(m, 4) ? Get(m, 4)->v : 0, (int64_t)(Get(m, 3) ? Get(m, 3)->v : 0)}); }
                else if (x.f == 2) { auto m = Parse(x.b); texts.push_back({(int64_t)(Get(m, 4) ? Get(m, 4)->v : 0), (int)(Get(m, 5) ? Get(m, 5)->v : 0)}); }
            }
            uint64_t total = 0; for (auto& f : offered) total += f.size;
            Log("introduction: %zu files, %zu texts, %llu bytes", offered.size(), texts.size(), (unsigned long long)total);
            auto refuse = [&](int status) { Bytes r; PutVarF(r, 1, status); S.SendPayload(Sess::Sharing(2, 3, r)); disconnect(); };
            if ((offered.empty() && texts.empty()) || (!offered.empty() && !texts.empty())) { refuse(4); break; }
            // the consent: the user decides in the bar (or it is automatic)
            bool accept = cfg.autoAccept;
            if (!accept) {
                std::wstring what = !texts.empty() ? L"a text" : offered.size() == 1 ? W(offered[0].name) + L" (" + Size(total) + L")" : std::to_wstring(offered.size()) + L" files (" + Size(total) + L")";
                std::unique_lock<std::mutex> l(g_mu);
                g_s.pending = true; g_s.pendText = peerW + L" wants to send " + what; g_answer = 0; Bump();
                g_cv.wait_for(l, std::chrono::seconds(40), [] { return g_answer != 0 || g_stop.load(); });
                accept = g_answer == 1; g_s.pending = false; Bump();
            }
            Log("consent: %s", accept ? "accepted" : "declined or timed out");
            if (!accept) { Log("declined"); refuse(2); break; }
            { Config c2; { std::lock_guard<std::mutex> l(g_mu); c2 = g_cfg; } cfg = c2; }
            if (!offered.empty()) {
                SHCreateDirectoryExW(nullptr, cfg.dir.c_str(), nullptr);
                ULARGE_INTEGER freeB{}; if (GetDiskFreeSpaceExW(cfg.dir.c_str(), &freeB, nullptr, nullptr) && freeB.QuadPart < total + (64ull << 20)) { refuse(3); break; }
                bool any = false;
                for (auto& f : offered) {
                    FileJob j; j.name = f.name; j.size = f.size; j.path = CleanName(cfg.dir, f.name);
                    j.h = CreateFileW(j.path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
                    if (j.h == INVALID_HANDLE_VALUE) continue;
                    files[f.pid] = j; any = true;
                    if (f.size == 0) { CloseHandle(files[f.pid].h); Finish(true, W(f.name), j.path, 0); files.erase(f.pid); }
                }
                if (!any && files.empty()) { refuse(1 + 2); break; }
            }
            for (auto& t : texts) textIds[t.first] = t.second;
            grandTotal = total; grandGot = 0; t0 = GetTickCount64();
            { std::lock_guard<std::mutex> l(g_mu); g_s.total = total; g_s.got = 0; g_s.bps = 0; Bump(); }
            Bytes r; PutVarF(r, 1, 1);
            if (!S.SendPayload(Sess::Sharing(2, 3, r))) break;
            if (files.empty() && textIds.empty()) { disconnect(); ok = true; break; }
        }
    }
    stop = true;
    if (ka.joinable()) ka.join();
    for (auto& kv : files) if (kv.second.h != INVALID_HANDLE_VALUE) {
        CloseHandle(kv.second.h); DeleteFileW(kv.second.path.c_str());
        Finish(false, W(kv.second.name), L"", kv.second.size);
    }
    cleanup(ok);
}

// ------------------------------------------------------------------------------------------------------------- mDNS
Bytes DnsName(const std::string& n) {
    Bytes o; size_t i = 0;
    while (i < n.size()) { size_t j = n.find('.', i); if (j == std::string::npos) j = n.size(); o.push_back((uint8_t)(j - i)); o.insert(o.end(), n.begin() + i, n.begin() + j); i = j + 1; }
    o.push_back(0); return o;
}
void P16(Bytes& o, uint16_t v) { o.push_back(v >> 8); o.push_back(v & 255); }
void P32(Bytes& o, uint32_t v) { P16(o, v >> 16); P16(o, v & 0xFFFF); }
void Rec(Bytes& o, const std::string& name, uint16_t type, uint16_t cls, uint32_t ttl, const Bytes& rd) {
    Bytes n = DnsName(name); o.insert(o.end(), n.begin(), n.end()); P16(o, type); P16(o, cls); P32(o, ttl); P16(o, (uint16_t)rd.size()); o.insert(o.end(), rd.begin(), rd.end());
}
std::string Lower(std::string s) { for (auto& c : s) c = (char)tolower((unsigned char)c); return s; }

uint32_t LanIp() {  // the address the default route would use
    uint32_t ip = 0;
    SOCKET t = socket(AF_INET, SOCK_DGRAM, 0); if (t == INVALID_SOCKET) return 0;
    sockaddr_in d{}; d.sin_family = AF_INET; d.sin_port = htons(53); d.sin_addr.s_addr = inet_addr("1.1.1.1");
    if (connect(t, (sockaddr*)&d, sizeof d) == 0) { sockaddr_in me{}; int l = sizeof me; getsockname(t, (sockaddr*)&me, &l); ip = me.sin_addr.s_addr; }
    closesocket(t); return ip;
}

void MdnsLoop(std::string inst, std::string host, uint16_t port, std::string txtN) {
    const std::string svc = "_FC9F5ED42C8A._tcp.local";
    SOCKET u = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (u == INVALID_SOCKET) return;
    int one = 1; setsockopt(u, SOL_SOCKET, SO_REUSEADDR, (const char*)&one, sizeof one);
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons(5353); a.sin_addr.s_addr = INADDR_ANY;
    if (bind(u, (sockaddr*)&a, sizeof a) != 0) { Log("mDNS: cannot bind UDP 5353 (%d)", WSAGetLastError()); closesocket(u); return; }
    int ttl = 255; setsockopt(u, IPPROTO_IP, IP_MULTICAST_TTL, (const char*)&ttl, sizeof ttl);
    DWORD to = 1000; setsockopt(u, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to);
    sockaddr_in dst{}; dst.sin_family = AF_INET; dst.sin_port = htons(5353); dst.sin_addr.s_addr = inet_addr("224.0.0.251");
    uint32_t ip = 0;
    auto join = [&](uint32_t newIp) {
        if (ip) { ip_mreq o{}; o.imr_multiaddr.s_addr = inet_addr("224.0.0.251"); o.imr_interface.s_addr = ip; setsockopt(u, IPPROTO_IP, IP_DROP_MEMBERSHIP, (const char*)&o, sizeof o); }
        ip = newIp; if (!ip) return;
        ip_mreq m{}; m.imr_multiaddr.s_addr = inet_addr("224.0.0.251"); m.imr_interface.s_addr = ip;
        setsockopt(u, IPPROTO_IP, IP_ADD_MEMBERSHIP, (const char*)&m, sizeof m);
        in_addr ifa; ifa.s_addr = ip; setsockopt(u, IPPROTO_IP, IP_MULTICAST_IF, (const char*)&ifa, sizeof ifa);
    };
    auto announce = [&](uint32_t ttlv) {
        if (!ip) return;
        Bytes r; P16(r, 0); P16(r, 0x8400); P16(r, 0); P16(r, 4); P16(r, 0); P16(r, 0);
        Rec(r, svc, 12, 1, ttlv ? 4500 : 0, DnsName(inst));
        Bytes srv; P16(srv, 0); P16(srv, 0); P16(srv, port); Bytes hn = DnsName(host); srv.insert(srv.end(), hn.begin(), hn.end());
        Rec(r, inst, 33, 0x8001, ttlv ? 120 : 0, srv);
        std::string kv = "n=" + txtN; Bytes txt; txt.push_back((uint8_t)kv.size()); txt.insert(txt.end(), kv.begin(), kv.end());
        Rec(r, inst, 16, 0x8001, ttlv ? 4500 : 0, txt);
        Bytes ab(4); memcpy(ab.data(), &ip, 4); Rec(r, host, 1, 0x8001, ttlv ? 120 : 0, ab);
        sendto(u, (const char*)r.data(), (int)r.size(), 0, (sockaddr*)&dst, sizeof dst);
    };
    join(LanIp()); announce(1); Sleep(200); announce(1);
    ULONGLONG last = GetTickCount64();
    const std::string ls = Lower(svc), li = Lower(inst), lh = Lower(host);
    while (!g_stop) {
        uint8_t buf[2048]; sockaddr_in from{}; int fl = sizeof from;
        int n = recvfrom(u, (char*)buf, sizeof buf, 0, (sockaddr*)&from, &fl);
        if (GetTickCount64() - last > 10000) {  // re-announce, and follow the Wi-Fi if it changed network
            uint32_t now = LanIp(); if (now != ip) join(now);
            announce(1); last = GetTickCount64();
        }
        if (n < 12 || (buf[2] & 0x80)) continue;
        int qd = buf[4] << 8 | buf[5]; size_t p = 12; bool hit = false;
        for (int q = 0; q < qd && p < (size_t)n; q++) {
            std::string nm; while (p < (size_t)n && buf[p]) { if ((buf[p] & 0xC0) == 0xC0) { p++; break; } size_t l = buf[p++]; if (p + l > (size_t)n) break; nm.append((char*)buf + p, l); nm += '.'; p += l; }
            p++; p += 4; if (!nm.empty()) nm.pop_back(); nm = Lower(nm);
            if (nm == ls || nm == li || nm == lh) hit = true;
        }
        if (hit) { announce(1); last = GetTickCount64(); }
    }
    announce(0);  // goodbye
    closesocket(u);
}

void AcceptLoop() {
    while (!g_stop) {
        sockaddr_in from{}; int fl = sizeof from; SOCKET c = accept(g_listen, (sockaddr*)&from, &fl);
        if (c == INVALID_SOCKET) { if (g_stop) break; Sleep(100); continue; }
        bool busy; { std::lock_guard<std::mutex> l(g_mu); busy = g_s.busy; if (!busy) g_s.busy = true; }
        if (busy) { closesocket(c); continue; }
        std::string pa = inet_ntoa(from.sin_addr);
        std::thread([c, pa] { Handle(c, pa); }).detach();
    }
}

}  // namespace

// ------------------------------------------------------------------------------------------------------------ public
void Configure(const Config& c) {
    std::lock_guard<std::mutex> l(g_mu);
    g_cfg = c;
}

void Start(const Config& c) {
    if (g_running.exchange(true)) { Configure(c); return; }
    { std::lock_guard<std::mutex> l(g_mu); g_cfg = c; g_s.on = true; g_s.listening = false; g_s.err.clear(); Bump(); }
    g_stop = false;
    WSADATA w; WSAStartup(MAKEWORD(2, 2), &w); CryptoInit();
    char hostc[256] = "PC"; gethostname(hostc, sizeof hostc);
    std::string name = U8(c.name.empty() ? L"FrameShell Drop" : c.name);
    if (name.size() > 60) name.resize(60);
    Bytes ei; ei.push_back(0x06); Bytes salt = Rand(16); ei.insert(ei.end(), salt.begin(), salt.end());
    ei.push_back((uint8_t)name.size()); ei.insert(ei.end(), name.begin(), name.end());
    std::string txtN = B64Url(ei);
    Bytes in; in.push_back(0x23); { static const char* al = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"; Bytes r = Rand(4); for (auto ch : r) in.push_back((uint8_t)al[ch % 62]); }
    in.push_back(0xFC); in.push_back(0x9F); in.push_back(0x5E); in.push_back(0); in.push_back(0);
    std::string inst = B64Url(in) + "._FC9F5ED42C8A._tcp.local", host = std::string(hostc) + ".local";
    g_listen = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    int port = 47700; bool bound = false;
    for (; port < 47710; port++) {
        sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons((uint16_t)port); a.sin_addr.s_addr = INADDR_ANY;
        if (bind(g_listen, (sockaddr*)&a, sizeof a) == 0 && listen(g_listen, 4) == 0) { bound = true; break; }
        closesocket(g_listen); g_listen = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    }
    if (!bound) {
        closesocket(g_listen); g_listen = INVALID_SOCKET; g_running = false;
        std::lock_guard<std::mutex> l(g_mu); g_s.on = false; g_s.err = L"No free port for FrameShell Drop"; Bump(); return;
    }
    Log("listening on TCP %d as '%s'", port, name.c_str());
    { std::lock_guard<std::mutex> l(g_mu); g_s.listening = true; Bump(); }
    g_tAccept = std::thread(AcceptLoop);
    g_tMdns = std::thread(MdnsLoop, inst, host, (uint16_t)port, txtN);
}

void Stop() {
    if (!g_running.exchange(false)) return;
    g_stop = true;
    { std::lock_guard<std::mutex> l(g_mu); g_answer = 2; }
    g_cv.notify_all();
    if (g_listen != INVALID_SOCKET) { closesocket(g_listen); g_listen = INVALID_SOCKET; }
    SOCKET a = g_active.load(); if (a != INVALID_SOCKET) shutdown(a, SD_BOTH);
    if (g_tAccept.joinable()) g_tAccept.join();
    if (g_tMdns.joinable()) g_tMdns.join();
    std::lock_guard<std::mutex> l(g_mu); g_s.on = false; g_s.listening = false; g_s.pending = false; Bump();
}

Snapshot Snap() { std::lock_guard<std::mutex> l(g_mu); return g_s; }

void Answer(bool accept) {
    { std::lock_guard<std::mutex> l(g_mu); g_answer = accept ? 1 : 2; }
    g_cv.notify_all();
}

std::vector<std::wstring> TakeEvents() { std::lock_guard<std::mutex> l(g_mu); auto e = std::move(g_events); g_events.clear(); return e; }

}  // namespace fsdrop
