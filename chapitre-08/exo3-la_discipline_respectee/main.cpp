#include <iostream>
#include <string>

int main() {
    int n, N;
    std::cin >> n >> N;
    int prochaine = 0;
    bool emprunte = false, dessinee = false;
    bool aSoumettre = false, derniereVide = false;
    int soumises = 0, refus = 0, horsEmprunt = 0;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;
        if (ordre == "acquire") {
            if (emprunte) {
                std::cout << "ACQUIRE REFUSE\n";
                ++refus;
            } else {
                emprunte = true;
                dessinee = false;
                std::cout << "ACQUIRE " << prochaine << "\n";
            }
        } else if (ordre == "draw") {
            if (emprunte) {
                dessinee = true;
                std::cout << "DRAW " << prochaine << "\n";
            } else {
                std::cout << "DRAW HORS EMPRUNT\n";
                ++horsEmprunt;
            }
        } else if (ordre == "release") {
            if (!emprunte) {
                std::cout << "RELEASE REFUSE\n";
                ++refus;
            } else {
                derniereVide = !dessinee;
                aSoumettre = true;
                prochaine = (prochaine + 1) % n;
                emprunte = false;
                dessinee = false;
                std::cout << "RELEASE OK\n";
            }
        } else if (ordre == "submit") {
            if (emprunte) {
                std::cout << "SUBMIT REFUSE EMPRUNTEE\n";
                ++refus;
            } else if (!aSoumettre) {
                std::cout << "SUBMIT REFUSE RIEN\n";
                ++refus;
            } else {
                int j = (prochaine + n - 1) % n;
                std::cout << "SUBMIT " << j << (derniereVide ? " VIDE" : "") << "\n";
                aSoumettre = false;
                ++soumises;
            }
        }
    }
    std::cout << "SOUMISES " << soumises << "\n";
    std::cout << "REFUS " << refus << "\n";
    std::cout << "HORS EMPRUNT " << horsEmprunt << "\n";
    return 0;
}