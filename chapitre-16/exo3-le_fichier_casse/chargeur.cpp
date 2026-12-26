#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static std::vector<std::string> mots(const std::string& ligne) {
    std::istringstream in(ligne);
    std::vector<std::string> r;
    std::string m;
    while (in >> m) r.push_back(m);
    return r;
}

static bool entierPositif(const std::string& s, long long& v) {
    if (s.empty() || s.size() > 17) return false;
    for (char c : s)
        if (c < '0' || c > '9') return false;
    v = std::atoll(s.c_str());
    return v > 0;
}

static bool nombre(const std::string& s, double& v) {
    char* fin = nullptr;
    v = std::strtod(s.c_str(), &fin);
    if (fin == s.c_str() || *fin != '\0') return false;
    return std::isfinite(v);
}

int main() {
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        std::printf("REFUS ENTETE\nLIEU_PRECEDENT_GARDE\n");
        return 0;
    }
    if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
    std::vector<std::string> e = mots(ligne);
    long long prochain = 0;
    if (e.size() != 4 || e[0] != "lieu" || !entierPositif(e[3], prochain)) {
        std::printf("REFUS ENTETE\nLIEU_PRECEDENT_GARDE\n");
        return 0;
    }
    long long version = 0;
    if (!entierPositif(e[2], version) || version != 1) {
        std::printf("REFUS VERSION\nLIEU_PRECEDENT_GARDE\n");
        return 0;
    }
    std::set<long long> charges;
    long long plusGrand = 0;
    int nCharges = 0, nIgnores = 0, nCorriges = 0;
    int k = 1;
    while (std::getline(std::cin, ligne)) {
        ++k;
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        std::vector<std::string> w = mots(ligne);
        const char* raison = nullptr;
        long long id = 0;
        double nb[10];
        if (w.size() != 13 || w[0] != "element" || !entierPositif(w[1], id)) {
            raison = "TRONQUEE";
        } else {
            for (int i = 0; i < 10 && !raison; ++i)
                if (!nombre(w[3 + i], nb[i])) raison = "TRONQUEE";
        }
        if (!raison && w[2] != "cube" && w[2] != "plan" && w[2] != "sphere") raison = "FORME";
        if (!raison && charges.count(id)) raison = "DOUBLON";
        if (!raison && (nb[7] <= 0 || nb[8] <= 0 || nb[9] <= 0)) raison = "TAILLE";
        double n = 0;
        if (!raison) {
            n = std::sqrt(nb[3] * nb[3] + nb[4] * nb[4] + nb[5] * nb[5] + nb[6] * nb[6]);
            if (n < 0.000001) raison = "ORIENTATION";
        }
        if (raison) {
            ++nIgnores;
            std::printf("%d IGNOREE %s\n", k, raison);
            continue;
        }
        charges.insert(id);
        ++nCharges;
        if (id > plusGrand) plusGrand = id;
        if (std::fabs(n - 1.0) > 0.001) {
            ++nCorriges;
            double q[4];
            for (int i = 0; i < 4; ++i) {
                q[i] = nb[3 + i] / n;
                if (std::fabs(q[i]) < 0.00005) q[i] = 0.0;
            }
            std::printf("%d CORRIGEE %.4f %.4f %.4f %.4f\n", k, q[0], q[1], q[2], q[3]);
        } else {
            std::printf("%d OK\n", k);
        }
    }
    long long p = prochain > plusGrand + 1 ? prochain : plusGrand + 1;
    if (nCharges == 0) p = prochain;
    std::printf("CHARGES %d IGNORES %d CORRIGES %d\n", nCharges, nIgnores, nCorriges);
    std::printf("PROCHAIN %lld\n", p);
    return 0;
}
