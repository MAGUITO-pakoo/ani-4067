#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static std::string sansCouleurs(const std::string& s) {
    std::string r;
    size_t i = 0;
    while (i < s.size()) {
        size_t debut = std::string::npos;
        if (s.compare(i, 3, "^[[") == 0) debut = i + 3;
        else if (s[i] == '\x1b' && i + 1 < s.size() && s[i + 1] == '[') debut = i + 2;
        if (debut != std::string::npos) {
            size_t j = debut;
            while (j < s.size() && ((s[j] >= '0' && s[j] <= '9') || s[j] == ';')) ++j;
            if (j < s.size() && s[j] == 'm') {
                i = j + 1;
                continue;
            }
        }
        r += s[i];
        ++i;
    }
    return r;
}

static bool estSerie(const std::string& s) {
    std::string base = s;
    size_t deux = s.find(':');
    if (deux != std::string::npos) {
        std::string port = s.substr(deux + 1);
        if (port.empty()) return false;
        for (char c : port)
            if (c < '0' || c > '9') return false;
        base = s.substr(0, deux);
    }
    bool alnum = false;
    for (char c : base) {
        bool lettre = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool chiffre = (c >= '0' && c <= '9');
        if (lettre || chiffre) alnum = true;
        else if (c != '.' && c != '_' && c != '-') return false;
    }
    return alnum;
}

struct Appareil {
    std::string serie, etat, abi;
};

int main() {
    std::string ligne;
    bool entete = false;
    std::vector<Appareil> app;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        std::istringstream in(sansCouleurs(ligne));
        std::vector<std::string> champs;
        std::string m;
        while (in >> m) champs.push_back(m);
        if (!entete) {
            if (!champs.empty() && champs[0] == "SERIAL") entete = true;
            continue;
        }
        if (champs.size() >= 4 && estSerie(champs[0])) {
            Appareil a = {champs[0], champs[1], champs.back()};
            app.push_back(a);
        }
    }
    int prets = 0;
    bool nonAutorise = false, horsLigne = false, melanges = false;
    const Appareil* premier = nullptr;
    for (size_t i = 0; i < app.size(); ++i) {
        std::printf("%d %s %s\n", static_cast<int>(i + 1), app[i].serie.c_str(), app[i].etat.c_str());
        if (app[i].etat == "device") {
            ++prets;
            if (!premier) premier = &app[i];
            else if (app[i].abi != premier->abi) melanges = true;
        } else if (app[i].etat == "unauthorized") {
            nonAutorise = true;
        } else if (app[i].etat == "offline") {
            horsLigne = true;
        }
    }
    std::printf("APPAREILS %d PRETS %d\n", static_cast<int>(app.size()), prets);
    if (prets == 0) {
        if (nonAutorise) std::printf("NON_AUTORISE\n");
        else if (horsLigne) std::printf("HORS_LIGNE\n");
        else std::printf("AUCUN\n");
    } else if (melanges) {
        std::printf("ABI_MELANGEES\n");
    } else {
        std::printf("CIBLE %s %s\n", premier->serie.c_str(), premier->abi.c_str());
    }
    return 0;
}
