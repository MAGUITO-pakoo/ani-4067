#include <iostream>
#include <string>
#include <vector>

static bool estEntier(const std::string &s, long long mini, long long maxi) {
    if (s.empty() || s.size() > 9) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    long long v = std::stoll(s);
    return v >= mini && v <= maxi;
}

static bool dans(const std::string &v, const std::vector<std::string> &permises) {
    for (const std::string &p : permises) {
        if (v == p) return true;
    }
    return false;
}

int main() {
    int N = 0;
    std::cin >> N;

    const std::string cles[5] = {"deplacement", "rotation", "angle", "vignettage", "vitesse"};
    std::string valeur[5] = {"teleportation", "crans", "30", "modere", "2500"};
    bool choisi[5] = {false, false, false, false, false};
    std::vector<std::string> refuses, inconnues;

    for (int i = 0; i < N; ++i) {
        std::string cle, v;
        std::cin >> cle >> v;
        int k = -1;
        for (int j = 0; j < 5; ++j) {
            if (cle == cles[j]) k = j;
        }
        if (k < 0) {
            inconnues.push_back(cle);
            continue;
        }
        bool ok = false;
        switch (k) {
            case 0: ok = dans(v, {"teleportation", "continu"}); break;
            case 1: ok = dans(v, {"crans", "continue"}); break;
            case 2: ok = estEntier(v, 15, 90); break;
            case 3: ok = dans(v, {"aucun", "leger", "modere", "fort"}); break;
            default: ok = estEntier(v, 1000, 3000); break;
        }
        if (ok) {
            valeur[k] = v;
            choisi[k] = true;
        } else {
            refuses.push_back(cle);
        }
    }
    for (int j = 0; j < 5; ++j) {
        std::cout << cles[j] << " " << valeur[j] << " " << (choisi[j] ? "CHOISI" : "DEFAUT") << "\n";
    }
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";
    std::cout << "REFUSES";
    if (refuses.empty()) std::cout << " AUCUN";
    for (const std::string &c : refuses) std::cout << " " << c;
    std::cout << "\n";
    std::cout << "INCONNUES";
    if (inconnues.empty()) std::cout << " AUCUNE";
    for (const std::string &c : inconnues) std::cout << " " << c;
    std::cout << "\n";
    return 0;
}
