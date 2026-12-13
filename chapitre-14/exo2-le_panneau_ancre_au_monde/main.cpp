#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = std::acos(-1.0);
    long long L, C;
    if (!(std::cin >> L >> C)) return 0;
    long long px, pz, nx, nz, h;
    std::cin >> px >> pz >> nx >> nz >> h;
    int P;
    std::cin >> P;
    double D = static_cast<double>(L) / static_cast<double>(C);
    double A = 20.0 / D;
    int lisibles = 0;
    bool aucune = true;
    double dmax = 0.0;
    for (int i = 1; i <= P; ++i) {
        long long x, z;
        std::cin >> x >> z;
        long long vx = x - px, vz = z - pz;
        if (vx * nx + vz * nz <= 0) {
            std::printf("%d DOS\n", i);
            continue;
        }
        long long carre = vx * vx + vz * vz;
        double d = std::sqrt(static_cast<double>(carre));
        long long dr = std::llround(d);
        if (carre < 250000) {
            std::printf("%d %lld TROP_PRES\n", i, dr);
            continue;
        }
        double a = 2.0 * std::atan(static_cast<double>(h) / (2.0 * d)) * 180.0 / PI;
        double p = a * D;
        const char* verdict = "LISIBLE";
        if (p < 12.0) verdict = "ILLISIBLE";
        else if (p < 20.0) verdict = "PENIBLE";
        else ++lisibles;
        std::printf("%d %lld %.1f %s\n", i, dr, p, verdict);
        if (aucune || d > dmax) dmax = d;
        aucune = false;
    }
    std::printf("LISIBLE %d SUR %d\n", lisibles, P);
    if (aucune) {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    } else {
        double m = std::ceil(2.0 * dmax * std::tan(A * PI / 360.0));
        std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(m));
    }
    return 0;
}
