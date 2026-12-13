#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    const double PI = std::acos(-1.0);
    double hx, hy, hz, sx, sy, sz;
    if (!(std::cin >> hx >> hy >> hz >> sx >> sy >> sz)) return 0;
    std::string mode;
    int N;
    std::cin >> mode >> N;
    std::vector<long long> lacets(N);
    for (int i = 0; i < N; ++i) std::cin >> lacets[i];
    double vx = (sx - hx) / 100.0;
    double vy = (sy - hy) / 100.0;
    double vz = (sz - hz) / 100.0;
    double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    std::set<std::pair<long long, long long>> couples;
    for (int i = 0; i < N; ++i) {
        long long lacet = (mode == "FIGEE") ? lacets[0] : lacets[i];
        double g, d;
        if (dist == 0.0) {
            g = 1.0;
            d = 1.0;
        } else {
            double L = static_cast<double>(lacet) * PI / 180.0;
            double c = (vx * std::cos(L) - vz * std::sin(L)) / dist;
            if (c > 1.0) c = 1.0;
            if (c < -1.0) c = -1.0;
            double att = (dist > 1.0) ? 1.0 / dist : 1.0;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }
        const char* cote = "INCERTAIN";
        if (d > 1.3 * g) cote = "DROITE";
        else if (g > 1.3 * d) cote = "GAUCHE";
        long long gm = std::llround(g * 1000.0);
        long long dm = std::llround(d * 1000.0);
        couples.insert(std::make_pair(gm, dm));
        std::printf("%lld %lld.%03lld %lld.%03lld %s\n", lacets[i], gm / 1000, gm % 1000, dm / 1000, dm % 1000, cote);
    }
    std::printf("DIFFERENTES %d\n", static_cast<int>(couples.size()));
    return 0;
}
