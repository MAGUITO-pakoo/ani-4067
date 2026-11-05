#include <iostream>

int main() {
    int K;
    std::cin >> K;
    for (int s = 0; s < K; ++s) {
        int n, L, T;
        std::cin >> n >> L >> T;
        std::cout << "CIBLES " << n << " " << L;
        for (int u = 1; u <= T; ++u) {
            std::cout << " " << (u - 1) % n;
        }
        std::cout << "\n";
        int conflits = 0;
        for (int u = 1; u <= T; ++u) {
            bool conflit = false;
            for (int v = u - L; v <= u - 1; ++v) {
                if (v >= 1 && (v - 1) % n == (u - 1) % n) {
                    conflit = true;
                }
            }
            if (conflit) ++conflits;
        }
        std::cout << "CONFLITS " << n << " " << L << " " << conflits << "\n";
    }
    return 0;
}