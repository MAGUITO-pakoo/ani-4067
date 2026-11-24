#include <iostream>
#include <set>
#include <string>
#include <vector>

static std::vector<std::string> lireListe() {
    int n = 0;
    std::cin >> n;
    std::vector<std::string> noms;
    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::cin >> nom;
        noms.push_back(nom);
    }
    return noms;
}

int main() {
    std::vector<std::string> a = lireListe();
    std::vector<std::string> b = lireListe();
    std::set<std::string> ensA(a.begin(), a.end());
    std::set<std::string> ensB(b.begin(), b.end());

    int communs = 0;
    for (const std::string &nom : ensA) {
        if (ensB.count(nom)) ++communs;
    }
    std::cout << "DEUX " << communs << "\n";

    int differentes = 0;
    std::set<std::string> vus;
    for (const std::string &nom : a) {
        if (!ensB.count(nom) && !vus.count(nom)) {
            std::cout << "SEUL_A " << nom << "\n";
            vus.insert(nom);
            ++differentes;
        }
    }
    vus.clear();
    for (const std::string &nom : b) {
        if (!ensA.count(nom) && !vus.count(nom)) {
            std::cout << "SEUL_B " << nom << "\n";
            vus.insert(nom);
            ++differentes;
        }
    }
    std::set<std::string> reunion = ensA;
    reunion.insert(ensB.begin(), ensB.end());
    std::cout << "DIFFERENTES " << differentes << " SUR " << reunion.size() << "\n";
    return 0;
}
