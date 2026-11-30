#include <iostream>
#include <string>

int main() {
    std::string type;
    long long W = 0, H = 0;
    std::cin >> type >> W >> H;
    if (type == "SIM") W = W / 2;
    long long a, b, T;
    std::cin >> a >> b >> T;
    int N = 0;
    std::cin >> N;
    std::cout << "RECOMMANDE " << W << " " << H << "\n";

    long long meilleure = -1;
    for (int i = 0; i < N; ++i) {
        long long s;
        std::cin >> s;
        if (s < 20) s = 20;
        if (s > 200) s = 200;
        long long w = W * s / 100;
        long long h = H * s / 100;
        if (w < 64) w = 64;
        if (h < 64) h = 64;
        long long p = w * h;
        long long gpu = a + b * p / 1000000;
        bool ok = (gpu <= T);
        if (ok && s > meilleure) meilleure = s;
        std::cout << s << " " << w << " " << h << " " << p << " " << gpu << " " << (ok ? "OK" : "TROP") << "\n";
    }
    if (meilleure < 0) std::cout << "MEILLEURE AUCUNE\n";
    else std::cout << "MEILLEURE " << meilleure << "\n";
    return 0;
}
