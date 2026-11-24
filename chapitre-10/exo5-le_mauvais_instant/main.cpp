#include <iostream>
#include <string>

static long long absolu(long long v) { return v < 0 ? -v : v; }

int main() {
    long long w;
    int T;
    std::cin >> w >> T;
    int fausses = 0;
    long long pireCasque = 0, pireSimulateur = 0;

    for (int t = 1; t <= T; ++t) {
        long long P, S, A;
        std::string M;
        std::cin >> P >> S >> A >> M;
        long long lacetRendu = w * P;
        long long soumise = (M == "R") ? w * P : w * S;
        long long casque = soumise - lacetRendu;
        long long simulateur = w * A - w * P;
        std::cout << t << " CASQUE " << casque << " SIMULATEUR " << simulateur << "\n";
        if (casque != 0) ++fausses;
        if (absolu(casque) > pireCasque) pireCasque = absolu(casque);
        if (absolu(simulateur) > pireSimulateur) pireSimulateur = absolu(simulateur);
    }
    std::cout << "FAUSSES " << fausses << "\n";
    std::cout << "PIRE CASQUE " << pireCasque << "\n";
    std::cout << "PIRE SIMULATEUR " << pireSimulateur << "\n";
    return 0;
}
