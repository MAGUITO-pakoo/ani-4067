#include <algorithm>
#include <cstdio>
#include <iostream>

struct Recepteur {
    bool aApplique = false;
    long long dernierNumero = 0, dernierePosition = 0;
    int bonds = 0;
    long long reculMax = 0;
    void applique(long long n, long long x) {
        if (aApplique) {
            if (n < dernierNumero) ++bonds;
            if (dernierePosition - x > reculMax) reculMax = dernierePosition - x;
        }
        aApplique = true;
        dernierNumero = n;
        dernierePosition = x;
    }
};

int main() {
    int N;
    if (!(std::cin >> N)) N = 0;
    Recepteur sans, avec;
    int desordre = 0, jetes = 0;
    bool aVu = false;
    long long plusGrand = 0;
    for (int i = 1; i <= N; ++i) {
        long long n, x;
        std::cin >> n >> x;
        if (aVu && n < plusGrand) ++desordre;
        if (!aVu || n > plusGrand) plusGrand = n;
        aVu = true;
        sans.applique(n, x);
        if (!avec.aApplique || n >= avec.dernierNumero) {
            avec.applique(n, x);
            std::printf("%d %lld SANS %lld AVEC %lld\n", i, n, x, x);
        } else {
            ++jetes;
            std::printf("%d %lld SANS %lld AVEC JETE\n", i, n, x);
        }
    }
    std::printf("BONDS SANS %d AVEC %d\n", sans.bonds, avec.bonds);
    std::printf("RECUL_MAX SANS %lld AVEC %lld\n", sans.reculMax, avec.reculMax);
    std::printf("DESORDRE %d SUR %d\n", desordre, N);
    std::printf("JETES %d\n", jetes);
    return 0;
}
