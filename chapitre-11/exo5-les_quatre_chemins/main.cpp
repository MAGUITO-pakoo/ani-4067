#include <iostream>
#include <string>

int main() {
    int K = 0;
    std::cin >> K;
    if (K == 0) {
        std::cout << "AUCUNE MACHINE\n";
        return 0;
    }
    for (int i = 1; i <= K; ++i) {
        std::string D, V, L, R, B, G;
        std::cin >> D >> V >> L >> R >> B >> G;
        int chargees = 0, liberees = 0;
        bool casque = false;
        auto dire = [&](const std::string &s) { std::cout << i << " " << s << "\n"; };

        if (D == "SIMULATEUR") {
            dire("BACKEND SIMULATEUR DEMANDE");
        } else {
            bool biblio = false, entree = false;
            std::string source;
            if (V != "-") {
                if (V == "ABSENT") {
                    dire("VARIABLE IGNOREE");
                } else {
                    ++chargees;
                    biblio = true;
                    entree = (V == "BON");
                    source = "VARIABLE";
                    dire("VARIABLE CHARGEE");
                }
            }
            if (!biblio) {
                if (L == "ABSENT") {
                    dire("LOADER ABSENT");
                } else {
                    ++chargees;
                    biblio = true;
                    entree = (L == "BON");
                    source = "LOADER";
                    dire("LOADER CHARGE");
                }
            }
            if (biblio && !entree) {
                dire("SANS_ENTREE");
                ++liberees;
                biblio = false;
            }
            if (!entree) {
                dire("DIRECT " + R);
                if (R == "NEGO_KO" || R == "BON") {
                    ++chargees;
                    biblio = true;
                    if (R == "BON") {
                        entree = true;
                        source = "DIRECT";
                    }
                }
            }
            if (!entree) {
                dire("BACKEND INDISPONIBLE");
                if (biblio) {
                    ++liberees;
                    biblio = false;
                }
            } else {
                dire("BACKEND OPENXR " + source);
                if (B == "NON") {
                    ++liberees;
                    biblio = false;
                    dire("LIAISON ECHOUEE");
                } else {
                    casque = true;
                }
            }
        }

        if (casque) dire("NIVEAU 1 CASQUE");
        else if (G == "OUI") dire("NIVEAU 2 SIMULATEUR CARTE");
        else dire("NIVEAU 3 SIMULATEUR LOGICIEL");
        std::cout << i << " CHARGEES " << chargees << " LIBEREES " << liberees << "\n";
    }
    return 0;
}
