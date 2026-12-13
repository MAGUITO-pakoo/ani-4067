#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    double cx, cy, zp, W, H;
    if (!(std::cin >> cx >> cy >> zp >> W >> H)) return 0;
    long long PX, PY;
    std::cin >> PX >> PY;
    int R;
    std::cin >> R;
    int touches = 0;
    for (int i = 1; i <= R; ++i) {
        double ox, oy, oz, dx, dy, dz;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;
        if (oz <= zp) {
            std::printf("%d DOS\n", i);
            continue;
        }
        if (dz == 0.0) {
            std::printf("%d PARALLELE\n", i);
            continue;
        }
        if (dz > 0.0) {
            std::printf("%d OPPOSE\n", i);
            continue;
        }
        double t = (zp - oz) / dz;
        double x = ox + t * dx;
        double y = oy + t * dy;
        double u = (x - (cx - W / 2.0)) / W;
        double v = ((cy + H / 2.0) - y) / H;
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::printf("%d HORS\n", i);
            continue;
        }
        long long col = static_cast<long long>(std::floor(u * static_cast<double>(PX)));
        long long lig = static_cast<long long>(std::floor(v * static_cast<double>(PY)));
        std::printf("%d PIXEL %lld %lld\n", i, col, lig);
        ++touches;
    }
    std::printf("TOUCHES %d SUR %d\n", touches, R);
    return 0;
}
