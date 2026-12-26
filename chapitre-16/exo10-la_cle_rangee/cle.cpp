#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

static std::string normalise(std::string s) {
    for (char& c : s) {
        if (c == '\\') c = '/';
        else if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    while (!s.empty() && s.back() == '/') s.pop_back();
    return s;
}

static std::string dossier(const std::string& chemin) {
    size_t p = chemin.rfind('/');
    return p == std::string::npos ? std::string() : chemin.substr(0, p);
}

int main() {
    std::string machine, depot;
    int K;
    if (!(std::cin >> machine >> depot >> K)) return 0;
    std::string prefixe = normalise(depot) + "/";
    std::set<std::pair<std::string, std::string>> endroits;
    bool toutesIci = true, dansDepot = false;
    for (int i = 1; i <= K; ++i) {
        std::string m, chemin;
        std::cin >> m >> chemin;
        chemin = normalise(chemin);
        bool ici = (m == machine);
        bool dedans = ici && chemin.compare(0, prefixe.size(), prefixe) == 0;
        if (!ici) toutesIci = false;
        if (dedans) dansDepot = true;
        endroits.insert(std::make_pair(m, dossier(chemin)));
        std::printf("%d %s %s\n", i, ici ? "ICI" : "AILLEURS", dedans ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT");
    }
    std::string mm, mchemin;
    std::cin >> mm >> mchemin;
    std::pair<std::string, std::string> endroitMdp = std::make_pair(mm, dossier(normalise(mchemin)));
    std::printf("ENDROITS %d\n", static_cast<int>(endroits.size()));
    bool probleme = dansDepot;
    if (endroits.size() < 3) {
        std::printf("MANQUE_ENDROITS\n");
        probleme = true;
    }
    if (toutesIci) {
        std::printf("AUCUNE_COPIE_AILLEURS\n");
        probleme = true;
    }
    if (endroits.count(endroitMdp)) {
        std::printf("MOT_DE_PASSE_A_COTE\n");
        probleme = true;
    }
    std::printf(probleme ? "FICHE_A_REPRENDRE\n" : "FICHE_VALIDE\n");
    return 0;
}
