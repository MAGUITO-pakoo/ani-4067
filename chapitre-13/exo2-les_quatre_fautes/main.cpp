#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const double PI = 3.14159265358979323846;
    long long v;
    int N = 0;
    std::cin >> v >> N;
    if (N == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }
    int plonge = 0, monte = 0, lent = 0, roule = 0, garde = 0;
    for (int i = 1; i <= N; ++i) {
        long long lacet, tangage, roulis;
        std::cin >> lacet >> tangage >> roulis;
        double l = lacet * PI / 180.0;
        double t = tangage * PI / 180.0;
        double r = roulis * PI / 180.0;
        double fx = -std::cos(t) * std::sin(l);
        double fy = std::sin(t);
        double fz = -std::cos(t) * std::cos(l);
        double ry = std::sin(r) * std::cos(t);
        double plat = std::sqrt(fx * fx + fz * fz);
        long long vy = std::llround(v * fy);
        long long h = std::llround(v * plat);
        long long ly = std::llround(v * ry);

        std::vector<std::string> symptomes;
        if (vy < 0) { symptomes.push_back("PLONGE"); ++plonge; }
        if (vy > 0) { symptomes.push_back("MONTE"); ++monte; }
        if (h < v) { symptomes.push_back("LENT"); ++lent; }
        if (ly != 0) { symptomes.push_back("ROULE"); ++roule; }
        if (plat <= 0.0001) { symptomes.push_back("GARDE"); ++garde; }

        std::cout << i << " " << vy << " " << h << " " << ly;
        if (symptomes.empty()) {
            std::cout << " AUCUNE";
        } else {
            for (const std::string &s : symptomes) std::cout << " " << s;
        }
        std::cout << "\n";
    }
    std::cout << "PLONGE " << plonge << " MONTE " << monte << " LENT " << lent << " ROULE " << roule
              << " GARDE " << garde << "\n";
    return 0;
}
