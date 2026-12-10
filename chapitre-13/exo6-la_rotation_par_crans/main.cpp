#include <iostream>

static long long absolu(long long v) { return v < 0 ? -v : v; }

int main() {
    long long S, C;
    int N = 0;
    std::cin >> S >> C >> N;
    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    bool arme = false;
    long long cumul = 0;
    int crans = 0, sansArmement = 0;
    for (int i = 1; i <= N; ++i) {
        long long a;
        std::cin >> a;
        long long pivot = 0;
        if (absolu(a) > S) ++sansArmement;
        if (!arme && absolu(a) > S) {
            pivot = (a > 0) ? C : -C;
            arme = true;
        } else if (arme && 2 * absolu(a) < S) {
            arme = false;
        }
        if (pivot != 0) ++crans;
        cumul += pivot;
        long long lacet = ((cumul % 360) + 360) % 360;
        std::cout << i << " " << pivot << " " << lacet << "\n";
    }
    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << "\n";
    return 0;
}
