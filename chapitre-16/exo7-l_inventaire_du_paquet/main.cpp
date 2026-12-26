#include <cstdio>
#include <iostream>
#include <string>

int main() {
    int N;
    if (!(std::cin >> N)) N = 0;
    long long total = 0, gain = 0;
    int listes = 0;
    for (int i = 0; i < N; ++i) {
        std::string chemin, type;
        long long octets;
        std::cin >> chemin >> octets >> type;
        long long livree = 0, employee = 0;
        std::string config;
        if (type == "TEXTURE") std::cin >> livree >> employee;
        else if (type == "EXECUTABLE") std::cin >> config;
        total += octets;
        if (octets <= 102400) continue;
        ++listes;
        if (type == "TEXTURE") {
            if (livree > employee) {
                long long q = livree / employee;
                long long r = q * q;
                gain += octets - octets / r;
                std::printf("%s %lld REDUIRE %lld\n", chemin.c_str(), octets, r);
            } else {
                std::printf("%s %lld NECESSAIRE\n", chemin.c_str(), octets);
            }
        } else if (type == "EXECUTABLE") {
            std::printf("%s %lld %s\n", chemin.c_str(), octets,
                        config == "Release" ? "NECESSAIRE" : "REFAIRE_EN_RELEASE");
        } else {
            std::printf("%s %lld A_JUSTIFIER\n", chemin.c_str(), octets);
        }
    }
    if (listes == 0) std::printf("AUCUN\n");
    std::printf("TOTAL %lld\n", total);
    std::printf("GAIN %lld\n", gain);
    std::printf("APRES %lld\n", total - gain);
    return 0;
}
