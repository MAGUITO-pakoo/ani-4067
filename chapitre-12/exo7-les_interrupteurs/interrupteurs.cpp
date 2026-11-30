#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Poste {
    std::string nom;
    long long cout_;
};

int main() {
    long long tout = 0;
    int N = 0;
    std::cin >> tout >> N;
    std::vector<Poste> postes;
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        Poste p;
        long long t;
        std::cin >> p.nom >> t;
        p.cout_ = tout - t;
        total += p.cout_;
        postes.push_back(p);
    }
    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste &a, const Poste &b) { return a.cout_ > b.cout_; });
    for (size_t i = 0; i < postes.size(); ++i) {
        std::cout << i + 1 << " " << postes[i].nom << " " << postes[i].cout_ << "\n";
    }
    std::cout << "TOTAL " << total << "\n";
    std::cout << "RESTE " << tout - total << "\n";
    return 0;
}
