#include <iostream>
#include <string>
#include <vector>

static bool estIdent(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

static bool estMajChiffre(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

static std::string sansDebut(const std::string &s) {
    size_t i = 0;
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) ++i;
    return s.substr(i);
}

int main() {
    long long N = 0;
    std::cin >> N;
    std::string ligne;
    std::getline(std::cin, ligne);

    std::vector<std::string> lignes;
    for (long long i = 0; i < N; ++i) {
        std::getline(std::cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        lignes.push_back(ligne);
    }

    long long entete = 0;
    std::vector<std::string> variables;
    for (const std::string &l : lignes) {
        if (sansDebut(l).compare(0, 2, "//") != 0) break;
        ++entete;
        for (size_t i = 0; i + 3 <= l.size(); ++i) {
            if (l.compare(i, 3, "NK_") != 0) continue;
            if (i > 0 && estIdent(l[i - 1])) continue;
            size_t j = i + 3;
            while (j < l.size() && estMajChiffre(l[j])) ++j;
            if (j > i + 3 && j < l.size() && l[j] == '=') {
                std::string nom = l.substr(i, j - i);
                bool deja = false;
                for (const std::string &v : variables) {
                    if (v == nom) deja = true;
                }
                if (!deja) variables.push_back(nom);
            }
        }
    }

    std::cout << "ENTETE " << entete << "\n";
    std::cout << "IGNOREES " << N - entete << "\n";
    if (variables.empty()) {
        std::cout << "VARIABLE AUCUNE\n";
    } else {
        for (const std::string &v : variables) std::cout << "VARIABLE " << v << "\n";
    }
    std::cout << "PART " << (N == 0 ? 0 : 100 * entete / N) << "\n";
    return 0;
}
