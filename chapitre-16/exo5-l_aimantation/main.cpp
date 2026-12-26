#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static long long aimante(long long v, long long pas) {
    long long a = v < 0 ? -v : v;
    long long q = a / pas;
    long long r = a % pas;
    if (2 * r >= pas) ++q;
    return (v < 0 ? -1 : 1) * q * pas;
}

static long long racine(long long n) {
    long long s = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (s * s > n) --s;
    while ((s + 1) * (s + 1) <= n) ++s;
    return s;
}

int main() {
    long long pas;
    int N;
    if (!(std::cin >> pas >> N)) return 0;
    std::vector<long long> c(static_cast<size_t>(N) * 4);
    for (int i = 0; i < N; ++i) {
        std::string mode;
        std::cin >> mode;
        for (int j = 0; j < 4; ++j) {
            long long v;
            std::cin >> v;
            c[static_cast<size_t>(i) * 4 + j] = (mode == "AIMANTE") ? aimante(v, pas) : v;
        }
        std::printf("%d %lld %lld %lld %lld\n", i + 1, c[static_cast<size_t>(i) * 4],
                    c[static_cast<size_t>(i) * 4 + 1], c[static_cast<size_t>(i) * 4 + 2],
                    c[static_cast<size_t>(i) * 4 + 3]);
    }
    int joints = 0;
    long long fenteMax = 0;
    for (int i = 0; i < N; ++i) {
        int s = (i + 1) % N;
        long long ex = c[static_cast<size_t>(i) * 4 + 2] - c[static_cast<size_t>(s) * 4];
        long long ez = c[static_cast<size_t>(i) * 4 + 3] - c[static_cast<size_t>(s) * 4 + 1];
        if (ex == 0 && ez == 0) ++joints;
        long long f = racine(ex * ex + ez * ez);
        if (f > fenteMax) fenteMax = f;
    }
    std::printf("JOINTS %d SUR %d\n", joints, N);
    std::printf("FENTE_MAX %lld\n", fenteMax);
    return 0;
}
