#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int N;
    if (!(std::cin >> N)) N = 0;
    int perdus[2] = {0, 0};
    int differents[2] = {0, 0};
    const int chiffres[2] = {6, 9};
    for (int i = 1; i <= N; ++i) {
        std::string s;
        std::cin >> s;
        float v = std::strtof(s.c_str(), nullptr);
        std::string t1s[2];
        const char* verdictV[2];
        const char* verdictF[2];
        for (int j = 0; j < 2; ++j) {
            char t1[64], t2[64];
            std::snprintf(t1, sizeof t1, "%.*g", chiffres[j], v);
            float r = std::strtof(t1, nullptr);
            std::snprintf(t2, sizeof t2, "%.*g", chiffres[j], r);
            bool garde = (r == v);
            bool meme = (std::string(t1) == std::string(t2));
            if (!garde) ++perdus[j];
            if (!meme) ++differents[j];
            t1s[j] = t1;
            verdictV[j] = garde ? "GARDE" : "PERDU";
            verdictF[j] = meme ? "MEME" : "DIFFERENT";
        }
        std::printf("%d %s %s %s %s %s %s\n", i, t1s[0].c_str(), verdictV[0], verdictF[0],
                    t1s[1].c_str(), verdictV[1], verdictF[1]);
    }
    std::printf("SIX PERDUS %d DIFFERENTS %d\n", perdus[0], differents[0]);
    std::printf("NEUF PERDUS %d DIFFERENTS %d\n", perdus[1], differents[1]);
    return 0;
}
