#include <iostream>

static long long modulo4(long long v) { return ((v % 4) + 4) % 4; }

int main() {
    long long hz = 0, ipd = 0, N = 0;
    std::cin >> hz >> ipd >> N;
    long long x = 0, y = 0, z = 0, k0 = 0, dk = 0, vx = 0;
    std::cin >> x >> y >> z >> k0 >> dk >> vx;

    if (hz <= 1) hz = 72;
    long long periode = 1000000000LL / hz;
    std::cout << "PERIODE " << periode << "\n";

    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};
    long long demi = ipd / 2;

    for (long long t = 1; t <= N; ++t) {
        long long lacet = modulo4(k0 + (t - 1) * dk);
        long long tx = x + (t - 1) * vx;
        long long gx = tx - demi * droiteX[lacet];
        long long gz = z - demi * droiteZ[lacet];
        long long dx = tx + demi * droiteX[lacet];
        long long dz = z + demi * droiteZ[lacet];
        std::cout << t << " G " << gx << " " << y << " " << gz << " D " << dx << " " << y << " " << dz
                  << " I " << t * periode << "\n";
    }
    return 0;
}
