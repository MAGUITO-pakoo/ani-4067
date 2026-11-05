#include <iostream>
#include <string>
#include <vector>

int main() {
    int n, T;
    long long x0, v;
    std::cin >> n >> T >> x0 >> v;
    std::string modes;
    std::cin >> modes;

    std::vector<int> slot(n, 0);
    int prochaine = 0;
    bool aPrecedent = false;
    long long posPrec = 0;
    bool auMoinsUnSaut = false;
    long long sautMin = 0, sautMax = 0;

    for (int t = 1; t <= T; ++t) {
        char mode = modes[t - 1];
        int emprunte = prochaine;
        slot[emprunte] = t;

        int index = emprunte;
        if (mode == 'P') index = (prochaine + n - 1) % n;
        prochaine = (prochaine + 1) % n;
        if (mode == 'D') index = (prochaine + n - 1) % n;

        int f = slot[index];
        if (f == 0) {
            std::cout << t << " NOIR -\n";
            aPrecedent = false;
            continue;
        }
        long long pos = x0 + v * f;
        if (t == 1 || !aPrecedent) {
            std::cout << t << " " << pos << " -\n";
        } else {
            long long saut = pos - posPrec;
            std::cout << t << " " << pos << " " << saut << "\n";
            if (!auMoinsUnSaut) {
                sautMin = sautMax = saut;
                auMoinsUnSaut = true;
            } else {
                if (saut < sautMin) sautMin = saut;
                if (saut > sautMax) sautMax = saut;
            }
        }
        posPrec = pos;
        aPrecedent = true;
    }

    if (!auMoinsUnSaut) {
        std::cout << "SAUTS AUCUN\n";
    } else {
        std::cout << "SAUT MIN " << sautMin << "\n";
        std::cout << "SAUT MAX " << sautMax << "\n";
        std::cout << "TREMBLE " << (sautMin != sautMax ? "OUI" : "NON") << "\n";
    }
    return 0;
}