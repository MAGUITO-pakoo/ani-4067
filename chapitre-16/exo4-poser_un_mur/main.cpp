#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Mur {
    int id;
    long long x1, z1, x2, z2;
};

int main() {
    int N;
    if (!(std::cin >> N)) N = 0;
    std::vector<Mur> faites, defaites;
    int prochainId = 1;
    int bouton = 0;
    long long cx = 0, cz = 0, px = 0, pz = 0;
    for (int t = 1; t <= N; ++t) {
        std::string tok;
        std::cin >> tok;
        const char* phase = "VISEE";
        if (tok == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                defaites.push_back(faites.back());
                faites.pop_back();
                phase = "ANNULE";
            }
        } else if (tok == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                faites.push_back(defaites.back());
                defaites.pop_back();
                phase = "REFAIT";
            }
        } else {
            int b = std::stoi(tok);
            long long x, z;
            std::cin >> x >> z;
            if (b == 1 && bouton == 0) {
                cx = px = x;
                cz = pz = z;
                phase = "DEBUT";
            } else if (b == 1) {
                px = x;
                pz = z;
                phase = "APERCU";
            } else if (bouton == 1) {
                long long dx = px - cx, dz = pz - cz;
                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    Mur m = {prochainId++, cx, cz, px, pz};
                    faites.push_back(m);
                    defaites.clear();
                    phase = "POSE";
                }
            }
            bouton = b;
        }
        std::printf("%d %s %d %d %d\n", t, phase, static_cast<int>(faites.size()),
                    static_cast<int>(faites.size()), static_cast<int>(defaites.size()));
    }
    if (faites.empty()) {
        std::printf("AUCUN\n");
    } else {
        std::vector<Mur> tri = faites;
        std::sort(tri.begin(), tri.end(), [](const Mur& a, const Mur& b) { return a.id < b.id; });
        for (const Mur& m : tri)
            std::printf("MUR %d %lld %lld %lld %lld\n", m.id, m.x1, m.z1, m.x2, m.z2);
    }
    return 0;
}
