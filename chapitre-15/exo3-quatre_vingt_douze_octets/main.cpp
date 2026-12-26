#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static void caracteristiques(const std::string& nom, long long& taille, long long& align) {
    taille = 1;
    align = 1;
    if (nom == "U8" || nom == "BOOL") { taille = 1; align = 1; }
    else if (nom == "U16") { taille = 2; align = 2; }
    else if (nom == "U32" || nom == "F32") { taille = 4; align = 4; }
    else if (nom == "F64") { taille = 8; align = 8; }
    else if (nom == "VEC3") { taille = 12; align = 4; }
    else if (nom == "QUAT") { taille = 16; align = 4; }
    else if (nom == "POSE") { taille = 28; align = 4; }
}

int main() {
    int K;
    if (!(std::cin >> K)) K = 0;
    long long fin = 0, brut = 0, maxAlign = 1;
    for (int i = 1; i <= K; ++i) {
        std::string nom;
        std::cin >> nom;
        long long t, a;
        caracteristiques(nom, t, a);
        long long debut = ((fin + a - 1) / a) * a;
        std::printf("%d %s %lld\n", i, nom.c_str(), debut);
        fin = debut + t;
        brut += t;
        if (a > maxAlign) maxAlign = a;
    }
    long long s = (K == 0) ? 0 : ((fin + maxAlign - 1) / maxAlign) * maxAlign;
    std::printf("BRUT %lld\n", brut);
    std::printf("STRUCTURE %lld\n", s);
    std::printf("DATAGRAMME %lld\n", s + 28);
    int L;
    if (!(std::cin >> L)) return 0;
    for (int i = 0; i < L; ++i) {
        long long P, H;
        std::cin >> P >> H;
        long long o = s * P * H;
        long long dixiemes = (o * 10 + 512) / 1024;
        std::printf("%lld %lld %lld %lld.%lld\n", P, H, o, dixiemes / 10, dixiemes % 10);
    }
    return 0;
}
