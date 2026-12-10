#include <cmath>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;
    long long v, dz;
    std::cin >> v >> dz;
    int N = 0;
    std::cin >> N;
    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    double ox = 0.0, oz = 0.0, distance = 0.0;
    for (int i = 1; i <= N; ++i) {
        long long lacet, tangage, sx, sy, dt;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;
        const char *etat = "MARCHE";
        if (sx * sx + sy * sy < dz * dz) {
            etat = "ZONE_MORTE";
        } else {
            double l = lacet * PI / 180.0;
            double t = tangage * PI / 180.0;
            double fx = -std::sin(l) * std::cos(t);
            double fz = -std::cos(l) * std::cos(t);
            double longueur = std::sqrt(fx * fx + fz * fz);
            if (longueur <= 0.0001) {
                etat = "VERTICAL";
            } else {
                fx /= longueur;
                fz /= longueur;
                double rx = -fz, rz = fx;
                double a = std::sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
                double m = dz / 1000.0;
                double u = (a - m) / (1.0 - m);
                double d = v * u * dt / 1000.0;
                double nx = sx / (1000.0 * a);
                double ny = sy / (1000.0 * a);
                double px = (fx * ny + rx * nx) * d;
                double pz = (fz * ny + rz * nx) * d;
                ox += px;
                oz += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }
        std::cout << i << " " << std::llround(ox) << " " << std::llround(oz) << " " << etat << "\n";
    }
    std::cout << "DISTANCE " << std::llround(distance) << "\n";
    return 0;
}
