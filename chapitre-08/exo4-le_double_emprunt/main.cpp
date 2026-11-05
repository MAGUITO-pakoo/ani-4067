#include <cstdint>
#include <iostream>
#include <string>

int main() {
    int n, N;
    unsigned long long v;
    std::cin >> n >> v >> N;
    uint32_t vars[26];
    for (int i = 0; i < 26; ++i) vars[i] = static_cast<uint32_t>(v);
    int prochaine = 0;
    bool emprunte = false;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;
        if (ordre == "acquire") {
            char x;
            std::cin >> x;
            int idx = x - 'a';
            bool ok = !emprunte;
            if (ok) {
                vars[idx] = static_cast<uint32_t>(prochaine);
                emprunte = true;
            }
            std::cout << "ACQUIRE " << (ok ? "VRAI " : "FAUX ") << x << " " << vars[idx] << "\n";
        } else if (ordre == "release") {
            if (!emprunte) {
                std::cout << "RELEASE FAUX\n";
            } else {
                prochaine = (prochaine + 1) % n;
                emprunte = false;
                std::cout << "RELEASE VRAI\n";
            }
        } else if (ordre == "last") {
            std::cout << "LAST " << (prochaine + n - 1) % n << "\n";
        }
    }
    std::cout << "EMPRUNTEE " << (emprunte ? "OUI" : "NON") << "\n";
    std::cout << "PROCHAINE " << prochaine << "\n";
    return 0;
}