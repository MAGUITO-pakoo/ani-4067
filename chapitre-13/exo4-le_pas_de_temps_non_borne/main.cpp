#include <iostream>

static long long absolu(long long v) { return v < 0 ? -v : v; }

int main() {
    long long v, B, D;
    std::cin >> v >> B >> D;
    long long t0;
    int N = 0;
    std::cin >> t0 >> N;
    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    long long precedent = t0;
    long long distSans = 0, distAvec = 0;
    long long sautSans = 0, sautAvec = 0;
    int imageSans = 0, imageAvec = 0;
    int remplaces = 0;
    for (int i = 1; i <= N; ++i) {
        long long t, p;
        std::cin >> t >> p;
        long long pas = t - precedent;
        precedent = t;
        long long depSans = v * pas * p;
        long long pasBorne = pas;
        if (pas < 0 || pas > B) {
            pasBorne = D;
            ++remplaces;
        }
        long long depAvec = v * pasBorne * p;
        distSans += depSans;
        distAvec += depAvec;
        if (absolu(depSans) > sautSans) {
            sautSans = absolu(depSans);
            imageSans = i;
        }
        if (absolu(depAvec) > sautAvec) {
            sautAvec = absolu(depAvec);
            imageAvec = i;
        }
    }
    std::cout << "SANS_BORNE DISTANCE " << distSans << " SAUT " << sautSans << " IMAGE ";
    if (sautSans == 0) std::cout << "AUCUNE"; else std::cout << imageSans;
    std::cout << "\n";
    std::cout << "AVEC_BORNE DISTANCE " << distAvec << " SAUT " << sautAvec << " IMAGE ";
    if (sautAvec == 0) std::cout << "AUCUNE"; else std::cout << imageAvec;
    std::cout << "\n";
    std::cout << "REMPLACES " << remplaces << "\n";
    return 0;
}
