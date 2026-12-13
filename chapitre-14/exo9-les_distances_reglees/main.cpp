#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static double borne(double g) {
    if (g < 0.0) return 0.0;
    if (g > 1.0) return 1.0;
    return g;
}

int main() {
    int K;
    if (!(std::cin >> K)) return 0;
    std::vector<std::string> modele(K);
    std::vector<double> mn(K), mx(K), ch(K);
    for (int i = 0; i < K; ++i) {
        double r;
        std::cin >> modele[i] >> mn[i] >> mx[i] >> r;
        ch[i] = r / 100.0;
    }
    int N;
    std::cin >> N;
    std::vector<double> dist(N);
    for (int j = 0; j < N; ++j) std::cin >> dist[j];
    for (int i = 0; i < K; ++i) {
        long long plus = 0, moins = 1000;
        for (int j = 0; j < N; ++j) {
            double d = dist[j];
            double g = 1.0;
            if (modele[i] == "INVERSE") {
                if (d < mn[i]) g = 1.0;
                else if (d > mx[i]) g = 0.0;
                else g = mn[i] / (mn[i] + ch[i] * (d - mn[i]));
            } else if (modele[i] == "LINEAIRE") {
                g = borne(1.0 - ch[i] * (d - mn[i]) / (mx[i] - mn[i]));
            } else if (modele[i] == "EXPONENTIEL") {
                if (d < mn[i]) g = 1.0;
                else g = borne(std::pow(d / mn[i], -ch[i]));
            }
            long long gm = std::llround(g * 1000.0);
            if (j == 0) { plus = gm; moins = gm; }
            plus = std::max(plus, gm);
            moins = std::min(moins, gm);
            std::printf("%d %lld %lld.%03lld\n", i + 1, static_cast<long long>(d), gm / 1000, gm % 1000);
        }
        long long e = (N == 0) ? 0 : plus - moins;
        std::printf("%d ECART %lld.%03lld\n", i + 1, e / 1000, e % 1000);
    }
    return 0;
}
