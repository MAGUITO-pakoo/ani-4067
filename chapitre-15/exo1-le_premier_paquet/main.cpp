#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int main() {
    unsigned long long M;
    int N;
    if (!(std::cin >> M)) return 0;
    if (!(std::cin >> N)) N = 0;
    int recus = 0, soi = 0, invalides = 0;
    for (int i = 1; i <= N; ++i) {
        int n;
        std::cin >> n;
        std::vector<unsigned long long> b(static_cast<size_t>(n));
        for (int j = 0; j < n; ++j) {
            std::string h;
            std::cin >> h;
            b[static_cast<size_t>(j)] = std::strtoul(h.c_str(), nullptr, 16);
        }
        if (n != 8) {
            ++invalides;
            std::printf("%d INVALIDE\n", i);
            continue;
        }
        unsigned long long id = (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
        unsigned long long compteur = (b[4] << 24) | (b[5] << 16) | (b[6] << 8) | b[7];
        if (id == M) {
            ++soi;
            std::printf("%d SOI\n", i);
        } else {
            ++recus;
            std::printf("%d %llu %llu\n", i, id, compteur);
        }
    }
    std::printf("RECUS %d SOI %d INVALIDES %d\n", recus, soi, invalides);
    return 0;
}
