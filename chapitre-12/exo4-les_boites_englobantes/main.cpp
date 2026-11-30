#include <iostream>
#include <vector>

struct Vue {
    long long cx, cz;
    int k;
};

struct Objet {
    long long x, z, hx, hz;
};

static void tourner(long long x, long long z, int k, long long &rx, long long &rz) {
    switch (k) {
        case 0: rx = x;  rz = z;  break;
        case 1: rx = z;  rz = -x; break;
        case 2: rx = -x; rz = -z; break;
        default: rx = -z; rz = x; break;
    }
}

// Vrai si les quatre coins de la boite (centre bx, bz) sont dehors d'un meme bord.
static bool elimine(long long bx, long long bz, long long hx, long long hz, const Vue &v, long long F) {
    bool droit = true, gauche = true, fond = true;
    const long long dx[4] = {-hx, hx, hx, -hx};
    const long long dz[4] = {-hz, -hz, hz, hz};
    for (int c = 0; c < 4; ++c) {
        long long rx, rz;
        tourner(bx + dx[c] - v.cx, bz + dz[c] - v.cz, v.k, rx, rz);
        if (!(rx + rz > 0)) droit = false;
        if (!(rz - rx > 0)) gauche = false;
        if (!(rz < -F)) fond = false;
    }
    return droit || gauche || fond;
}

int main() {
    long long F;
    int V = 0;
    std::cin >> F >> V;
    std::vector<Vue> vues(V);
    for (int j = 0; j < V; ++j) std::cin >> vues[j].cx >> vues[j].cz >> vues[j].k;
    int N = 0;
    std::cin >> N;
    std::vector<Objet> objets(N);
    for (int i = 0; i < N; ++i) std::cin >> objets[i].x >> objets[i].z >> objets[i].hx >> objets[i].hz;

    if (V == 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }
    for (int j = 0; j < V; ++j) {
        int elimJuste = 0, elimOubli = 0;
        for (const Objet &o : objets) {
            if (elimine(o.x, o.z, o.hx, o.hz, vues[j], F)) ++elimJuste;
            if (elimine(0, 0, o.hx, o.hz, vues[j], F)) ++elimOubli;
        }
        std::cout << "VUE " << j + 1 << " JUSTE ELIMINES " << elimJuste << " DESSINES " << N - elimJuste << "\n";
        std::cout << "VUE " << j + 1 << " OUBLI ELIMINES " << elimOubli << " DESSINES " << N - elimOubli << "\n";
    }
    return 0;
}
