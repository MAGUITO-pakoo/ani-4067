#include <iostream>
#include <string>

int main() {
    int T;
    std::cin >> T;
    std::string mot;
    if (T > 0) std::cin >> mot;

    int prev = 0;
    bool tenuAvec = false, tenuSans = false, tombe = false;
    int prisesAvec = 0, prisesSans = 0, chutes = 0, coinces = 0, differences = 0;

    for (int t = 1; t <= T; ++t) {
        char s = mot[t - 1];
        bool active = (s != 'x');
        int current = (s == '1') ? 1 : 0;
        int changed = (current != prev) ? 1 : 0;

        // Version AVEC : on ignore l'action inactive.
        if (active) {
            if (current && changed) {
                tenuAvec = true;
                ++prisesAvec;
            } else if (!current && changed) {
                tenuAvec = false;
            }
        }

        // Version SANS : on ne teste pas active.
        if (current && changed) {
            if (!tombe) {
                tenuSans = true;
                ++prisesSans;
            }
        } else if (!current && changed) {
            if (tenuSans) {
                tenuSans = false;
                if (!active) {
                    tombe = true;
                    ++chutes;
                }
            }
        }

        if (s == '0' && tenuAvec) ++coinces;
        if (tenuAvec != tenuSans) ++differences;
        std::cout << t << " " << (tenuAvec ? "TENU" : "LIBRE") << " "
                  << (tenuSans ? "TENU" : "LIBRE") << "\n";
        prev = current;
    }
    std::cout << "PRISES AVEC " << prisesAvec << "\n";
    std::cout << "PRISES SANS " << prisesSans << "\n";
    std::cout << "CHUTES SANS " << chutes << "\n";
    std::cout << "COINCES AVEC " << coinces << "\n";
    std::cout << "DIFFERENCES " << differences << "\n";
    return 0;
}
