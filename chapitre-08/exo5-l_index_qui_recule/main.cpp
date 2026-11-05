#include <cstdint>
#include <iostream>

int main() {
    int N;
    std::cin >> N;
    int refusees = 0, fauxSigne = 0, fauxNonSigne = 0;

    for (int i = 0; i < N; ++i) {
        long long n, r;
        std::cin >> n >> r;
        if (n == 0 || n > 4) {
            std::cout << n << " " << r << " REFUSEE\n";
            ++refusees;
            continue;
        }
        long long prochaine = r % n;
        long long juste = (prochaine + n - 1) % n;
        int signe = (static_cast<int>(prochaine) - 1) % static_cast<int>(n);
        uint32_t nonsigne = (static_cast<uint32_t>(prochaine) - 1u) % static_cast<uint32_t>(n);
        if (signe != juste) ++fauxSigne;
        if (static_cast<long long>(nonsigne) != juste) ++fauxNonSigne;
        std::cout << n << " " << r << " " << prochaine << " " << juste << " "
                  << signe << " " << nonsigne << "\n";
    }
    std::cout << "REFUSEES " << refusees << "\n";
    std::cout << "FAUX SIGNE " << fauxSigne << "\n";
    std::cout << "FAUX NON SIGNE " << fauxNonSigne << "\n";
    return 0;
}