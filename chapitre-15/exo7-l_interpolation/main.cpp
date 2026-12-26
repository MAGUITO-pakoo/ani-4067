#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

int main() {
    int N;
    if (!(std::cin >> N)) return 0;
    std::vector<double> t(N), x(N), l(N);
    for (int i = 0; i < N; ++i) std::cin >> t[i] >> x[i] >> l[i];
    int M;
    if (!(std::cin >> M)) M = 0;
    double sautBrut = 0.0, sautLisse = 0.0;
    double precBrut = 0.0, precLisse = 0.0;
    for (int k = 0; k < M; ++k) {
        double u;
        std::cin >> u;
        int ib = 0;
        for (int i = 0; i < N; ++i)
            if (t[i] <= u) ib = i;
        double xb = x[ib], lb = l[ib];
        double xl, ll;
        if (u <= t[0]) {
            xl = x[0];
            ll = l[0];
        } else if (u >= t[N - 1]) {
            xl = x[N - 1];
            ll = l[N - 1];
        } else {
            int a = 0;
            for (int i = 0; i + 1 < N; ++i)
                if (t[i] <= u && u < t[i + 1]) a = i;
            int b = a + 1;
            double f = (u - t[a]) / (t[b] - t[a]);
            xl = x[a] + f * (x[b] - x[a]);
            long long dif = static_cast<long long>(l[b]) - static_cast<long long>(l[a]) + 540;
            double e = static_cast<double>(((dif % 360) + 360) % 360) - 180.0;
            ll = std::fmod(l[a] + f * e, 360.0);
            if (ll < 0) ll += 360.0;
        }
        if (k > 0) {
            double sb = std::fabs(xb - precBrut), sl = std::fabs(xl - precLisse);
            if (sb > sautBrut) sautBrut = sb;
            if (sl > sautLisse) sautLisse = sl;
        }
        precBrut = xb;
        precLisse = xl;
        std::printf("%.0f BRUT %.0f %.0f LISSE %.1f %.1f\n", u, xb, lb, xl, ll);
    }
    std::printf("SAUT_MAX BRUT %.1f LISSE %.1f\n", sautBrut, sautLisse);
    return 0;
}
