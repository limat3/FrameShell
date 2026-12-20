// A small QR code encoder: byte mode, error correction L, versions 1 to 5 (up to 106 characters), one data block. Enough for the
// address of the Drop page. QrMake fills a square of dark/light modules, false when the text is too long.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace qr {

typedef std::vector<std::vector<bool>> Grid;

inline int GfMul(int a, int b) { int r = 0; while (b) { if (b & 1) r ^= a; a <<= 1; if (a & 256) a ^= 0x11D; b >>= 1; } return r; }

inline std::vector<uint8_t> RsEcc(const std::vector<uint8_t>& data, int n) {
    std::vector<int> gen(n, 0); gen[n - 1] = 1; int root = 1;  // product of (x - 2^i)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) { gen[j] = GfMul(gen[j], root); if (j + 1 < n) gen[j] ^= gen[j + 1]; }
        root = GfMul(root, 2);
    }
    std::vector<uint8_t> res(n, 0);
    for (uint8_t b : data) {
        int f = b ^ res[0];
        res.erase(res.begin()); res.push_back(0);
        for (int j = 0; j < n; j++) res[j] ^= (uint8_t)GfMul(gen[j], f);
    }
    return res;
}

inline bool QrMake(const std::string& text, Grid& out) {
    static const int dataCw[] = {0, 19, 34, 55, 80, 108}, eccCw[] = {0, 7, 10, 15, 20, 26};
    int ver = 0;
    for (int v = 1; v <= 5; v++) if ((int)text.size() + 2 <= dataCw[v]) { ver = v; break; }
    if (!ver) return false;
    const int size = 17 + 4 * ver, cap = dataCw[ver] * 8;
    std::vector<bool> bits;
    auto put = [&](unsigned v, int n) { for (int i = n - 1; i >= 0; i--) bits.push_back((v >> i) & 1); };
    put(4, 4); put((unsigned)text.size(), 8);
    for (unsigned char c : text) put(c, 8);
    put(0, std::min(4, cap - (int)bits.size()));
    while (bits.size() % 8) bits.push_back(false);
    for (unsigned pad = 0xEC; (int)bits.size() < cap; pad ^= 0xEC ^ 0x11) put(pad, 8);
    std::vector<uint8_t> data(dataCw[ver]);
    for (size_t i = 0; i < bits.size(); i++) data[i / 8] |= bits[i] << (7 - i % 8);
    auto ecc = RsEcc(data, eccCw[ver]);
    data.insert(data.end(), ecc.begin(), ecc.end());

    Grid m(size, std::vector<bool>(size, false)), fn(size, std::vector<bool>(size, false));
    auto set = [&](int x, int y, bool d) { if (x >= 0 && y >= 0 && x < size && y < size) { m[y][x] = d; fn[y][x] = true; } };
    for (int i = 0; i < size; i++) { set(6, i, i % 2 == 0); set(i, 6, i % 2 == 0); }
    auto finder = [&](int cx, int cy) { for (int dy = -4; dy <= 4; dy++) for (int dx = -4; dx <= 4; dx++) { int d = std::max(abs(dx), abs(dy)); set(cx + dx, cy + dy, d != 2 && d != 4); } };
    finder(3, 3); finder(size - 4, 3); finder(3, size - 4);
    if (ver >= 2) { int c = size - 7; for (int dy = -2; dy <= 2; dy++) for (int dx = -2; dx <= 2; dx++) set(c + dx, c + dy, std::max(abs(dx), abs(dy)) != 1); }
    auto format = [&](int mask) {
        int d = (1 << 3) | mask, rem = d;  // error correction L is 01
        for (int i = 0; i < 10; i++) rem = (rem << 1) ^ ((rem >> 9) * 0x537);
        int bitsF = ((d << 10) | rem) ^ 0x5412;
        auto bit = [&](int i) { return ((bitsF >> i) & 1) != 0; };
        for (int i = 0; i <= 5; i++) set(8, i, bit(i));
        set(8, 7, bit(6)); set(8, 8, bit(7)); set(7, 8, bit(8));
        for (int i = 9; i < 15; i++) set(14 - i, 8, bit(i));
        for (int i = 0; i < 8; i++) set(size - 1 - i, 8, bit(i));
        for (int i = 8; i < 15; i++) set(8, size - 15 + i, bit(i));
        set(8, size - 8, true);
    };
    format(0);  // reserves the format areas before the data goes in
    size_t k = 0;
    for (int right = size - 1; right >= 1; right -= 2) {
        if (right == 6) right = 5;
        for (int vert = 0; vert < size; vert++)
            for (int j = 0; j < 2; j++) {
                int x = right - j, y = ((right + 1) & 2) == 0 ? size - 1 - vert : vert;
                if (!fn[y][x] && k < data.size() * 8) { m[y][x] = (data[k / 8] >> (7 - k % 8)) & 1; k++; }
            }
    }
    auto masked = [&](int mask) {
        Grid g = m;
        for (int y = 0; y < size; y++) for (int x = 0; x < size; x++) {
            if (fn[y][x]) continue;
            bool inv = mask == 0 ? (x + y) % 2 == 0 : mask == 1 ? y % 2 == 0 : mask == 2 ? x % 3 == 0 : mask == 3 ? (x + y) % 3 == 0 : mask == 4 ? (x / 3 + y / 2) % 2 == 0
                     : mask == 5 ? x * y % 2 + x * y % 3 == 0 : mask == 6 ? (x * y % 2 + x * y % 3) % 2 == 0 : ((x + y) % 2 + x * y % 3) % 2 == 0;
            if (inv) g[y][x] = !g[y][x];
        }
        return g;
    };
    auto penalty = [&](const Grid& g) {
        int p = 0, dark = 0;
        for (int a = 0; a < size; a++) for (int dir = 0; dir < 2; dir++) {
            int run = 1;
            for (int b = 1; b < size; b++) {
                bool cur = dir ? g[b][a] : g[a][b], prev = dir ? g[b - 1][a] : g[a][b - 1];
                if (cur == prev) { run++; if (run == 5) p += 3; else if (run > 5) p++; } else run = 1;
            }
        }
        for (int y = 0; y < size; y++) for (int x = 0; x < size; x++) {
            dark += g[y][x];
            if (x + 1 < size && y + 1 < size && g[y][x] == g[y][x + 1] && g[y][x] == g[y + 1][x] && g[y][x] == g[y + 1][x + 1]) p += 3;
        }
        int pct = dark * 100 / (size * size); p += abs(pct - 50) / 5 * 10;
        return p;
    };
    int best = 0, bp = 1 << 30; Grid bg;
    for (int mk = 0; mk < 8; mk++) { Grid g = masked(mk); int p = penalty(g); if (p < bp) { bp = p; best = mk; bg = g; } }
    m = bg; format(best);
    out = m;
    return true;
}

}  // namespace qr
