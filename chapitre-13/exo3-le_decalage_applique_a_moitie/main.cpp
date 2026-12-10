#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    std::cin >> N;
    long long ox = 0, oz = 0;
    for (int i = 0; i < N; ++i) {
        long long dx, dz;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }
    long long tx, ty, tz;
    std::cin >> tx >> ty >> tz;
    int M = 0;
    std::cin >> M;

    std::cout << "DECALAGE " << ox << " " << oz << "\n";
    if (M == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }
    const long long camX = tx + ox, camY = ty, camZ = tz + oz;
    std::vector<std::string> decroches;
    for (int i = 0; i < M; ++i) {
        std::string nom, type;
        long long x, y, z;
        std::cin >> nom >> type >> x >> y >> z;
        long long jx = x, jy = y, jz = z;
        if (type == "S") {
            jx = x + ox;
            jz = z + oz;
        }
        long long vjx = jx - camX, vjy = jy - camY, vjz = jz - camZ;
        long long vmx = x - camX, vmy = y - camY, vmz = z - camZ;
        std::cout << nom << " JUSTE " << vjx << " " << vjy << " " << vjz << " MOITIE " << vmx << " " << vmy
                  << " " << vmz << "\n";
        if (vjx != vmx || vjy != vmy || vjz != vmz) decroches.push_back(nom);
    }
    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string &n : decroches) std::cout << " " << n;
    }
    std::cout << "\n";
    return 0;
}
