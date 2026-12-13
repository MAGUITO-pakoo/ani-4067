#include <cstdio>
#include <iostream>

int main() {
    int N;
    if (!(std::cin >> N)) return 0;
    int incomplets = 0;
    for (int i = 1; i <= N; ++i) {
        long long fx, fy, fz, ux, uy, uz, sx, sy, sz;
        std::cin >> fx >> fy >> fz >> ux >> uy >> uz >> sx >> sy >> sz;
        long long rx = fy * uz - fz * uy;
        long long ry = fz * ux - fx * uz;
        long long rz = fx * uy - fy * ux;
        bool droiteNulle = (rx == 0 && ry == 0 && rz == 0);
        bool hautNul = (ux == 0 && uy == 0 && uz == 0);
        const char* cote;
        if (droiteNulle) {
            cote = "SANS_DROITE";
        } else {
            long long R = sx * rx + sy * ry + sz * rz;
            cote = (R > 0) ? "DROITE" : (R < 0 ? "GAUCHE" : "MILIEU");
        }
        const char* haut;
        if (hautNul) {
            haut = "INCONNU";
        } else {
            long long U = sx * ux + sy * uy + sz * uz;
            haut = (U > 0) ? "DESSUS" : (U < 0 ? "DESSOUS" : "NIVEAU");
        }
        long long F = sx * fx + sy * fy + sz * fz;
        const char* avant = (F > 0) ? "DEVANT" : (F < 0 ? "DERRIERE" : "TRAVERS");
        if (droiteNulle || hautNul) ++incomplets;
        std::printf("%d %s %s %s\n", i, cote, haut, avant);
    }
    std::printf("INCOMPLETS %d SUR %d\n", incomplets, N);
    return 0;
}
