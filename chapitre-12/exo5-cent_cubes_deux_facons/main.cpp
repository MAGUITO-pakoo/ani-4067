#include <iostream>
#include <string>
#include <vector>

struct Groupe {
    std::string maillage, materiau;
    long long n = 0;
};

int main() {
    long long E, M, c;
    int N = 0;
    std::cin >> E >> M >> c;
    std::cin >> N;
    std::vector<Groupe> groupes;
    for (int i = 0; i < N; ++i) {
        std::string maillage, materiau;
        std::cin >> maillage >> materiau;
        bool trouve = false;
        for (Groupe &g : groupes) {
            if (g.maillage == maillage && g.materiau == materiau) {
                ++g.n;
                trouve = true;
                break;
            }
        }
        if (!trouve) {
            Groupe g;
            g.maillage = maillage;
            g.materiau = materiau;
            g.n = 1;
            groupes.push_back(g);
        }
    }

    long long sommeK = 0;
    if (groupes.empty()) std::cout << "AUCUN GROUPE\n";
    for (const Groupe &g : groupes) {
        long long k = (g.n + M - 1) / M;
        sommeK += k;
        std::cout << "GROUPE " << g.maillage << " " << g.materiau << " " << g.n << " ORDRES " << k << "\n";
    }
    long long o1 = E * N;
    long long o2 = E * sommeK;
    long long x1 = o1 * c;
    long long x2 = o2 * c;
    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << "\n";
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << "\n";
    std::cout << "GAIN " << x1 - x2 << "\n";
    return 0;
}
