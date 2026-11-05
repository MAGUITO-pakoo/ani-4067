#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    unsigned long long n;
    int N;
    std::cin >> n >> N;
    std::vector<unsigned long long> emplacements(n, 0);
    std::set<unsigned long long> textures;
    int mortes = 0, larges = 0;

    for (int k = 0; k < N; ++k) {
        std::string ordre;
        std::cin >> ordre;
        if (ordre == "cree") {
            unsigned long long h;
            std::cin >> h;
            textures.insert(h);
        } else if (ordre == "detruit") {
            unsigned long long h;
            std::cin >> h;
            textures.erase(h);
        } else if (ordre == "set") {
            unsigned long long i, h;
            std::cin >> i >> h;
            if (i >= n) {
                std::cout << "SET IGNORE " << i << "\n";
            } else {
                emplacements[i] = h;
                if (h > 4294967295ULL) ++larges;
            }
        } else if (ordre == "get") {
            unsigned long long i;
            std::cin >> i;
            unsigned long long h = (i >= n) ? 0 : emplacements[i];
            if (h == 0) {
                std::cout << "GET " << i << " 0 VIDE\n";
            } else if (textures.count(h)) {
                std::cout << "GET " << i << " " << h << " VIVANTE\n";
            } else {
                std::cout << "GET " << i << " " << h << " MORTE\n";
                ++mortes;
            }
        }
    }
    std::cout << "MORTES " << mortes << "\n";
    std::cout << "LARGES " << larges << "\n";
    return 0;
}