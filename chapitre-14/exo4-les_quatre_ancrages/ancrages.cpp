#include <cstdio>
#include <iostream>

static int modulo4(int k) {
    return ((k % 4) + 4) % 4;
}

static void tourne(int a, int b, int k, int& rx, int& rz) {
    switch (modulo4(k)) {
        case 0: rx = a;  rz = b;  break;
        case 1: rx = b;  rz = -a; break;
        case 2: rx = -a; rz = -b; break;
        default: rx = -b; rz = a; break;
    }
}

static bool vu(int tx, int tz, int lacet, int px, int pz) {
    static const int AVX[4] = {0, -1, 0, 1};
    static const int AVZ[4] = {-1, 0, 1, 0};
    static const int DRX[4] = {1, 0, -1, 0};
    static const int DRZ[4] = {0, -1, 0, 1};
    int k = modulo4(lacet);
    int vx = px - tx, vz = pz - tz;
    int F = vx * AVX[k] + vz * AVZ[k];
    int G = vx * DRX[k] + vz * DRZ[k];
    int absG = G < 0 ? -G : G;
    return F > 0 && absG <= F;
}

int main() {
    int mx, mz, bx, bz, tx, tz, ax, az;
    if (!(std::cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az)) return 0;
    int N;
    std::cin >> N;
    int total[4] = {0, 0, 0, 0};
    const char* noms[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
    for (int t = 1; t <= N; ++t) {
        int hx, hz, hk, px, pz, pk;
        std::cin >> hx >> hz >> hk >> px >> pz >> pk;
        int pos[4][2];
        pos[0][0] = mx;      pos[0][1] = mz;
        pos[1][0] = hx + bx; pos[1][1] = hz + bz;
        int rx, rz;
        tourne(ax, az, pk, rx, rz);
        pos[2][0] = px + rx; pos[2][1] = pz + rz;
        tourne(tx, tz, hk, rx, rz);
        pos[3][0] = hx + rx; pos[3][1] = hz + rz;
        for (int i = 0; i < 4; ++i) {
            bool v = vu(hx, hz, hk, pos[i][0], pos[i][1]);
            if (v) ++total[i];
            std::printf("%d %s %d %d %s\n", t, noms[i], pos[i][0], pos[i][1], v ? "VU" : "HORS");
        }
    }
    std::printf("VU MONDE %d CORPS %d MAIN %d TETE %d\n", total[0], total[1], total[2], total[3]);
    return 0;
}
