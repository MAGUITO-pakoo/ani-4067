#include <iostream>
#include <string>

int main() {
    std::string P;
    int T;
    std::cin >> P >> T;
    std::string mot;
    if (T > 0) std::cin >> mot;

    bool ouverte = false;
    int rendues = 0, perdues = 0, erreurs = 0, premierRefus = 0;

    for (int t = 1; t <= T; ++t) {
        bool signe = (mot[t - 1] == '1');
        bool rendre = false;

        bool waitOk = !ouverte;
        if (waitOk) {
            rendre = signe;
        } else {
            ++erreurs;
            if (premierRefus == 0) premierRefus = t;
        }

        bool beginOk = !ouverte;
        if (beginOk) {
            ouverte = true;
        } else {
            ++erreurs;
        }

        if (rendre) ++rendues;
        if (signe && !rendre) ++perdues;

        std::string e = "-";
        if (P == "TOUJOURS" || rendre) {
            if (ouverte) {
                ouverte = false;
                e = "OK";
            } else {
                e = "REFUSE";
                ++erreurs;
            }
        }
        std::cout << t << " " << (waitOk ? "OK" : "REFUSE") << " "
                  << (beginOk ? "OK" : "REFUSE") << " "
                  << (rendre ? "OUI" : "NON") << " " << e << "\n";
    }
    std::cout << "RENDUES " << rendues << "\n";
    std::cout << "PERDUES " << perdues << "\n";
    std::cout << "ERREURS " << erreurs << "\n";
    if (premierRefus == 0) std::cout << "PREMIER REFUS AUCUN\n";
    else std::cout << "PREMIER REFUS " << premierRefus << "\n";
    return 0;
}
