#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static void retirerCR(std::string &s) {
    if (!s.empty() && s.back() == '\r') s.pop_back();
}

// Lit un nombre a partir de pos. Rend faux s'il n'y a aucun chiffre.
static bool lireNombre(const std::string &s, size_t &pos, long long &valeur) {
    size_t i = pos;
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) ++i;
    bool negatif = false;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) {
        negatif = (s[i] == '-');
        ++i;
    }
    size_t debut = i;
    long long v = 0;
    while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
        v = v * 10 + (s[i] - '0');
        ++i;
    }
    pos = i;
    if (i == debut) {
        valeur = 0;
        return false;
    }
    valeur = negatif ? -v : v;
    return true;
}

static std::string interrupteur(const std::string &v) {
    if (v[0] == '0' || v == "false") return "NON";
    return "OUI";
}

int main() {
    std::string ligne;
    std::getline(std::cin, ligne);
    std::istringstream flux(ligne);
    std::string backend, demi, profondeur, liste;
    long long hz = 0, latence = 0;
    flux >> backend >> hz >> demi >> profondeur >> liste >> latence;

    std::string loader;
    std::getline(std::cin, loader);
    retirerCR(loader);

    std::getline(std::cin, ligne);
    retirerCR(ligne);
    bool fixe = false;
    long long pose[5] = {0, 0, 0, 0, 0};
    {
        std::istringstream f(ligne);
        std::string mode;
        f >> mode;
        if (mode == "FIXE") {
            fixe = true;
            for (int i = 0; i < 5; ++i) f >> pose[i];
        }
    }

    std::getline(std::cin, ligne);
    int M = 0;
    {
        std::istringstream f(ligne);
        f >> M;
    }

    int appliquees = 0, ignorees = 0;
    for (int m = 0; m < M; ++m) {
        std::getline(std::cin, ligne);
        retirerCR(ligne);
        size_t egal = ligne.find('=');
        if (egal == std::string::npos) {
            ++ignorees;
            continue;
        }
        std::string nom = ligne.substr(0, egal);
        std::string valeur = ligne.substr(egal + 1);
        bool pris = false;
        if (!valeur.empty()) {
            if (nom == "NK_XR_BACKEND") {
                if (valeur == "openxr") {
                    backend = "OPENXR";
                    pris = true;
                }
            } else if (nom == "NK_XR_HZ") {
                size_t p = 0;
                lireNombre(valeur, p, hz);
                pris = true;
            } else if (nom == "NK_XR_SIM_LATENCY_MS") {
                size_t p = 0;
                lireNombre(valeur, p, latence);
                pris = true;
            } else if (nom == "NK_XR_HALF_RATE") {
                demi = interrupteur(valeur);
                pris = true;
            } else if (nom == "NK_XR_DEPTH_LAYER") {
                profondeur = interrupteur(valeur);
                pris = true;
            } else if (nom == "NK_XR_LIST_EXT") {
                liste = interrupteur(valeur);
                pris = true;
            } else if (nom == "NK_XR_OPENXR_LOADER") {
                loader = valeur;
                pris = true;
            } else if (nom == "NK_XR_SIM_POSE") {
                long long lus[5];
                int n = 0;
                size_t p = 0;
                while (n < 5 && p < valeur.size()) {
                    long long v;
                    if (!lireNombre(valeur, p, v)) break;
                    lus[n++] = v;
                    while (p < valeur.size() && (valeur[p] == ',' || valeur[p] == ' ')) ++p;
                }
                if (n == 5) {
                    fixe = true;
                    for (int i = 0; i < 5; ++i) pose[i] = lus[i];
                    pris = true;
                }
            }
        }
        if (pris) ++appliquees; else ++ignorees;
    }

    std::cout << "BACKEND " << backend << "\n";
    std::cout << "HZ " << hz << "\n";
    std::cout << "DEMI " << demi << "\n";
    std::cout << "PROFONDEUR " << profondeur << "\n";
    std::cout << "LISTE " << liste << "\n";
    std::cout << "LOADER " << loader << "\n";
    std::cout << "LATENCE " << latence << "\n";
    if (fixe) {
        std::cout << "POSE FIXE";
        for (int i = 0; i < 5; ++i) std::cout << " " << pose[i];
        std::cout << "\n";
    } else {
        std::cout << "POSE LIBRE\n";
    }
    std::cout << "APPLIQUEES " << appliquees << "\n";
    std::cout << "IGNOREES " << ignorees << "\n";
    return 0;
}
