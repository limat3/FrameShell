// Stands in for Windhawk's mod API so the mod source runs unchanged as a plain exe.
// Settings: sidebar.ini ([settings], pinnedApps[0]=...) in the FrameShell folder of %APPDATA%, built-in defaults from the mod's YAML.
// Stored values (pinned files, pins): state.ini, newlines kept as '|'.
#pragma once
#include <winsock2.h>  // before windows.h, which would pull in the old winsock.h (the phone clipboard server needs version 2)
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>

static std::wstring ShimDir() {
    WCHAR p[MAX_PATH];
    GetModuleFileNameW(nullptr, p, MAX_PATH);
    std::wstring s = p;
    return s.substr(0, s.find_last_of(L'\\') + 1);
}
static void StandaloneSettings();
static void StandaloneMeetingSettings();
// Settings live in %APPDATA%\FrameShell so an update (a new folder, a fresh zip) keeps them. A file that only exists
// next to the exe (older versions) is copied over the first time it is needed.
static std::wstring ShimData(PCWSTR name) {
    WCHAR ad[MAX_PATH];
    std::wstring dir = ShimDir();
    DWORD n = GetEnvironmentVariableW(L"APPDATA", ad, MAX_PATH);
    if (!n || n >= MAX_PATH) return dir + name;
    std::wstring base = std::wstring(ad) + L"\\FrameShell\\", dest = base + name, old = dir + name;
    CreateDirectoryW(base.c_str(), nullptr);
    if (GetFileAttributesW(dest.c_str()) == INVALID_FILE_ATTRIBUTES && GetFileAttributesW(old.c_str()) != INVALID_FILE_ATTRIBUTES)
        CopyFileW(old.c_str(), dest.c_str(), TRUE);
    return dest;
}
static std::wstring ShimIni() { return ShimData(L"sidebar.ini"); }
static std::wstring ShimState() { return ShimData(L"state.ini"); }

struct ShimDefault { PCWSTR key, value; };
static const ShimDefault kShimDefaults[] = {
#include "defaults.inc"
    {nullptr, nullptr}};

static std::wstring ShimGet(PCWSTR key) {
    WCHAR b[2048];
    std::wstring ini = ShimIni();
    DWORD n = GetPrivateProfileStringW(L"settings", key, L"\x1", b, ARRAYSIZE(b), ini.c_str());
    if (n == 1 && b[0] == 1) {
        for (const ShimDefault* d = kShimDefaults; d->key; d++) if (!wcscmp(d->key, key)) return d->value;
        return L"";
    }
    return b;
}

static void Wh_Log(PCWSTR fmt, ...) {
    WCHAR b[512];
    va_list a;
    va_start(a, fmt);
    vswprintf(b, ARRAYSIZE(b), fmt, a);
    va_end(a);
    OutputDebugStringW(b);
    std::wstring lp = ShimDir() + L"sidebar.log";  // only when a sidebar.log file already exists
    if (GetFileAttributesW(lp.c_str()) != INVALID_FILE_ATTRIBUTES) {
        if (FILE* f = _wfopen(lp.c_str(), L"a, ccs=UTF-8")) { fputws(b, f); fputws(L"\n", f); fclose(f); }
    }
}

static int Wh_GetIntSetting(PCWSTR name) {
    std::wstring v = ShimGet(name);
    if (v == L"true") return 1;
    if (v == L"false") return 0;
    return _wtoi(v.c_str());
}

static PCWSTR Wh_GetStringSetting(PCWSTR fmt, ...) {
    WCHAR key[128];
    va_list a;
    va_start(a, fmt);
    vswprintf(key, ARRAYSIZE(key), fmt, a);
    va_end(a);
    std::wstring v = ShimGet(key);
    if (v.size() >= 2 && v.front() == L'"' && v.back() == L'"') v = v.substr(1, v.size() - 2);
    WCHAR* r = (WCHAR*)malloc((v.size() + 1) * sizeof(WCHAR));
    wcscpy(r, v.c_str());
    return r;
}
static void Wh_FreeStringSetting(PCWSTR s) { free((void*)s); }

static size_t Wh_GetStringValue(PCWSTR key, PWSTR out, size_t len) {
    std::wstring st = ShimState();
    GetPrivateProfileStringW(L"state", key, L"", out, (DWORD)len, st.c_str());
    for (WCHAR* p = out; *p; p++) if (*p == L'|') *p = L'\n';
    return wcslen(out);
}
static BOOL Wh_SetStringValue(PCWSTR key, PCWSTR val) {
    std::wstring v = val, st = ShimState();
    for (auto& c : v) if (c == L'\n') c = L'|';
    return WritePrivateProfileStringW(L"state", key, v.c_str(), st.c_str());
}
