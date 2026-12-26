#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    long long M;
    std::string mode;
    if (!(std::cin >> M >> mode)) return 0;
    long long ex, ey, ez;
    std::cin >> ex >> ey >> ez;
    int C;
    std::cin >> C;
    std::vector<std::string> couleurs(C);
    for (int i = 0; i < C; ++i) std::cin >> couleurs[i];
    int N;
    if (!(std::cin >> N)) N = 0;
    static const int AVX[4] = {0, -1, 0, 1};
    static const int AVZ[4] = {-1, 0, 1, 0};
    static const int DRX[4] = {1, 0, -1, 0};
    static const int DRZ[4] = {0, -1, 0, 1};
    std::map<long long, int> rang;
    int dessines = 0;
    bool uni = false;
    for (int i = 0; i < N; ++i) {
        long long id, hx, hy, hz;
        int k;
        std::cin >> id >> hx >> hy >> hz >> k;
        if (mode == "FILTRE" && id == M) {
            std::printf("%lld SOI IGNORE\n", id);
            continue;
        }
        if (!rang.count(id)) {
            int r = static_cast<int>(rang.size());
            rang[id] = r;
        }
        int r = rang[id];
        k = ((k % 4) + 4) % 4;
        ++dessines;
        long long rx = hx + 100 * AVX[k], rz = hz + 100 * AVZ[k];
        std::printf("%lld COULEUR %s REGARD %lld %lld %lld\n", id, couleurs[static_cast<size_t>(r % C)].c_str(), rx, hy, rz);
        long long vx = ex - hx, vy = ey - hy, vz = ez - hz;
        long long G = vx * DRX[k] + vz * DRZ[k];
        long long F = vx * AVX[k] + vz * AVZ[k];
        if (std::llabs(G) < 90 && std::llabs(vy) < 110 && std::llabs(F) < 100) uni = true;
    }
    std::printf("DESSINES %d CUBES %d\n", dessines, 3 * dessines);
    std::printf("ECRAN %s\n", uni ? "UNI" : "NORMAL");
    return 0;
}
