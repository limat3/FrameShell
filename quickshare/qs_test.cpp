// Quick Share receiver test: advertises this PC over mDNS, accepts one phone at a time, runs the UKEY2 handshake, prints the
// 4-digit PIN (it must match the phone's), then auto-accepts files into %USERPROFILE%\Downloads\FrameShell-QS-test.
// Usage: qs_test.exe [le=0|1] [port]    le=1 (default) reverses the CNG raw ECDH secret; try le=0 if the PINs differ.
// Based on NOTES.md in this folder. Test tool only: it accepts every transfer without asking.
#define _WIN32_WINNT 0x0A00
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
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>

#ifndef BCRYPT_KDF_RAW_SECRET
#define BCRYPT_KDF_RAW_SECRET L"TRUNCATE"
#endif

typedef std::vector<uint8_t> Bytes;
static std::mutex g_logMu;
static FILE* g_logf = nullptr;
static void Log(const char* fmt, ...) {
    char b[1024];
    va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
    std::lock_guard<std::mutex> l(g_logMu);
    SYSTEMTIME t; GetLocalTime(&t);
    printf("%02d:%02d:%02d.%03d %s\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, b); fflush(stdout);
    if (g_logf) { fprintf(g_logf, "%02d:%02d:%02d.%03d %s\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, b); fflush(g_logf); }
}
static std::string Hex(const Bytes& b, size_t max = 48) {
    static const char* d = "0123456789abcdef"; std::string s;
    for (size_t i = 0; i < b.size() && i < max; i++) { s += d[b[i] >> 4]; s += d[b[i] & 15]; }
    if (b.size() > max) s += "..";
    return s;
}

// ---------------------------------------------------------------------------------------------------------- protobuf
static void PutVar(Bytes& o, uint64_t v) { while (v >= 0x80) { o.push_back((uint8_t)(v | 0x80)); v >>= 7; } o.push_back((uint8_t)v); }
static void PutVarF(Bytes& o, int f, uint64_t v) { PutVar(o, (uint64_t)f << 3); PutVar(o, v); }
static void PutBytesF(Bytes& o, int f, const Bytes& b) { PutVar(o, ((uint64_t)f << 3) | 2); PutVar(o, b.size()); o.insert(o.end(), b.begin(), b.end()); }
static void PutBytesF(Bytes& o, int f, const std::string& s) { PutBytesF(o, f, Bytes(s.begin(), s.end())); }

struct Fld { int f = 0, wt = 0; uint64_t v = 0; Bytes b; };
static bool ReadVar(const Bytes& d, size_t& p, uint64_t& v) {
    v = 0; int sh = 0;
    while (p < d.size() && sh < 70) { uint8_t c = d[p++]; v |= (uint64_t)(c & 0x7F) << sh; if (!(c & 0x80)) return true; sh += 7; }
    return false;
}
static std::vector<Fld> Parse(const Bytes& d) {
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
static const Fld* Get(const std::vector<Fld>& v, int f) { for (auto& x : v) if (x.f == f) return &x; return nullptr; }

// -------------------------------------------------------------------------------------------------------------- crypto
static BCRYPT_ALG_HANDLE g_sha256, g_sha512, g_hmac, g_aes, g_ecdh;
static void CryptoInit() {
    BCryptOpenAlgorithmProvider(&g_sha256, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
    BCryptOpenAlgorithmProvider(&g_sha512, BCRYPT_SHA512_ALGORITHM, nullptr, 0);
    BCryptOpenAlgorithmProvider(&g_hmac, BCRYPT_SHA256_ALGORITHM, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG);
    BCryptOpenAlgorithmProvider(&g_aes, BCRYPT_AES_ALGORITHM, nullptr, 0);
    BCryptSetProperty(g_aes, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_CBC, sizeof(BCRYPT_CHAIN_MODE_CBC), 0);
    BCryptOpenAlgorithmProvider(&g_ecdh, BCRYPT_ECDH_P256_ALGORITHM, nullptr, 0);
}
static Bytes Rand(size_t n) { Bytes b(n); BCryptGenRandom(nullptr, b.data(), (ULONG)n, BCRYPT_USE_SYSTEM_PREFERRED_RNG); return b; }
static Bytes Sha(BCRYPT_ALG_HANDLE a, size_t outLen, const Bytes& d) { Bytes o(outLen); BCryptHash(a, nullptr, 0, (PUCHAR)d.data(), (ULONG)d.size(), o.data(), (ULONG)outLen); return o; }
static Bytes Hmac(const Bytes& key, const Bytes& d) { Bytes o(32); BCryptHash(g_hmac, (PUCHAR)key.data(), (ULONG)key.size(), (PUCHAR)d.data(), (ULONG)d.size(), o.data(), 32); return o; }
static Bytes Str(const char* s) { return Bytes(s, s + strlen(s)); }
static Bytes Hkdf(const Bytes& ikm, const Bytes& salt, const Bytes& info) { Bytes prk = Hmac(salt, ikm); Bytes m = info; m.push_back(1); return Hmac(prk, m); }
static bool CtEq(const Bytes& a, const Bytes& b) { if (a.size() != b.size()) return false; uint8_t x = 0; for (size_t i = 0; i < a.size(); i++) x |= a[i] ^ b[i]; return x == 0; }

static bool AesCbc(bool enc, const Bytes& key, const Bytes& iv, const Bytes& in, Bytes& out) {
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

// signed big-endian (Java BigInteger.toByteArray) <-> fixed 32 bytes
static Bytes ToSigned(const uint8_t* v32) {
    size_t i = 0; while (i < 31 && v32[i] == 0) i++;
    Bytes o; if (v32[i] & 0x80) o.push_back(0); o.insert(o.end(), v32 + i, v32 + 32); return o;
}
static Bytes To32(const Bytes& s) { Bytes o(32, 0); if (s.size() >= 32) std::copy(s.end() - 32, s.end(), o.begin()); else std::copy(s.begin(), s.end(), o.begin() + (32 - s.size())); return o; }

// --------------------------------------------------------------------------------------------------------------- utils
static std::string B64Url(const Bytes& d) {
    static const char* t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_"; std::string o;
    size_t i = 0;
    for (; i + 2 < d.size(); i += 3) { uint32_t v = d[i] << 16 | d[i + 1] << 8 | d[i + 2]; o += t[v >> 18]; o += t[(v >> 12) & 63]; o += t[(v >> 6) & 63]; o += t[v & 63]; }
    if (i + 1 == d.size()) { uint32_t v = d[i] << 16; o += t[v >> 18]; o += t[(v >> 12) & 63]; }
    else if (i + 2 == d.size()) { uint32_t v = d[i] << 16 | d[i + 1] << 8; o += t[v >> 18]; o += t[(v >> 12) & 63]; o += t[(v >> 6) & 63]; }
    return o;
}
static std::wstring W(const std::string& s) { if (s.empty()) return L""; int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), 0, 0); std::wstring w(n, 0); MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n); return w; }
static std::string U8(const std::wstring& w) { if (w.empty()) return ""; int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), 0, 0, 0, 0); std::string s(n, 0); WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &s[0], n, 0, 0); return s; }

static bool g_le = true;
static std::wstring g_outDir;
static std::string g_deviceName;

// ------------------------------------------------------------------------------------------------------------ session
struct Sess {
    SOCKET s = INVALID_SOCKET;
    Bytes encKey, sendHmac, decKey, recvHmac;
    uint32_t sendSeq = 0, recvSeq = 0;
    std::mutex sendMu;
    bool secure = false;

    bool RecvAll(uint8_t* p, size_t n) { while (n) { int r = recv(s, (char*)p, (int)n, 0); if (r <= 0) return false; p += r; n -= r; } return true; }
    bool ReadFrame(Bytes& out) {
        uint8_t h[4]; if (!RecvAll(h, 4)) return false;
        uint32_t n = (uint32_t)h[0] << 24 | h[1] << 16 | h[2] << 8 | h[3];
        if (n > 5u * 1024 * 1024) { Log("frame too long: %u", n); return false; }
        out.resize(n); return n == 0 || RecvAll(out.data(), n);
    }
    bool SendRaw(const Bytes& d) {
        Bytes f; f.push_back((uint8_t)(d.size() >> 24)); f.push_back((uint8_t)(d.size() >> 16)); f.push_back((uint8_t)(d.size() >> 8)); f.push_back((uint8_t)d.size());
        f.insert(f.end(), d.begin(), d.end());
        size_t o = 0; while (o < f.size()) { int r = send(s, (const char*)f.data() + o, (int)(f.size() - o), 0); if (r <= 0) return false; o += r; }
        return true;
    }
    // an OfflineFrame carrying a V1Frame body (type + one nested message)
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
        if (!hb || !sig) { Log("secure: missing parts"); return false; }
        if (!CtEq(Hmac(recvHmac, hb->b), sig->b)) { Log("secure: HMAC mismatch (keys swapped?)"); return false; }
        auto h = Parse(hb->b); auto* hd = Get(h, 1); auto* body = Get(h, 2); if (!hd || !body) { Log("secure: no header/body"); return false; }
        auto hv = Parse(hd->b); auto* iv = Get(hv, 5); if (!iv || iv->b.size() != 16) { Log("secure: bad iv"); return false; }
        Bytes plain; if (!AesCbc(false, decKey, iv->b, body->b, plain)) { Log("secure: decrypt failed"); return false; }
        auto d = Parse(plain); auto* m = Get(d, 1); auto* sq = Get(d, 2); if (!m || !sq) { Log("secure: bad D2D: %s", Hex(plain).c_str()); return false; }
        if (sq->v != ++recvSeq) { Log("secure: sequence %llu expected %u", (unsigned long long)sq->v, recvSeq); return false; }
        Log("<- secure frame seq %llu: %s", (unsigned long long)sq->v, Hex(m->b, 64).c_str());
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

static std::wstring CleanName(std::string n) {
    size_t sl = n.find_last_of("/\\"); if (sl != std::string::npos) n = n.substr(sl + 1);
    for (auto& c : n) if ((unsigned char)c < 32 || strchr("<>:\"|?*", c)) c = '_';
    while (!n.empty() && (n.back() == '.' || n.back() == ' ')) n.pop_back();
    if (n.empty()) n = "file";
    std::wstring w = W(n);
    std::wstring base = w, ext; size_t dot = w.find_last_of(L'.'); if (dot != std::wstring::npos && dot > 0) { base = w.substr(0, dot); ext = w.substr(dot); }
    std::wstring p = g_outDir + L"\\" + w;
    for (int i = 1; GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES && i < 1000; i++) p = g_outDir + L"\\" + base + L" (" + std::to_wstring(i) + L")" + ext;
    return p;
}

static void Handle(SOCKET sock, std::string peerAddr) {
    Sess S; S.s = sock;
    DWORD to = 60000; setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to);
    int nd = 1; setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, (const char*)&nd, sizeof nd);
    Log("== connection from %s", peerAddr.c_str());
    Bytes f1, f2, f3, f4;
    // 1. ConnectionRequest
    if (!S.ReadFrame(f1)) { Log("no ConnectionRequest"); closesocket(sock); return; }
    std::string peerName = "?";
    {
        auto o = Parse(f1); auto* v1 = Get(o, 2);
        if (v1) { auto v = Parse(v1->b); auto* cr = Get(v, 2); if (cr) { auto c = Parse(cr->b); auto* ei = Get(c, 6); if (ei && ei->b.size() > 18) { size_t n = ei->b[17]; if (18 + n <= ei->b.size()) peerName.assign((const char*)&ei->b[18], n); }
            Log("ConnectionRequest from '%s' (endpoint_info %zu bytes)", peerName.c_str(), ei ? ei->b.size() : 0); } else Log("first frame is not a ConnectionRequest: %s", Hex(f1).c_str()); }
    }
    // 2. ClientInit
    if (!S.ReadFrame(f2)) { Log("no ClientInit"); closesocket(sock); return; }
    Bytes commitment;
    {
        auto m = Parse(f2); auto* t = Get(m, 1); auto* d = Get(m, 2);
        if (!t || t->v != 2 || !d) { Log("not a ClientInit: %s", Hex(f2).c_str()); closesocket(sock); return; }
        auto ci = Parse(d->b);
        for (auto& x : ci) if (x.f == 3) { auto cc = Parse(x.b); auto* cipher = Get(cc, 1); auto* cm = Get(cc, 2); if (cipher && cm && cipher->v == 100) commitment = cm->b; }
        auto* np = Get(ci, 4);
        Log("ClientInit: version=%llu commitment=%zu bytes next_protocol=%.*s", (unsigned long long)(Get(ci, 1) ? Get(ci, 1)->v : 0), commitment.size(), np ? (int)np->b.size() : 0, np ? (const char*)np->b.data() : "");
        if (commitment.size() != 64) { Log("no P256_SHA512 commitment"); closesocket(sock); return; }
    }
    // 3. ServerInit
    BCRYPT_KEY_HANDLE kp = nullptr; BCryptGenerateKeyPair(g_ecdh, &kp, 256, 0); BCryptFinalizeKeyPair(kp, 0);
    Bytes blob(8 + 64); ULONG got = 0; BCryptExportKey(kp, nullptr, BCRYPT_ECCPUBLIC_BLOB, blob.data(), (ULONG)blob.size(), &got, 0);
    Bytes serverInit;
    {
        Bytes gk, ec; PutBytesF(ec, 1, ToSigned(&blob[8])); PutBytesF(ec, 2, ToSigned(&blob[8 + 32]));
        PutVarF(gk, 1, 1); PutBytesF(gk, 2, ec);
        Bytes si; PutVarF(si, 1, 1); PutBytesF(si, 2, Rand(32)); PutVarF(si, 3, 100); PutBytesF(si, 4, gk);
        PutVarF(serverInit, 1, 3); PutBytesF(serverInit, 2, si);
    }
    if (!S.SendRaw(serverInit)) { Log("send ServerInit failed"); closesocket(sock); return; }
    Log("sent ServerInit");
    // 4. ClientFinish
    if (!S.ReadFrame(f3)) { Log("no ClientFinish"); closesocket(sock); return; }
    if (!CtEq(Sha(g_sha512, 64, f3), commitment)) { Log("ClientFinish commitment MISMATCH"); closesocket(sock); return; }
    Log("ClientFinish commitment OK");
    Bytes dhs;
    {
        auto m = Parse(f3); auto* d = Get(m, 2); auto cf = d ? Parse(d->b) : std::vector<Fld>(); auto* pk = Get(cf, 1);
        auto gk = pk ? Parse(pk->b) : std::vector<Fld>(); auto* ecb = Get(gk, 2); auto ec = ecb ? Parse(ecb->b) : std::vector<Fld>();
        auto* x = Get(ec, 1); auto* y = Get(ec, 2);
        if (!x || !y) { Log("bad ClientFinish key"); closesocket(sock); return; }
        Bytes pb(8, 0); ((ULONG*)pb.data())[0] = BCRYPT_ECDH_PUBLIC_P256_MAGIC; ((ULONG*)pb.data())[1] = 32;
        Bytes X = To32(x->b), Y = To32(y->b); pb.insert(pb.end(), X.begin(), X.end()); pb.insert(pb.end(), Y.begin(), Y.end());
        BCRYPT_KEY_HANDLE peer = nullptr; BCRYPT_SECRET_HANDLE sec = nullptr;
        if (BCryptImportKeyPair(g_ecdh, nullptr, BCRYPT_ECCPUBLIC_BLOB, &peer, pb.data(), (ULONG)pb.size(), 0) < 0) { Log("peer key import failed (not on curve?)"); closesocket(sock); return; }
        BCryptSecretAgreement(kp, peer, &sec, 0);
        dhs.assign(32, 0); ULONG n = 0; BCryptDeriveKey(sec, BCRYPT_KDF_RAW_SECRET, nullptr, dhs.data(), 32, &n, 0);
        if (g_le) std::reverse(dhs.begin(), dhs.end());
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
        printf("\n  ***********************************\n  *  PIN on the phone should be: %04d  *\n  ***********************************\n\n", abs(hash));
        Log("PIN %04d (le=%d)", abs(hash), g_le ? 1 : 0);
    }
    // 5. phone's ConnectionResponse, ours, then PairedKeyEncryption
    if (!S.ReadFrame(f4)) { Log("no ConnectionResponse (phone dropped us: PIN mismatch?)"); closesocket(sock); return; }
    Log("phone ConnectionResponse: %s", Hex(f4).c_str());
    {
        Bytes os; PutVarF(os, 1, 3); Bytes cr; PutVarF(cr, 1, 0); PutVarF(cr, 3, 1); PutBytesF(cr, 4, os);
        if (!S.SendRaw(Sess::Offline(2, 3, cr))) { closesocket(sock); return; }
        S.secure = true;
        Bytes pke; PutBytesF(pke, 1, Rand(72)); PutBytesF(pke, 2, Rand(6));
        if (!S.SendPayload(Sess::Sharing(3, 4, pke))) { closesocket(sock); return; }
        Log("sent ConnectionResponse + PairedKeyEncryption");
    }
    // 6. encrypted loop
    std::map<int64_t, Bytes> bytesBuf;        // BYTES payload reassembly
    std::map<int64_t, int> textIds;           // payload id -> text size
    std::map<int64_t, FileJob> files;
    std::atomic<bool> stop{false};
    std::thread ka([&] { while (!stop) { for (int i = 0; i < 100 && !stop; i++) Sleep(100); if (!stop) { Bytes k; PutVarF(k, 1, 1); S.SendSecure(Sess::Offline(5, 6, k)); } } });
    bool completeOk = false;
    ULONGLONG waitMs = 0, procMs = 0, tMark = GetTickCount64(), totalBytes = 0;
    for (;;) {
        static thread_local ULONGLONG tIter = GetTickCount64();
        Bytes fr; if (!S.ReadFrame(fr)) { Log("connection closed or timed out (WSA %d)", WSAGetLastError()); break; }
        { ULONGLONG nw = GetTickCount64(); waitMs += nw - tMark; tMark = nw; totalBytes += fr.size(); }
        Log("raw frame %zu bytes: %s", fr.size(), Hex(fr, 40).c_str());
        Bytes off; if (!S.OpenSecure(fr, off)) break;
        struct Mk { ULONGLONG& p; ULONGLONG& m; ~Mk() { ULONGLONG nw = GetTickCount64(); p += nw - m; m = nw; } } mk{procMs, tMark};
        auto o = Parse(off); auto* v1b = Get(o, 2); if (!v1b) continue; auto v1 = Parse(v1b->b); auto* ty = Get(v1, 1); int type = ty ? (int)ty->v : 0;
        if (type == 5) { Bytes k; PutVarF(k, 1, 1); S.SendSecure(Sess::Offline(5, 6, k)); continue; }
        if (type == 12) { Bytes md; for (int m : {5, 8, 3}) PutVarF(md, 1, m); Log("phone listed its mediums; answering with LAN, Wi-Fi Direct, hotspot (experiment)"); S.SendSecure(Sess::Offline(12, 13, md)); continue; }
        if (type == 6) { Log("phone disconnected"); completeOk = true; break; }
        if (type != 3) { Log("OfflineFrame type %d: %s", type, Hex(v1b->b, 200).c_str()); continue; }
        auto* ptb = Get(v1, 4); if (!ptb) continue; auto pt = Parse(ptb->b);
        auto* ph = Get(pt, 2); auto* pc = Get(pt, 3); auto* pkt = Get(pt, 1);
        if (!pkt || pkt->v != 1 || !ph || !pc) { Log("payload packet type %llu (ignored)", pkt ? (unsigned long long)pkt->v : 0ull); continue; }
        auto hd = Parse(ph->b); auto ch = Parse(pc->b);
        int64_t id = (int64_t)(Get(hd, 1) ? Get(hd, 1)->v : 0); int ptype = (int)(Get(hd, 2) ? Get(hd, 2)->v : 0);
        int flags = (int)(Get(ch, 1) ? Get(ch, 1)->v : 0); uint64_t offv = Get(ch, 2) ? Get(ch, 2)->v : 0; Bytes body = Get(ch, 3) ? Get(ch, 3)->b : Bytes();
        if (ptype == 2) {  // FILE
            auto it = files.find(id); if (it == files.end()) { Log("chunk for unknown file id"); break; }
            FileJob& j = it->second;
            if (offv != j.got) { Log("file chunk offset %llu expected %llu", (unsigned long long)offv, (unsigned long long)j.got); break; }
            if (!body.empty()) { DWORD w; WriteFile(j.h, body.data(), (DWORD)body.size(), &w, nullptr); j.got += body.size(); }
            if (flags & 1) { CloseHandle(j.h); j.h = INVALID_HANDLE_VALUE; Log("file done: %s (%llu of %llu bytes)", j.name.c_str(), (unsigned long long)j.got, (unsigned long long)j.size); files.erase(it);
                if (files.empty() && textIds.empty()) { S.SendSecure(Sess::Offline(6, 7, Bytes())); completeOk = true; break; } }
            continue;
        }
        // BYTES payload
        Bytes& buf = bytesBuf[id];
        if (offv != buf.size()) { Log("bytes chunk offset mismatch"); break; }
        buf.insert(buf.end(), body.begin(), body.end());
        if (!(flags & 1)) continue;
        Bytes full = std::move(buf); bytesBuf.erase(id);
        if (textIds.count(id)) {
            textIds.erase(id);
            while (!full.empty() && full.back() == 0x10) full.pop_back();
            std::string t((const char*)full.data(), full.size());
            Log("TEXT received (%zu bytes): %.200s", t.size(), t.c_str());
            std::wstring wt = W(t);
            if (OpenClipboard(nullptr)) { EmptyClipboard(); HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, (wt.size() + 1) * 2); void* p = GlobalLock(g); memcpy(p, wt.c_str(), (wt.size() + 1) * 2); GlobalUnlock(g); SetClipboardData(CF_UNICODETEXT, g); CloseClipboard(); Log("copied to the clipboard"); }
            if (files.empty() && textIds.empty()) { S.SendSecure(Sess::Offline(6, 7, Bytes())); completeOk = true; break; }
            continue;
        }
        auto fm = Parse(full); auto* fv1b = Get(fm, 2); if (!fv1b) continue; auto fv1 = Parse(fv1b->b); auto* fty = Get(fv1, 1); int ft = fty ? (int)fty->v : 0;
        if (ft == 3) {  // PairedKeyEncryption from the phone -> answer UNABLE
            Bytes r; PutVarF(r, 1, 3); if (!S.SendPayload(Sess::Sharing(4, 5, r))) break; Log("PairedKeyEncryption in, PairedKeyResult out");
        } else if (ft == 4) { Log("PairedKeyResult in");
        } else if (ft == 6) { Log("phone cancelled"); break;
        } else if (ft == 1) {
            auto* ib = Get(fv1, 2); auto intro = ib ? Parse(ib->b) : std::vector<Fld>();
            bool any = false;
            for (auto& x : intro) {
                if (x.f == 1) { auto m = Parse(x.b); FileJob j; j.name = Get(m, 1) ? std::string((char*)Get(m, 1)->b.data(), Get(m, 1)->b.size()) : "file"; j.size = Get(m, 4) ? Get(m, 4)->v : 0;
                    int64_t pid = (int64_t)(Get(m, 3) ? Get(m, 3)->v : 0); j.path = CleanName(j.name);
                    j.h = CreateFileW(j.path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
                    Log("file offered: %s (%llu bytes) -> %s", j.name.c_str(), (unsigned long long)j.size, U8(j.path).c_str());
                    if (j.h == INVALID_HANDLE_VALUE) { Log("cannot create the file"); continue; }
                    files[pid] = j; any = true; }
                else if (x.f == 2) { auto m = Parse(x.b); int64_t pid = (int64_t)(Get(m, 4) ? Get(m, 4)->v : 0); textIds[pid] = (int)(Get(m, 5) ? Get(m, 5)->v : 0);
                    Log("text offered (%s)", Get(m, 2) ? std::string((char*)Get(m, 2)->b.data(), std::min<size_t>(60, Get(m, 2)->b.size())).c_str() : ""); any = true; }
            }
            Bytes r; PutVarF(r, 1, any ? 1 : 4);
            if (!S.SendPayload(Sess::Sharing(2, 3, r))) break;
            Log(any ? "Introduction accepted (test tool accepts everything)" : "nothing usable offered: rejected");
            if (!any) break;
        } else Log("sharing frame type %d ignored", ft);
    }
    Log("timing: %.1f MB received, waiting for the phone %.1f s, our processing %.1f s", totalBytes / 1e6, waitMs / 1000.0, procMs / 1000.0);
    stop = true;
    if (ka.joinable()) ka.join();
    for (auto& kv : files) if (kv.second.h != INVALID_HANDLE_VALUE) { CloseHandle(kv.second.h); DeleteFileW(kv.second.path.c_str()); Log("partial file removed: %s", kv.second.name.c_str()); }
    shutdown(sock, SD_SEND); closesocket(sock);
    Log("== connection ended (%s)", completeOk ? "ok" : "failed");
}

// ---------------------------------------------------------------------------------------------------------------- mDNS
static Bytes DnsName(const std::string& n) {
    Bytes o; size_t i = 0;
    while (i < n.size()) { size_t j = n.find('.', i); if (j == std::string::npos) j = n.size(); o.push_back((uint8_t)(j - i)); o.insert(o.end(), n.begin() + i, n.begin() + j); i = j + 1; }
    o.push_back(0); return o;
}
static void P16(Bytes& o, uint16_t v) { o.push_back(v >> 8); o.push_back(v & 255); }
static void P32(Bytes& o, uint32_t v) { P16(o, v >> 16); P16(o, v & 0xFFFF); }
static void Rec(Bytes& o, const std::string& name, uint16_t type, uint16_t cls, uint32_t ttl, const Bytes& rd) {
    Bytes n = DnsName(name); o.insert(o.end(), n.begin(), n.end()); P16(o, type); P16(o, cls); P32(o, ttl); P16(o, (uint16_t)rd.size()); o.insert(o.end(), rd.begin(), rd.end());
}
static std::string Lower(std::string s) { for (auto& c : s) c = (char)tolower((unsigned char)c); return s; }

static void Mdns(std::string inst, std::string host, uint32_t ip, uint16_t port, std::string txtN) {
    const std::string svc = "_FC9F5ED42C8A._tcp.local";
    SOCKET u = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    int one = 1; setsockopt(u, SOL_SOCKET, SO_REUSEADDR, (const char*)&one, sizeof one);
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons(5353); a.sin_addr.s_addr = INADDR_ANY;
    if (bind(u, (sockaddr*)&a, sizeof a) != 0) { Log("mDNS: cannot bind UDP 5353 (error %d)", WSAGetLastError()); return; }
    ip_mreq m{}; m.imr_multiaddr.s_addr = inet_addr("224.0.0.251"); m.imr_interface.s_addr = ip;
    if (setsockopt(u, IPPROTO_IP, IP_ADD_MEMBERSHIP, (const char*)&m, sizeof m) != 0) Log("mDNS: join multicast failed (error %d)", WSAGetLastError());
    in_addr ifa; ifa.s_addr = ip; setsockopt(u, IPPROTO_IP, IP_MULTICAST_IF, (const char*)&ifa, sizeof ifa);
    int ttl = 255; setsockopt(u, IPPROTO_IP, IP_MULTICAST_TTL, (const char*)&ttl, sizeof ttl);
    DWORD to = 1000; setsockopt(u, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to);
    sockaddr_in dst{}; dst.sin_family = AF_INET; dst.sin_port = htons(5353); dst.sin_addr.s_addr = inet_addr("224.0.0.251");

    auto announce = [&](uint32_t ttlv) {
        Bytes r; P16(r, 0); P16(r, 0x8400); P16(r, 0); P16(r, 4); P16(r, 0); P16(r, 0);
        Rec(r, svc, 12, 1, ttlv ? 4500 : 0, DnsName(inst));
        Bytes srv; P16(srv, 0); P16(srv, 0); P16(srv, port); Bytes hn = DnsName(host); srv.insert(srv.end(), hn.begin(), hn.end());
        Rec(r, inst, 33, 0x8001, ttlv ? 120 : 0, srv);
        std::string kv = "n=" + txtN; Bytes txt; txt.push_back((uint8_t)kv.size()); txt.insert(txt.end(), kv.begin(), kv.end());
        Rec(r, inst, 16, 0x8001, ttlv ? 4500 : 0, txt);
        Bytes ab(4); memcpy(ab.data(), &ip, 4); Rec(r, host, 1, 0x8001, ttlv ? 120 : 0, ab);
        sendto(u, (const char*)r.data(), (int)r.size(), 0, (sockaddr*)&dst, sizeof dst);
    };
    announce(1); Sleep(200); announce(1);
    ULONGLONG last = GetTickCount64();
    std::string ls = Lower(svc), li = Lower(inst), lh = Lower(host);
    for (;;) {
        uint8_t buf[2048]; sockaddr_in from{}; int fl = sizeof from;
        int n = recvfrom(u, (char*)buf, sizeof buf, 0, (sockaddr*)&from, &fl);
        if (GetTickCount64() - last > 10000) { announce(1); last = GetTickCount64(); }
        if (n < 12 || (buf[2] & 0x80)) continue;  // not a query
        int qd = buf[4] << 8 | buf[5]; size_t p = 12; bool hit = false;
        for (int q = 0; q < qd && p < (size_t)n; q++) {
            std::string nm; while (p < (size_t)n && buf[p]) { if ((buf[p] & 0xC0) == 0xC0) { p++; break; } size_t l = buf[p++]; if (p + l > (size_t)n) break; nm.append((char*)buf + p, l); nm += '.'; p += l; }
            p++; p += 4; if (!nm.empty()) nm.pop_back(); nm = Lower(nm);
            { static std::map<std::string, ULONGLONG> seen; ULONGLONG nw = GetTickCount64(); if (!nm.empty() && nw - seen[nm] > 20000) { seen[nm] = nw; Log("mDNS query from %s: %s", inet_ntoa(from.sin_addr), nm.c_str()); } }
            if (nm == ls || nm == li || nm == lh) hit = true;
        }
        if (hit) { Log("mDNS: query for us from %s, answering", inet_ntoa(from.sin_addr)); announce(1); last = GetTickCount64(); }
    }
}

int main(int argc, char** argv) {
    int port = 47700;
    for (int i = 1; i < argc; i++) { if (!strncmp(argv[i], "le=", 3)) g_le = atoi(argv[i] + 3) != 0; else port = atoi(argv[i]); }
    WSADATA w; WSAStartup(MAKEWORD(2, 2), &w); CryptoInit();
    wchar_t dl[MAX_PATH]; SHGetFolderPathW(nullptr, CSIDL_PROFILE, nullptr, 0, dl);
    g_outDir = std::wstring(dl) + L"\\Downloads\\FrameShell-QS-test"; CreateDirectoryW((std::wstring(dl) + L"\\Downloads").c_str(), nullptr); CreateDirectoryW(g_outDir.c_str(), nullptr);
    g_logf = _wfopen((g_outDir + L"\\qs_test.log").c_str(), L"a");
    char host[256] = "PC"; gethostname(host, sizeof host);
    g_deviceName = std::string("FrameShell ") + host;
    // our LAN address: the one the default route would use
    uint32_t ip = 0;
    { SOCKET t = socket(AF_INET, SOCK_DGRAM, 0); sockaddr_in d{}; d.sin_family = AF_INET; d.sin_port = htons(53); d.sin_addr.s_addr = inet_addr("1.1.1.1");
      if (connect(t, (sockaddr*)&d, sizeof d) == 0) { sockaddr_in me{}; int l = sizeof me; getsockname(t, (sockaddr*)&me, &l); ip = me.sin_addr.s_addr; } closesocket(t); }
    if (!ip) { Log("no network address"); return 1; }
    in_addr ia; ia.s_addr = ip;
    // endpoint info (laptop, visible) and instance name
    Bytes ei; ei.push_back(0x06); Bytes salt = Rand(16); ei.insert(ei.end(), salt.begin(), salt.end());
    std::string nm = g_deviceName.substr(0, 60); ei.push_back((uint8_t)nm.size()); ei.insert(ei.end(), nm.begin(), nm.end());
    std::string txtN = B64Url(ei);
    Bytes in; in.push_back(0x23); { static const char* al = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"; Bytes r = Rand(4); for (auto c : r) in.push_back((uint8_t)al[c % 62]); }
    in.push_back(0xFC); in.push_back(0x9F); in.push_back(0x5E); in.push_back(0); in.push_back(0);
    std::string inst = B64Url(in) + "._FC9F5ED42C8A._tcp.local";
    std::string hostName = std::string(host) + ".local";

    SOCKET ls = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons((uint16_t)port); a.sin_addr.s_addr = INADDR_ANY;
    if (bind(ls, (sockaddr*)&a, sizeof a) != 0 || listen(ls, 4) != 0) { Log("cannot listen on TCP %d (error %d)", port, WSAGetLastError()); return 1; }
    Log("FrameShell Quick Share test: '%s' at %s:%d, saving to %s (le=%d)", g_deviceName.c_str(), inet_ntoa(ia), port, U8(g_outDir).c_str(), g_le ? 1 : 0);
    Log("instance %s", inst.c_str());
    Log("Open Share > Quick Share on the phone (same Wi-Fi) and wait up to 20 s for the device to appear.");
    std::thread(Mdns, inst, hostName, ip, (uint16_t)port, txtN).detach();
    std::atomic<bool> busy{false};
    for (;;) {
        sockaddr_in from{}; int fl = sizeof from; SOCKET c = accept(ls, (sockaddr*)&from, &fl);
        if (c == INVALID_SOCKET) continue;
        if (busy.exchange(true)) { Log("second connection refused"); closesocket(c); continue; }
        std::string pa = inet_ntoa(from.sin_addr);
        std::thread([c, pa, &busy] { Handle(c, pa); busy = false; }).detach();
    }
}
