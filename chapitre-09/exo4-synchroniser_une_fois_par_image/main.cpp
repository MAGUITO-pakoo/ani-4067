#include <iostream>

int main() {
    int T;
    std::cin >> T;
    int current = 0, changed = 0, active = 0;
    int prevP = 0;
    int appuisReels = 0, saisies = 0, refusees = 0;

    for (int t = 1; t <= T; ++t) {
        int p, s, f;
        std::cin >> p >> s >> f;
        for (int i = 0; i < s; ++i) {
            if (!f) {
                ++refusees;
            } else {
                changed = (p != current) ? 1 : 0;
                current = p;
                active = 1;
            }
        }
        bool saisit = (current == 1 && changed == 1);
        std::cout << t << " " << current << " " << changed << " " << active
                  << " " << (saisit ? "SAISIT" : "-") << "\n";
        if (saisit) ++saisies;
        if (p == 1 && prevP == 0) ++appuisReels;
        prevP = p;
    }
    std::cout << "APPUIS REELS " << appuisReels << "\n";
    std::cout << "SAISIES " << saisies << "\n";
    std::cout << "SYNC REFUSEES " << refusees << "\n";
    return 0;
}
