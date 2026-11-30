#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    std::cin >> N;
    if (N == 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }
    std::vector<std::string> noms(N);
    std::vector<long long> debits(N);
    for (int i = 0; i < N; ++i) {
        long long w, h, y, f;
        std::cin >> noms[i] >> w >> h >> y >> f;
        debits[i] = w * h * y * f;
    }
    int plus = 0;
    for (int i = 0; i < N; ++i) {
        std::cout << noms[i] << " DEBIT " << debits[i] << "\n";
        if (debits[i] > debits[plus]) plus = i;
    }
    for (int i = 0; i < N; ++i) {
        std::cout << "RAPPORT " << noms[i] << " " << debits[i] * 100 / debits[0] << "\n";
    }
    std::cout << "PLUS_GOURMAND " << noms[plus] << "\n";
    return 0;
}
