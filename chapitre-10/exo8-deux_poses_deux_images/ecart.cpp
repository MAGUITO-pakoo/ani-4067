#include <cmath>
#include <iostream>

static long long absolu(long long v) { return v < 0 ? -v : v; }

int main() {
    long long N, d;
    std::cin >> N >> d;
    long long sommePosition = 0, sommeAngle = 0;

    for (long long t = 1; t <= N; ++t) {
        long long x1, z1, a1, x2, z2, a2;
        std::cin >> x1 >> z1 >> a1 >> x2 >> z2 >> a2;
        long long dx = x2 - x1, dz = z2 - z1;
        long long p = llroundl(sqrtl(static_cast<long double>(dx) * dx +
                                     static_cast<long double>(dz) * dz));
        long long a = absolu(a2 - a1);
        std::cout << t << " POSITION " << p << " ANGLE " << a << "\n";
        sommePosition += p;
        sommeAngle += a;
    }
    if (N == 0 || d == 0) {
        std::cout << "AUCUNE\n";
        return 0;
    }
    std::cout << "MOYENNE POSITION " << sommePosition / N << "\n";
    std::cout << "MOYENNE ANGLE " << sommeAngle / N << "\n";
    std::cout << "VITESSE " << sommeAngle / (N * d) << "\n";
    return 0;
}
