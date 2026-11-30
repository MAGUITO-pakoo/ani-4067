#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    std::cin >> N;
    if (N == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }
    std::vector<std::vector<long long>> col(5, std::vector<long long>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < 5; ++j) std::cin >> col[j][i];
    }
    const char *noms[5] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    long long medGpu = 0, medCpu = 0;
    for (int j = 0; j < 5; ++j) {
        std::sort(col[j].begin(), col[j].end());
        long long mediane = col[j][(N - 1) / 2];
        long long maximum = col[j][N - 1];
        if (j == 0) medGpu = mediane;
        if (j == 1) medCpu = mediane;
        std::cout << noms[j] << " MEDIANE " << mediane << " MAX " << maximum << "\n";
    }
    if (medGpu > medCpu) std::cout << "LIMITE CARTE\n";
    else if (medCpu > medGpu) std::cout << "LIMITE PROCESSEUR\n";
    else std::cout << "LIMITE EGALITE\n";
    return 0;
}
