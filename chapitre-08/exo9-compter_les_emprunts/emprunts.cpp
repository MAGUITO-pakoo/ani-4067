#include <iostream>
#include <string>

int main() {
    int n, N;
    std::cin >> n >> N;
    bool emprunte = false;
    int reussies = 0, refusees = 0, liberations = 0, premiereFuite = 0;

    for (int t = 1; t <= N; ++t) {
        std::string mot;
        std::cin >> mot;
        if (emprunte) {
            ++refusees;
            std::cout << t << " BLOQUEE\n";
            continue;
        }
        emprunte = true;
        ++reussies;
        if (mot == "sortie") {
            std::cout << t << " FUITE\n";
            if (premiereFuite == 0) premiereFuite = t;
        } else if (mot == "double") {
            ++refusees;
            emprunte = false;
            ++liberations;
            std::cout << t << " DOUBLE\n";
        } else {
            emprunte = false;
            ++liberations;
            std::cout << t << " OK\n";
        }
    }
    std::cout << "REUSSIES " << reussies << "\n";
    std::cout << "REFUSEES " << refusees << "\n";
    std::cout << "LIBERATIONS " << liberations << "\n";
    std::cout << "ECART " << reussies - liberations << "\n";
    if (premiereFuite == 0) std::cout << "PREMIERE FUITE AUCUNE\n";
    else std::cout << "PREMIERE FUITE " << premiereFuite << "\n";
    return 0;
}