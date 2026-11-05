#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    long long acceptees = 0, occupes = 0, gauche = 0, droit = 0, sansNom = 0;

    for (int i = 0; i < N; ++i) {
        long long w, h, images;
        int oeil;
        std::string nom;
        std::cin >> w >> h >> images >> oeil >> nom;
        bool anonyme = (nom == "-");
        std::string affiche = anonyme ? "SANS-NOM" : nom;

        if (w == 0 || h == 0) {
            std::cout << "REFUSEE " << affiche << " TAILLE\n";
        } else if (images == 0 || images > 4) {
            std::cout << "REFUSEE " << affiche << " IMAGES\n";
        } else {
            std::cout << "CHAINE " << affiche << " " << w << " " << h << " "
                      << images << " " << (oeil == 0 ? "GAUCHE" : "DROIT") << "\n";
            ++acceptees;
            occupes += images;
            if (oeil == 0) ++gauche; else ++droit;
            if (anonyme) ++sansNom;
        }
    }
    std::cout << "ACCEPTEES " << acceptees << "\n";
    std::cout << "EMPLACEMENTS " << 4 * acceptees << "\n";
    std::cout << "OCCUPES " << occupes << "\n";
    std::cout << "GAUCHE " << gauche << "\n";
    std::cout << "DROIT " << droit << "\n";
    std::cout << "SANS NOM " << sansNom << "\n";
    return 0;
}