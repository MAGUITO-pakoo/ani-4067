#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>

static bool finitParCpp(const std::string &nom) {
    return nom.size() >= 4 && nom.compare(nom.size() - 4, 4, ".cpp") == 0;
}

int main() {
    int E = 0;
    std::cin >> E;
    std::set<std::string> externes;
    for (int i = 0; i < E; ++i) {
        std::string nom;
        std::cin >> nom;
        externes.insert(nom);
    }
    int F = 0;
    std::cin >> F;
    std::vector<std::string> ordre;
    std::map<std::string, std::vector<std::string>> inclut;
    for (int i = 0; i < F; ++i) {
        std::string nom;
        int k;
        std::cin >> nom >> k;
        ordre.push_back(nom);
        std::vector<std::string> liste;
        for (int j = 0; j < k; ++j) {
            std::string inc;
            std::cin >> inc;
            liste.push_back(inc);
        }
        inclut[nom] = liste;
    }

    int touchees = 0, unites = 0;
    for (const std::string &unite : ordre) {
        if (!finitParCpp(unite)) continue;
        ++unites;
        std::set<std::string> vus;
        std::map<std::string, std::string> parent;
        std::queue<std::string> file;
        vus.insert(unite);
        file.push(unite);
        std::string trouve;
        while (!file.empty() && trouve.empty()) {
            std::string courant = file.front();
            file.pop();
            for (const std::string &inc : inclut[courant]) {
                if (vus.count(inc)) continue;
                vus.insert(inc);
                parent[inc] = courant;
                if (externes.count(inc)) {
                    trouve = inc;
                    break;
                }
                if (inclut.count(inc)) file.push(inc);
            }
        }
        if (trouve.empty()) {
            std::cout << unite << " NON\n";
        } else {
            std::vector<std::string> chemin;
            std::string x = trouve;
            while (x != unite) {
                chemin.push_back(x);
                x = parent[x];
            }
            chemin.push_back(unite);
            std::cout << unite << " OUI ";
            for (size_t i = chemin.size(); i-- > 0;) {
                std::cout << chemin[i];
                if (i > 0) std::cout << ">";
            }
            std::cout << "\n";
            ++touchees;
        }
    }
    std::cout << "TOUCHEES " << touchees << " SUR " << unites << "\n";
    return 0;
}
