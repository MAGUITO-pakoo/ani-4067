#include <iostream>
#include <string>

int main() {
    int N, T;
    std::cin >> N >> T;
    std::string mot;
    if (T > 0) std::cin >> mot;

    if (N == 0 || N > 4) {
        std::cout << "CHAINE REFUSEE\n";
        return 0;
    }

    int prochaine = 0;
    int fins = 0, rendues = 0, sautees = 0;
    for (int t = 1; t <= T; ++t) {
        if (mot[t - 1] == '1') {
            int i = prochaine;
            std::cout << t << " OUI 1 " << (t - 1) << " " << i << "\n";
            prochaine = (i + 1) % N;
            ++rendues;
        } else {
            std::cout << t << " NON 0\n";
            ++sautees;
        }
        ++fins;
    }
    std::cout << "FINS " << fins << "\n";
    std::cout << "RENDUES " << rendues << "\n";
    std::cout << "SAUTEES " << sautees << "\n";
    std::cout << "PROCHAINE " << prochaine << "\n";
    return 0;
}
