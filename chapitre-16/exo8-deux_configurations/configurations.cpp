#include <cstdio>
#include <iostream>

static void afficheRapport(const char* nom, long long a, long long b) {
    long long c = (200 * a + b) / (2 * b);
    std::printf("%s %lld.%02lld\n", nom, c / 100, c % 100);
}

int main() {
    long long F, sd, sr, td, tr;
    int N;
    if (!(std::cin >> F >> sd >> sr >> td >> tr >> N)) return 0;
    long long sommeD = 0, sommeR = 0;
    int fausses = 0, vrais = 0;
    for (int i = 1; i <= N; ++i) {
        long long d, r;
        std::cin >> d >> r;
        sommeD += d;
        sommeR += r;
        bool okD = d * F <= 10000;
        bool okR = r * F <= 10000;
        const char* verdict;
        if (okD && okR) verdict = "RIEN";
        else if (!okD && okR) { verdict = "FAUSSE_ALERTE"; ++fausses; }
        else if (!okD && !okR) verdict = "VRAI_PROBLEME";
        else verdict = "A_VERIFIER";
        if (!okR) ++vrais;
        std::printf("%d %s %s %s\n", i, okD ? "OK" : "TROP", okR ? "OK" : "TROP", verdict);
    }
    afficheRapport("TAILLE", sd, sr);
    afficheRapport("DEMARRAGE", td, tr);
    if (N > 0) afficheRapport("IMAGE", sommeD, sommeR);
    std::printf("FAUSSES_ALERTES %d VRAIS_PROBLEMES %d\n", fausses, vrais);
    return 0;
}
