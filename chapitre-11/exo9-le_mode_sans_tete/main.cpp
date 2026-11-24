#include <iostream>
#include <string>
#include <vector>

int main() {
    long long hz = 0;
    std::cin >> hz;
    std::string mode;
    std::cin >> mode;
    long long pose[5] = {0, 0, 0, 1700, 0};
    if (mode == "FIXE") {
        for (int i = 0; i < 5; ++i) std::cin >> pose[i];
    }
    long long T = 0;
    std::cin >> T;
    std::vector<long long> a(T), b(T);
    for (long long i = 0; i < T; ++i) std::cin >> a[i];
    for (long long i = 0; i < T; ++i) std::cin >> b[i];

    if (hz <= 1) hz = 72;
    long long periode = 1000000000LL / hz;
    std::cout << "PERIODE " << periode << "\n";
    std::cout << "POSE";
    for (int i = 0; i < 5; ++i) std::cout << " " << pose[i];
    std::cout << "\n";

    long long premierBrut = 0, premierRelatif = 0;
    for (long long t = 1; t <= T; ++t) {
        long long predA = a[t - 1] + periode;
        long long predB = b[t - 1] + periode;
        long long brut = predB - predA;
        long long relatif = (predB - (b[0] + periode)) - (predA - (a[0] + periode));
        std::cout << t << " BRUT " << brut << " RELATIF " << relatif << " SCRIPTE " << t * periode << "\n";
        if (brut != 0 && premierBrut == 0) premierBrut = t;
        if (relatif != 0 && premierRelatif == 0) premierRelatif = t;
    }
    if (premierBrut == 0) std::cout << "BRUT IDENTIQUE\n";
    else std::cout << "BRUT DIFFERENT " << premierBrut << "\n";
    if (premierRelatif == 0) std::cout << "RELATIF IDENTIQUE\n";
    else std::cout << "RELATIF DIFFERENT " << premierRelatif << "\n";
    return 0;
}
