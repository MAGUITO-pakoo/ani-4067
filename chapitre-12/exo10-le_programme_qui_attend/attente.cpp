#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

static long long mediane(std::vector<long long> v) {
    std::sort(v.begin(), v.end());
    return v[(v.size() - 1) / 2];
}

int main() {
    long long B;
    int R = 0;
    std::cin >> B >> R;
    if (R == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }
    for (int s = 0; s < R; ++s) {
        std::string nom;
        int n = 0;
        std::cin >> nom >> n;
        std::vector<long long> g(n), c(n), iv(n);
        for (int i = 0; i < n; ++i) std::cin >> g[i] >> c[i] >> iv[i];
        long long mg = mediane(g), mc = mediane(c), mi = mediane(iv);
        long long cadence = 1000000 / mi;
        bool grandG = 2 * mg > B;
        bool grandC = 2 * mc > B;
        std::string verdict;
        if (grandG && grandC) verdict = "LES_DEUX";
        else if (grandG) verdict = "CARTE";
        else if (grandC) verdict = "PROCESSEUR";
        else if (mi > B) verdict = "ATTENTE";
        else verdict = "DANS_LE_BUDGET";
        std::cout << nom << " GPU " << mg << " CPU " << mc << " INTERVALLE " << mi << " CADENCE " << cadence
                  << " " << verdict << "\n";
    }
    return 0;
}
