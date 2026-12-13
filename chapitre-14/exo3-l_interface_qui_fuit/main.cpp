#include <cstdio>
#include <cstdlib>
#include <iostream>

static long long pas(long long ecart) {
    long long s = ecart / 2;
    if (s == 0 && ecart != 0) s = (ecart > 0) ? 1 : -1;
    return s;
}

int main() {
    long long A, T, K;
    if (!(std::cin >> A >> T >> K)) return 0;
    long long lacetM = 0, lacetT = 0;
    long long luM = -1, luT = -1;
    for (long long t = 0; t <= K; ++t) {
        if (t > 0) {
            lacetM += pas(A - lacetM);
            lacetT += pas(A);
        }
        long long ecartM = A - lacetM;
        long long ecartT = A;
        if (luM < 0 && std::llabs(ecartM) <= T) luM = t;
        if (luT < 0 && std::llabs(ecartT) <= T) luT = t;
        std::printf("%lld %lld %lld %lld %lld\n", t, lacetM, ecartM, lacetT, ecartT);
    }
    if (luM >= 0) std::printf("MONDE LU %lld\n", luM);
    else std::printf("MONDE JAMAIS\n");
    if (luT >= 0) std::printf("TETE LU %lld\n", luT);
    else std::printf("TETE JAMAIS\n");
    return 0;
}
