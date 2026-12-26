#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static std::string normalise(std::string s) {
    for (char& c : s) {
        if (c == '\\') c = '/';
        else if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    while (!s.empty() && s.back() == '/') s.pop_back();
    return s;
}

struct Appareil {
    std::string serie, etat, abi;
};

int main() {
    int S;
    if (!(std::cin >> S)) S = 0;
    if (S == 0) {
        std::printf("AUCUN\n");
        return 0;
    }
    for (int s = 1; s <= S; ++s) {
        std::string config, depot, cle, journal, mode;
        int D;
        std::cin >> config >> depot >> cle >> journal >> D;
        std::vector<Appareil> app(D);
        for (int i = 0; i < D; ++i) std::cin >> app[i].serie >> app[i].etat >> app[i].abi;
        std::cin >> mode;
        int codes[4] = {0, 0, 0, 0};
        if (mode == "POUR_DE_VRAI")
            for (int i = 0; i < 4; ++i) std::cin >> codes[i];

        if (config != "Release") {
            std::printf("%d ARRET CONFIGURATION\n", s);
            continue;
        }
        std::printf("%d OK CONFIGURATION\n", s);
        if (cle == "AUCUNE") {
            std::printf("%d ARRET CLE_ABSENTE\n", s);
            continue;
        }
        std::string d = normalise(depot) + "/";
        std::string k = normalise(cle);
        if (k.compare(0, d.size(), d) == 0) {
            std::printf("%d ARRET CLE_DANS_LE_DEPOT\n", s);
            continue;
        }
        std::printf("%d OK CLE\n", s);
        if (journal == "OUI") std::printf("%d OK JOURNAL\n", s);
        else std::printf("%d REMARQUE JOURNAL\n", s);
        std::vector<Appareil> prets;
        bool nonAutorise = false, horsLigne = false;
        for (const Appareil& a : app) {
            if (a.etat == "device") prets.push_back(a);
            else if (a.etat == "unauthorized") nonAutorise = true;
            else if (a.etat == "offline") horsLigne = true;
        }
        if (prets.empty()) {
            if (nonAutorise) std::printf("%d ARRET NON_AUTORISE\n", s);
            else if (horsLigne) std::printf("%d ARRET HORS_LIGNE\n", s);
            else std::printf("%d ARRET AUCUN_APPAREIL\n", s);
            continue;
        }
        std::printf("%d OK APPAREILS %d\n", s, static_cast<int>(prets.size()));
        bool melanges = false;
        for (const Appareil& a : prets)
            if (a.abi != prets[0].abi) melanges = true;
        if (melanges) {
            std::printf("%d ARRET ABI_MELANGEES\n", s);
            continue;
        }
        std::printf("%d OK ABI %s\n", s, prets[0].abi.c_str());
        std::printf("%d TOUT_PASSE\n", s);
        if (mode != "POUR_DE_VRAI") {
            std::printf("%d RIEN_FAIT\n", s);
            continue;
        }
        const char* etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};
        bool echec = false;
        for (int i = 0; i < 4; ++i) {
            if (codes[i] == 0) {
                std::printf("%d FAIT %s\n", s, etapes[i]);
            } else {
                std::printf("%d ECHEC %s\n", s, etapes[i]);
                echec = true;
                break;
            }
        }
        if (!echec) std::printf("%d LIVRE\n", s);
    }
    return 0;
}
