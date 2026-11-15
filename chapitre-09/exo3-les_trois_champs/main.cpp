#include <iostream>
#include <string>

int main() {
    int T;
    std::cin >> T;
    std::string mot;
    if (T > 0) std::cin >> mot;

    int prev = 0;
    int appuis = 0, relaches = 0, faux = 0, tenues = 0;
    for (int t = 1; t <= T; ++t) {
        char s = mot[t - 1];
        int active = (s == 'x') ? 0 : 1;
        int current = (s == '1') ? 1 : 0;
        int changed = (current != prev) ? 1 : 0;
        std::cout << t << " " << current << " " << changed << " " << active << "\n";
        if (current && changed) ++appuis;
        if (!current && changed) {
            ++relaches;
            if (!active) ++faux;
        }
        if (current) ++tenues;
        prev = current;
    }
    std::cout << "APPUIS " << appuis << "\n";
    std::cout << "RELACHES " << relaches << "\n";
    std::cout << "FAUX RELACHES " << faux << "\n";
    std::cout << "TENUES " << tenues << "\n";
    return 0;
}
