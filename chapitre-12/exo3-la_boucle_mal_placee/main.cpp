#include <iostream>
#include <string>

int main() {
    long long v, dt, T;
    std::cin >> v >> dt >> T;
    int N = 0;
    std::cin >> N;
    std::cout << "ATTENDUE " << T * v * dt << "\n";
    int fausses = 0;
    for (int i = 1; i <= N; ++i) {
        long long E, K;
        std::string D;
        std::cin >> E >> D >> K;
        long long u = (D == "DEDANS") ? E : 1;
        long long position = T * u * v * dt / K;
        std::string verdict = "JUSTE";
        if (u > K) verdict = "TROP_VITE";
        else if (u < K) verdict = "TROP_LENT";
        if (verdict != "JUSTE") ++fausses;
        std::cout << i << " MAJ " << u << " POSITION " << position << " " << verdict << "\n";
    }
    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}
