#include <cstdio>
#include <iostream>
#include <set>
#include <vector>

int main() {
    long long I, B;
    if (!(std::cin >> I >> B)) return 0;
    int N;
    if (!(std::cin >> N)) N = 0;
    std::set<long long> vus;
    for (int i = 0; i < N; ++i) {
        long long v;
        std::cin >> v;
        vus.insert(v);
    }
    long long r = static_cast<long long>(vus.size());
    long long d = N - r;
    long long a = 0, p = 0, taux = 0, m = 0;
    if (N > 0) {
        long long mini = *vus.begin(), maxi = *vus.rbegin();
        a = maxi - mini + 1;
        p = a - r;
        taux = (p * 20000 + a) / (2 * a);
        long long prec = mini;
        bool premier = true;
        for (long long v : vus) {
            if (!premier && v - prec - 1 > m) m = v - prec - 1;
            premier = false;
            prec = v;
        }
    }
    long long s = (m + 1) * I;
    if (N == 0) s = 0;
    std::printf("RECUS %lld\n", r);
    std::printf("DOUBLONS %lld\n", d);
    std::printf("ATTENDUS %lld\n", a);
    std::printf("PERDUS %lld\n", p);
    std::printf("TAUX %lld.%02lld\n", taux / 100, taux % 100);
    std::printf("RAFALE %lld\n", m);
    std::printf("SILENCE %lld\n", s);
    std::printf("VERDICT %s\n", s > B ? "FIGE" : "FLUIDE");
    return 0;
}
