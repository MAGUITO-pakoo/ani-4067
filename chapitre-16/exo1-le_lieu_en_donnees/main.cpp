#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <vector>

static int numeroDe(const std::map<int, std::string>& lieu, const std::string& nom) {
    for (const auto& p : lieu)
        if (p.second == nom) return p.first;
    return 0;
}

static std::string nomDe(const std::map<int, std::string>& lieu, int id) {
    auto it = lieu.find(id);
    return it == lieu.end() ? "ABSENT" : it->second;
}

int main() {
    int N;
    if (!(std::cin >> N)) N = 0;
    std::map<int, std::string> stable, reutilise;
    int compteur = 1;
    std::vector<int> gardeS, gardeR;
    std::vector<std::string> gardeNom;
    int erreurs = 0;
    for (int i = 0; i < N; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "AJOUT") {
            std::string nom;
            std::cin >> nom;
            stable[compteur] = nom;
            ++compteur;
            int id = 1;
            while (reutilise.count(id)) ++id;
            reutilise[id] = nom;
        } else if (op == "SUPPR") {
            std::string nom;
            std::cin >> nom;
            int a = numeroDe(stable, nom);
            if (a) stable.erase(a);
            int b = numeroDe(reutilise, nom);
            if (b) reutilise.erase(b);
        } else if (op == "GARDE") {
            std::string nom;
            std::cin >> nom;
            gardeS.push_back(numeroDe(stable, nom));
            gardeR.push_back(numeroDe(reutilise, nom));
            gardeNom.push_back(nom);
        } else if (op == "RETROUVE") {
            int g;
            std::cin >> g;
            int idx = g - 1;
            std::string x = nomDe(stable, gardeS[idx]);
            std::string y = nomDe(reutilise, gardeR[idx]);
            if (y != "ABSENT" && y != gardeNom[idx]) ++erreurs;
            std::printf("%d STABLE %s REUTILISE %s\n", g, x.c_str(), y.c_str());
        }
    }
    if (stable.empty()) {
        std::printf("AUCUN\n");
    } else {
        for (const auto& p : stable) std::printf("%d %s\n", p.first, p.second.c_str());
    }
    std::printf("PROCHAIN %d\n", compteur);
    std::printf("ERREURS %d\n", erreurs);
    return 0;
}
