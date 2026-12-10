#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    int P = 0, C = 0;
    std::cin >> P >> C;
    std::vector<std::string> noms(C);
    for (int i = 0; i < C; ++i) std::cin >> noms[i];
    if (P == 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }
    std::map<std::string, int> indice;
    for (int i = 0; i < C; ++i) indice[noms[i]] = i;

    std::vector<std::string> personnes(P);
    std::vector<std::vector<int>> notesParIndice(P, std::vector<int>(C, 0));
    std::vector<std::vector<long long>> notesParPassage(P, std::vector<long long>(C, 0));
    std::vector<std::vector<int>> classements(P);

    for (int p = 0; p < P; ++p) {
        std::cin >> personnes[p];
        for (int k = 0; k < C; ++k) {
            std::string config;
            int note;
            std::cin >> config >> note;
            notesParIndice[p][indice[config]] = note;
            notesParPassage[p][k] = note;
        }
        std::vector<int> ordre(C);
        for (int i = 0; i < C; ++i) ordre[i] = i;
        std::stable_sort(ordre.begin(), ordre.end(), [&](int a, int b) {
            return notesParIndice[p][a] > notesParIndice[p][b];
        });
        classements[p] = ordre;
        std::cout << personnes[p];
        for (int i : ordre) std::cout << " " << noms[i];
        std::cout << "\n";
    }

    bool identiques = true;
    for (int p = 1; p < P; ++p) {
        if (classements[p] != classements[0]) identiques = false;
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << "\n";

    for (int i = 0; i < C; ++i) {
        long long somme = 0;
        for (int p = 0; p < P; ++p) somme += notesParIndice[p][i];
        std::cout << "MOYENNE " << noms[i] << " " << somme * 10 / P << "\n";
    }
    for (int k = 0; k < C; ++k) {
        long long somme = 0;
        for (int p = 0; p < P; ++p) somme += notesParPassage[p][k];
        std::cout << "PASSAGE " << k + 1 << " " << somme * 10 / P << "\n";
    }

    for (int rang = 0; rang < 2; ++rang) {
        const char *etiquette = (rang == 0) ? "PREMIER_PARTOUT" : "SECOND_PARTOUT";
        std::string reponse;
        if (rang < C) {
            int candidat = classements[0][rang];
            bool partout = true;
            for (int p = 1; p < P; ++p) {
                if (classements[p][rang] != candidat) partout = false;
            }
            if (partout) reponse = noms[candidat];
        }
        std::cout << etiquette << " " << (reponse.empty() ? "AUCUNE" : reponse) << "\n";
    }
    return 0;
}
