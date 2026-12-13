#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>

struct Pt { long long x, z; };
struct Mur { Pt a, b; };

static int signe(long long v) { return (v > 0) - (v < 0); }

static int orient(Pt a, Pt b, Pt c) {
    return signe((b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x));
}

static bool surSegment(Pt a, Pt b, Pt p) {
    return std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x) &&
           std::min(a.z, b.z) <= p.z && p.z <= std::max(a.z, b.z);
}

static bool coupe(Pt a, Pt b, Pt c, Pt d) {
    int o1 = orient(a, b, c), o2 = orient(a, b, d);
    int o3 = orient(c, d, a), o4 = orient(c, d, b);
    if (o1 != o2 && o3 != o4) return true;
    if (o1 == 0 && surSegment(a, b, c)) return true;
    if (o2 == 0 && surSegment(a, b, d)) return true;
    if (o3 == 0 && surSegment(c, d, a)) return true;
    if (o4 == 0 && surSegment(c, d, b)) return true;
    return false;
}

int main() {
    long long e;
    Pt s;
    if (!(std::cin >> e >> s.x >> s.z)) return 0;
    int W;
    std::cin >> W;
    std::vector<Mur> murs(W);
    for (int i = 0; i < W; ++i) std::cin >> murs[i].a.x >> murs[i].a.z >> murs[i].b.x >> murs[i].b.z;
    int N;
    std::cin >> N;
    Pt cibles[3] = {{s.x, s.z}, {s.x + e, s.z}, {s.x, s.z + e}};
    long long prec1 = 0, prec3 = 0, saut1 = 0, saut3 = 0;
    for (int i = 1; i <= N; ++i) {
        Pt l;
        std::cin >> l.x >> l.z;
        int bloque[3] = {0, 0, 0};
        for (int r = 0; r < 3; ++r)
            for (int m = 0; m < W; ++m)
                if (coupe(l, cibles[r], murs[m].a, murs[m].b)) { bloque[r] = 1; break; }
        int b1 = bloque[0];
        int b3 = bloque[0] + bloque[1] + bloque[2];
        long long v1 = 1000 - 700 * b1;
        long long c1 = 1000 - 900 * b1;
        long long v3 = (3000 - 700 * b3 + 1) / 3;
        long long c3 = 1000 - 300 * b3;
        if (i > 1) {
            saut1 = std::max(saut1, std::llabs(v1 - prec1));
            saut3 = std::max(saut3, std::llabs(v3 - prec3));
        }
        prec1 = v1;
        prec3 = v3;
        std::printf("%d UN %d %lld %lld TROIS %d %lld %lld\n", i, b1, v1, c1, b3, v3, c3);
    }
    std::printf("SAUT_MAX UN %lld TROIS %lld\n", saut1, saut3);
    return 0;
}
