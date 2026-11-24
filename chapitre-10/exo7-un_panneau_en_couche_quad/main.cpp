#include <cmath>
#include <iostream>
#include <string>

static void tourner(long long x, long long z, int k, long long &rx, long long &rz) {
    switch (k) {
        case 0: rx = x;  rz = z;  break;
        case 1: rx = z;  rz = -x; break;
        case 2: rx = -x; rz = -z; break;
        default: rx = -z; rz = x; break;
    }
}

int main() {
    long long ax, ay, az;
    int ak;
    long long ex, ey, ez;
    int N;
    std::cin >> ax >> ay >> az >> ak;
    std::cin >> ex >> ey >> ez;
    std::cin >> N;

    for (int i = 1; i <= N; ++i) {
        std::string E;
        long long x, y, z, w, h;
        int k;
        std::cin >> E >> x >> y >> z >> k >> w >> h;
        bool stage = (E == "S");

        long long cx = x, cy = y, cz = z;
        int ck = k;
        if (!stage) {
            long long rx, rz;
            tourner(x, z, ak, rx, rz);
            cx = ax + rx;
            cy = ay + y;
            cz = az + rz;
            ck = (ak + k) % 4;
        }

        std::cout << "PANNEAU " << i << " " << (stage ? "STAGE" : "LOCAL") << "\n";
        const long long coinsX[4] = {-w / 2, w / 2, w / 2, -w / 2};
        const long long coinsY[4] = {-h / 2, -h / 2, h / 2, h / 2};
        for (int c = 0; c < 4; ++c) {
            long long rx, rz;
            tourner(coinsX[c], 0, ck, rx, rz);
            std::cout << cx + rx << " " << cy + coinsY[c] << " " << cz + rz << "\n";
        }
        long long dx = cx - ex, dy = cy - ey, dz = cz - ez;
        long double d2 = static_cast<long double>(dx) * dx + static_cast<long double>(dy) * dy +
                         static_cast<long double>(dz) * dz;
        std::cout << "DISTANCE " << llroundl(sqrtl(d2)) << "\n";
    }
    std::cout << "PANNEAUX " << N << "\n";
    return 0;
}
