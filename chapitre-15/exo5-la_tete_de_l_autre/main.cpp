#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

struct V3 {
    double x, y, z;
};

static V3 croise(V3 p, V3 q) {
    V3 r = {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
    return r;
}

static V3 tourne(const double q[4], V3 v) {
    V3 u = {q[0], q[1], q[2]};
    double w = q[3];
    V3 c1 = croise(u, v);
    V3 c2 = croise(u, c1);
    V3 r = {v.x + 2 * w * c1.x + 2 * c2.x, v.y + 2 * w * c1.y + 2 * c2.y, v.z + 2 * w * c1.z + 2 * c2.z};
    return r;
}

static long long milli(double v) {
    return std::llround(v * 1000.0);
}

int main() {
    const double PI = std::acos(-1.0);
    std::string mode;
    int N;
    if (!(std::cin >> mode)) return 0;
    if (!(std::cin >> N)) N = 0;
    int erreurs = 0;
    for (int i = 1; i <= N; ++i) {
        double a, b;
        std::cin >> a >> b;
        double ha = a * PI / 360.0, hb = b * PI / 360.0;
        double q[4] = {std::cos(ha) * std::sin(hb), std::sin(ha) * std::cos(hb),
                       -std::sin(ha) * std::sin(hb), std::cos(ha) * std::cos(hb)};
        double r[4];
        if (mode == "XYZW") {
            for (int k = 0; k < 4; ++k) r[k] = q[k];
        } else {
            r[3] = q[0];
            r[0] = q[1];
            r[1] = q[2];
            r[2] = q[3];
        }
        V3 avant = {0, 0, -1}, haut = {0, 1, 0};
        V3 a1 = tourne(q, avant), h1 = tourne(q, haut);
        V3 a2 = tourne(r, avant), h2 = tourne(r, haut);
        long long e[6] = {milli(a1.x), milli(a1.y), milli(a1.z), milli(h1.x), milli(h1.y), milli(h1.z)};
        long long f[6] = {milli(a2.x), milli(a2.y), milli(a2.z), milli(h2.x), milli(h2.y), milli(h2.z)};
        bool avantEgal = e[0] == f[0] && e[1] == f[1] && e[2] == f[2];
        bool hautEgal = e[3] == f[3] && e[4] == f[4] && e[5] == f[5];
        const char* verdict = "JUSTE";
        if (!avantEgal) verdict = "FAUX";
        else if (!hautEgal) verdict = "RENVERSE";
        if (!(avantEgal && hautEgal)) ++erreurs;
        std::printf("%d ENVOYE %lld %lld %lld %lld %lld %lld\n", i, e[0], e[1], e[2], e[3], e[4], e[5]);
        std::printf("%d RECU %lld %lld %lld %lld %lld %lld %s\n", i, f[0], f[1], f[2], f[3], f[4], f[5], verdict);
    }
    std::printf("ERREURS %d SUR %d\n", erreurs, N);
    return 0;
}
