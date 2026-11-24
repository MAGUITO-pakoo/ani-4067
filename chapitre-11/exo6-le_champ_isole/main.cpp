#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static bool estIdent(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

static bool contientNom(const std::string &texte, const std::string &nom) {
    if (nom.empty()) return false;
    size_t pos = texte.find(nom);
    while (pos != std::string::npos) {
        bool avantOk = (pos == 0) || !estIdent(texte[pos - 1]);
        size_t fin = pos + nom.size();
        bool apresOk = (fin >= texte.size()) || !estIdent(texte[fin]);
        if (avantOk && apresOk) return true;
        pos = texte.find(nom, pos + 1);
    }
    return false;
}

static bool contientUn(const std::string &texte, const std::vector<std::string> &noms) {
    for (const std::string &n : noms) {
        if (contientNom(texte, n)) return true;
    }
    return false;
}

static void lireListe(std::vector<std::string> &noms) {
    std::string ligne;
    std::getline(std::cin, ligne);
    std::istringstream flux(ligne);
    std::string marque;
    int k = 0;
    flux >> marque >> k;
    for (int i = 0; i < k; ++i) {
        std::string n;
        flux >> n;
        noms.push_back(n);
    }
}

int main() {
    std::vector<std::string> decisionsNoms, definis;
    lireListe(decisionsNoms);
    lireListe(definis);
    std::string ligne;
    std::getline(std::cin, ligne);
    int N = 0;
    {
        std::istringstream flux(ligne);
        flux >> N;
    }

    int decisions = 0, fuites = 0, definisFautes = 0;
    for (int l = 1; l <= N; ++l) {
        std::getline(std::cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        size_t espace = ligne.find(' ');
        std::string zone = (espace == std::string::npos) ? ligne : ligne.substr(0, espace);
        std::string texte = (espace == std::string::npos) ? "" : ligne.substr(espace + 1);

        size_t i = 0;
        while (i < texte.size() && (texte[i] == ' ' || texte[i] == '\t')) ++i;
        if (texte.compare(i, 2, "//") == 0) continue;

        if (contientUn(texte, decisionsNoms)) {
            if (zone == "INIT") {
                ++decisions;
            } else if (zone == "BOUCLE" || zone == "SCENE") {
                std::cout << "FUITE " << l << " " << zone << "\n";
                ++fuites;
            }
        }
        if (zone != "FABRIQUE" && contientUn(texte, definis)) {
            std::cout << "DEFINI " << l << " " << zone << "\n";
            ++definisFautes;
        }
    }
    std::cout << "DECISIONS " << decisions << "\n";
    std::cout << "FUITES " << fuites << "\n";
    std::cout << "DEFINIS " << definisFautes << "\n";
    std::cout << "ABSTRACTION " << ((fuites == 0 && definisFautes == 0) ? "TENUE" : "FUIT") << "\n";
    return 0;
}
