#include <iostream>
#include <string>

static void retirerCR(std::string &s) {
    if (!s.empty() && s.back() == '\r') s.pop_back();
}

int main() {
    std::string ligne;
    std::getline(std::cin, ligne);
    int K = std::stoi(ligne);

    for (int i = 1; i <= K; ++i) {
        std::string registre;
        std::getline(std::cin, registre);
        retirerCR(registre);
        std::getline(std::cin, ligne);
        int L = std::stoi(ligne);
        std::string texte;
        for (int j = 0; j < L; ++j) {
            std::getline(std::cin, ligne);
            retirerCR(ligne);
            texte += ligne;
            texte += "\n";
        }

        if (registre == "-") {
            std::cout << i << " REGISTRE AUCUN\n";
            continue;
        }
        std::cout << i << " MANIFESTE " << registre << "\n";
        if (L == -1) {
            std::cout << i << " ECHEC ILLISIBLE\n";
            continue;
        }
        const std::string cle = "\"library_path\"";
        size_t pos = texte.find(cle);
        if (pos == std::string::npos) {
            std::cout << i << " ECHEC CLE\n";
            continue;
        }
        size_t deuxPoints = texte.find(':', pos + cle.size());
        if (deuxPoints == std::string::npos) {
            std::cout << i << " ECHEC DEUX_POINTS\n";
            continue;
        }
        size_t g1 = texte.find('"', deuxPoints + 1);
        size_t g2 = (g1 == std::string::npos) ? std::string::npos : texte.find('"', g1 + 1);
        if (g1 == std::string::npos || g2 == std::string::npos) {
            std::cout << i << " ECHEC GUILLEMET\n";
            continue;
        }
        std::string brut = texte.substr(g1 + 1, g2 - g1 - 1);
        std::string valeur;
        for (size_t k = 0; k < brut.size(); ++k) {
            if (brut[k] == '\\' && k + 1 < brut.size() && brut[k + 1] == '\\') continue;
            valeur += brut[k];
        }
        if (valeur.empty()) {
            std::cout << i << " ECHEC VIDE\n";
            continue;
        }
        std::cout << i << " VALEUR " << valeur << "\n";
        bool absolu = (valeur.size() >= 2 && valeur[1] == ':') || valeur[0] == '\\' || valeur[0] == '/';
        std::string charge;
        if (absolu) {
            std::cout << i << " ABSOLU\n";
            charge = valeur;
        } else {
            std::cout << i << " RELATIF\n";
            size_t sep = registre.find_last_of("\\/");
            charge = registre.substr(0, sep + 1) + valeur;
        }
        std::cout << i << " CHARGE " << charge << "\n";
    }
    return 0;
}
