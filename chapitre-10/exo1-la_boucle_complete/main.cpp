#include <iostream>
#include <string>
#include <vector>

int main() {
    int T;
    std::cin >> T;
    int justes = 0, fautives = 0;

    for (int t = 1; t <= T; ++t) {
        int n;
        std::cin >> n;
        std::vector<std::string> appels(n);
        for (int i = 0; i < n; ++i) std::cin >> appels[i];

        bool waited = false, begun = false, ended = false, views = false;
        bool held[2] = {false, false};
        int place = 0;
        std::string code;

        for (int i = 0; i < n && place == 0; ++i) {
            const std::string &a = appels[i];
            std::string faute;
            if (ended) {
                faute = "APRES_END";
            } else if (a == "WAIT") {
                if (begun) faute = "WAIT_APRES_BEGIN";
                else waited = true;
            } else if (a == "BEGIN") {
                if (begun) faute = "DOUBLE_BEGIN";
                else if (!waited) faute = "BEGIN_SANS_WAIT";
                else begun = true;
            } else if (a == "VUES") {
                if (!waited) faute = "VUES_SANS_WAIT";
                else views = true;
            } else if (a == "PREND_G" || a == "PREND_D") {
                int x = (a == "PREND_G") ? 0 : 1;
                if (!begun) faute = "PREND_SANS_BEGIN";
                else if (!views) faute = "PREND_SANS_VUES";
                else if (held[x]) faute = "DOUBLE_PREND";
                else held[x] = true;
            } else if (a == "LACHE_G" || a == "LACHE_D") {
                int x = (a == "LACHE_G") ? 0 : 1;
                if (!held[x]) faute = "LACHE_SANS_PREND";
                else held[x] = false;
            } else if (a == "END") {
                if (!begun) faute = "END_SANS_BEGIN";
                else if (held[0] || held[1]) faute = "END_IMAGE_PRISE";
                else ended = true;
            }
            if (!faute.empty()) {
                place = i + 1;
                code = faute;
            }
        }
        if (place == 0 && !ended) {
            place = n + 1;
            code = "SANS_END";
        }

        if (place == 0) {
            std::cout << t << " OK\n";
            ++justes;
        } else {
            std::cout << t << " FAUTE " << place << " " << code << "\n";
            ++fautives;
        }
    }
    std::cout << "JUSTES " << justes << "\n";
    std::cout << "FAUTIVES " << fautives << "\n";
    return 0;
}
