#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    long long prochainePoignee = 101;
    long long courante = 0;
    long long index0 = 0;
    int images = 0, affichees = 0, noires = 0, perimees = 0;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;
        if (ordre == "cible") {
            long long w, h;
            std::cin >> w >> h;
            courante = prochainePoignee++;
            std::cout << "CIBLE " << courante << " " << w << " " << h << "\n";
        } else if (ordre == "chaine") {
            index0 = 0;
        } else if (ordre == "enregistre") {
            index0 = courante;
        } else if (ordre == "image") {
            ++images;
            if (index0 == 0) {
                std::cout << "IMAGE " << images << " NOIR\n";
                ++noires;
            } else if (index0 == courante) {
                std::cout << "IMAGE " << images << " AFFICHE " << index0 << "\n";
                ++affichees;
            } else {
                std::cout << "IMAGE " << images << " PERIMEE " << index0 << "\n";
                ++perimees;
            }
        }
    }
    std::cout << "AFFICHEES " << affichees << "\n";
    std::cout << "NOIRES " << noires << "\n";
    std::cout << "PERIMEES " << perimees << "\n";
    return 0;
}