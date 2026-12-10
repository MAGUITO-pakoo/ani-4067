#include <iostream>

int main() {
    long long L;
    long long px, pz;
    int N = 0;
    std::cin >> L >> px >> pz >> N;

    bool tenue = false;
    bool dernierValide = false;
    long long dernierX = 0, dernierZ = 0;
    int sauts = 0;

    for (int i = 1; i <= N; ++i) {
        long long g, ox, oy, oz, dx, dy, dz;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;
        if (g == 1) {
            bool valide = false;
            long long x = 0, z = 0;
            if (dy < 0) {
                x = ox + dx * oy / (-dy);
                z = oz + dz * oy / (-dy);
                valide = (x >= -L && x <= L && z >= -L && z <= L);
            }
            if (valide) std::cout << i << " VISE " << x << " " << z << "\n";
            else std::cout << i << " VISE HORS\n";
            dernierValide = valide;
            dernierX = x;
            dernierZ = z;
            tenue = true;
        } else {
            if (tenue) {
                if (dernierValide) {
                    px = dernierX;
                    pz = dernierZ;
                    ++sauts;
                    std::cout << i << " SAUT " << px << " " << pz << "\n";
                } else {
                    std::cout << i << " ANNULE\n";
                }
            }
            tenue = false;
        }
    }
    std::cout << "POSITION " << px << " " << pz << "\n";
    std::cout << "SAUTS " << sauts << "\n";
    return 0;
}
