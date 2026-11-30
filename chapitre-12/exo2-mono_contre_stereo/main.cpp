#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    std::cin >> N;
    long long mono = 0, stereo = 0;
    std::vector<std::string> doublent;
    for (int i = 0; i < N; ++i) {
        std::string nom, p;
        long long cout_;
        std::cin >> nom >> cout_ >> p;
        mono += cout_;
        if (p == "V") {
            stereo += 2 * cout_;
            doublent.push_back(nom);
        } else {
            stereo += cout_;
        }
    }
    long long naif = 2 * mono;
    std::cout << "MONO " << mono << "\n";
    std::cout << "STEREO " << stereo << "\n";
    if (mono == 0) std::cout << "RAPPORT AUCUN\n";
    else std::cout << "RAPPORT " << stereo * 100 / mono << "\n";
    std::cout << "NAIF " << naif << "\n";
    std::cout << "ECONOMIE " << naif - stereo << "\n";
    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string &n : doublent) std::cout << " " << n;
    }
    std::cout << "\n";
    return 0;
}
