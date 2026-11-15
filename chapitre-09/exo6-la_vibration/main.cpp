#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    int bonnes = 0, longues = 0, muettes = 0;
    long long temps = 0;

    for (int i = 1; i <= N; ++i) {
        long long a, d, f;
        std::cin >> a >> d >> f;
        long long A = a;
        if (A < 0) A = 0;
        if (A > 100) A = 100;

        std::string D = (d > 0) ? std::to_string(d) : "MIN";
        std::string F = (f > 0) ? std::to_string(f) : "DEFAUT";
        if (d > 0) temps += d;

        std::string verdict;
        if (A == 0) {
            verdict = "MUETTE";
            ++muettes;
        } else if (d < 50) {
            verdict = "BREVE";
        } else if (d <= 200) {
            verdict = "BONNE";
            ++bonnes;
        } else {
            verdict = "LONGUE";
            ++longues;
        }
        std::cout << i << " " << A << " " << D << " " << F << " " << verdict << "\n";
    }
    std::cout << "BONNES " << bonnes << "\n";
    std::cout << "LONGUES " << longues << "\n";
    std::cout << "MUETTES " << muettes << "\n";
    std::cout << "TEMPS " << temps << "\n";
    return 0;
}
