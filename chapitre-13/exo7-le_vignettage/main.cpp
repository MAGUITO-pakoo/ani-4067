#include <iostream>

int main() {
    long long vmax, F, Pf, Po, hz;
    int N = 0;
    std::cin >> vmax >> F >> Pf >> Po >> hz >> N;
    long long c = 0, maxi = 0;
    int assombries = 0;
    for (int i = 1; i <= N; ++i) {
        long long vitesse;
        std::cin >> vitesse;
        if (vitesse > vmax) vitesse = vmax;
        long long cible = F * vitesse / vmax;
        if (cible > c) {
            c += Pf;
            if (c > cible) c = cible;
        } else if (cible < c) {
            c -= Po;
            if (c < cible) c = cible;
        }
        if (c > maxi) maxi = c;
        if (c > 0) ++assombries;
        std::cout << i << " " << cible << " " << c << "\n";
    }
    long long nFerme = (F + Pf - 1) / Pf;
    long long nOuvre = (F + Po - 1) / Po;
    std::cout << "FERMETURE " << nFerme << " IMAGES " << nFerme * 1000 / hz << " MS\n";
    std::cout << "OUVERTURE " << nOuvre << " IMAGES " << nOuvre * 1000 / hz << " MS\n";
    std::cout << "MAX " << maxi << " IMAGES_ASSOMBRIES " << assombries << "\n";
    return 0;
}
