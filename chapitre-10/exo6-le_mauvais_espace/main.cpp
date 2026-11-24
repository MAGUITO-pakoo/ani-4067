#include <iostream>
#include <string>

struct Pose {
    long long x, y, z;
    int k;
};

static void tourner(long long x, long long z, int k, long long &rx, long long &rz) {
    switch (k) {
        case 0: rx = x;  rz = z;  break;
        case 1: rx = z;  rz = -x; break;
        case 2: rx = -x; rz = -z; break;
        default: rx = -z; rz = x; break;
    }
}

static Pose composer(const Pose &a, const Pose &p) {
    long long rx, rz;
    tourner(p.x, p.z, a.k, rx, rz);
    Pose r;
    r.x = a.x + rx;
    r.y = a.y + p.y;
    r.z = a.z + rz;
    r.k = (a.k + p.k) % 4;
    return r;
}

int main() {
    Pose ancre;
    std::cin >> ancre.x >> ancre.y >> ancre.z >> ancre.k;
    int N;
    std::cin >> N;
    int justes = 0, fausses = 0;

    for (int i = 1; i <= N; ++i) {
        std::string D, C;
        Pose p;
        std::cin >> D >> C >> p.x >> p.y >> p.z >> p.k;
        Pose vraie = (D == "S") ? p : composer(ancre, p);
        Pose crue = (C == "S") ? p : composer(ancre, p);
        long long dx = crue.x - vraie.x;
        long long dy = crue.y - vraie.y;
        long long dz = crue.z - vraie.z;
        int dk = (crue.k - vraie.k + 4) % 4;
        std::cout << i << " CRU " << crue.x << " " << crue.y << " " << crue.z << " " << crue.k << "\n";
        std::cout << i << " ECART " << dx << " " << dy << " " << dz << " " << dk << "\n";
        if (dx == 0 && dy == 0 && dz == 0 && dk == 0) ++justes; else ++fausses;
    }
    std::cout << "JUSTES " << justes << "\n";
    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}
