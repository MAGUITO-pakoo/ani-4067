#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long B, L;
    int N = 0;
    std::cin >> B >> L >> N;
    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    std::vector<long long> t(N);
    long long somme = 0;
    for (int i = 0; i < N; ++i) {
        std::cin >> t[i];
        somme += t[i];
    }
    std::vector<long long> tri = t;
    std::sort(tri.begin(), tri.end());
    long long mini = tri[0], maxi = tri[N - 1];

    long long hors = 0;
    long long serieMax = 0, serieDebut = 0, serieCourante = 0;
    for (int i = 0; i < N; ++i) {
        if (t[i] > B) {
            ++hors;
            ++serieCourante;
            if (serieCourante > serieMax) {
                serieMax = serieCourante;
                serieDebut = i + 1 - serieCourante + 1;
            }
        } else {
            serieCourante = 0;
        }
    }

    std::cout << "MOYENNE " << somme / N << "\n";
    std::cout << "MEDIANE " << tri[(N - 1) / 2] << "\n";
    std::cout << "MAX " << maxi << "\n";
    std::cout << "HORS_BUDGET " << hors << "\n";
    std::cout << "POUR_MILLE " << hors * 1000 / N << "\n";
    for (long long a = (mini / L) * L; a <= maxi; a += L) {
        long long n = 0;
        for (long long x : t) {
            if (x >= a && x < a + L) ++n;
        }
        std::cout << "HISTO " << a << " " << n << "\n";
    }
    if (serieMax == 0) std::cout << "SERIE 0\n";
    else std::cout << "SERIE " << serieMax << " DEBUT " << serieDebut << "\n";
    return 0;
}
