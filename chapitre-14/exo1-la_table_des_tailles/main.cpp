#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = std::acos(-1.0);
    long long L, C;
    int N;
    if (!(std::cin >> L >> C)) return 0;
    std::cin >> N;
    double D = static_cast<double>(L) / static_cast<double>(C);
    double A = 20.0 / D;
    int lisibles = 0;
    for (int i = 0; i < N; ++i) {
        long long h, d;
        std::cin >> h >> d;
        double a = 2.0 * std::atan(static_cast<double>(h) / (2.0 * static_cast<double>(d))) * 180.0 / PI;
        double p = a * D;
        const char* verdict = "LISIBLE";
        if (p < 12.0) verdict = "ILLISIBLE";
        else if (p < 20.0) verdict = "PENIBLE";
        else ++lisibles;
        double m = std::ceil(2.0 * static_cast<double>(d) * std::tan(A * PI / 360.0));
        std::printf("%lld %lld %.1f %s %lld\n", h, d, p, verdict, static_cast<long long>(m));
    }
    std::printf("LISIBLES %d SUR %d\n", lisibles, N);
    return 0;
}
