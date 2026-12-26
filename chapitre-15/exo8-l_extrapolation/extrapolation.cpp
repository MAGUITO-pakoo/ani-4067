#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>

int main() {
    double B, D, W;
    if (!(std::cin >> B >> D >> W)) return 0;
    double t1, x1, t2, x2;
    std::cin >> t1 >> x1 >> t2 >> x2;
    int M;
    if (!(std::cin >> M)) M = 0;
    double v = (x2 - x1) / (t2 - t1);
    int dehorsSans = 0, dehorsAvec = 0;
    for (int i = 0; i < M; ++i) {
        double u;
        std::cin >> u;
        double e = u - t2;
        long long xs = std::llround(x2 + v * e);
        bool horsS = std::llabs(xs) > static_cast<long long>(W);
        if (horsS) ++dehorsSans;
        if (e > D) {
            std::printf("%.0f SANS %lld %s AVEC ABSENT\n", u, xs, horsS ? "DEHORS" : "DEDANS");
        } else {
            long long xa = std::llround(x2 + v * std::min(e, B));
            bool horsA = std::llabs(xa) > static_cast<long long>(W);
            if (horsA) ++dehorsAvec;
            std::printf("%.0f SANS %lld %s AVEC %lld %s\n", u, xs, horsS ? "DEHORS" : "DEDANS", xa,
                        horsA ? "DEHORS" : "DEDANS");
        }
    }
    std::printf("DEHORS SANS %d AVEC %d\n", dehorsSans, dehorsAvec);
    return 0;
}
