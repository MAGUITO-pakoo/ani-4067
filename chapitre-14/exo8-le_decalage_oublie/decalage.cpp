#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>

static long long racine(long long n) {
    long long s = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (s * s > n) --s;
    while ((s + 1) * (s + 1) <= n) ++s;
    return s;
}

static const char* cote(long long vx, long long vz, int k) {
    static const int DRX[4] = {1, 0, -1, 0};
    static const int DRZ[4] = {0, -1, 0, 1};
    long long R = vx * DRX[k] + vz * DRZ[k];
    if (R > 0) return "DROITE";
    if (R < 0) return "GAUCHE";
    return "AXE";
}

int main() {
    long long sx, sz;
    if (!(std::cin >> sx >> sz)) return 0;
    int N;
    std::cin >> N;
    long long decX = 0, decZ = 0;
    long long ecartMax = 0;
    for (int t = 1; t <= N; ++t) {
        long long hx, hz, mx, mz;
        int k;
        std::cin >> hx >> hz >> k >> mx >> mz;
        decX += mx;
        decZ += mz;
        k = ((k % 4) + 4) % 4;
        long long ax = hx + decX, az = hz + decZ;
        long long vxA = sx - ax, vzA = sz - az;
        long long vxS = sx - hx, vzS = sz - hz;
        long long dA = racine(vxA * vxA + vzA * vzA);
        long long dS = racine(vxS * vxS + vzS * vzS);
        std::printf("%d %lld %s %lld %s\n", t, dA, cote(vxA, vzA, k), dS, cote(vxS, vzS, k));
        long long e = std::llabs(dA - dS);
        if (e > ecartMax) ecartMax = e;
    }
    std::printf("ECART_MAX %lld\n", ecartMax);
    return 0;
}
