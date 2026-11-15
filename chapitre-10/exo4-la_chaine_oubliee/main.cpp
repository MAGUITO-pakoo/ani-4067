#include <iostream>
#include <string>

int main() {
    int K, N;
    std::cin >> K >> N;
    bool ouverte = false;
    int idx[2] = {0, 0};
    bool held[2] = {false, false};
    int journal = 0, avertissements = 0, silencieux = 0;

    for (int n = 1; n <= N; ++n) {
        std::string nom;
        std::cin >> nom;
        std::cout << n << " " << nom << " ";
        if (nom == "wait") {
            if (ouverte) {
                std::cout << "REFUSE\n";
                ++journal;
            } else {
                std::cout << "OK\n";
            }
        } else if (nom == "begin") {
            if (ouverte) {
                std::cout << "REFUSE\n";
                ++journal;
            } else {
                ouverte = true;
                std::cout << "OK\n";
            }
        } else if (nom == "acquire") {
            std::string o;
            std::cin >> o;
            int x = (o == "G") ? 0 : 1;
            if (held[x]) {
                std::cout << "REFUSE\n";
                ++silencieux;
            } else {
                held[x] = true;
                std::cout << "OK " << idx[x] << "\n";
            }
        } else if (nom == "release") {
            std::string o;
            std::cin >> o;
            int x = (o == "G") ? 0 : 1;
            if (!held[x]) {
                std::cout << "REFUSE\n";
                ++silencieux;
            } else {
                held[x] = false;
                idx[x] = (idx[x] + 1) % K;
                std::cout << "OK\n";
            }
        } else if (nom == "end") {
            std::string a;
            std::cin >> a;
            bool projection = (a != "-");
            int g = 0, d = 0;
            if (projection) {
                std::string b;
                std::cin >> b;
                g = std::stoi(a);
                d = std::stoi(b);
            }
            if (!ouverte) {
                std::cout << "REFUSE AUCUNE\n";
                ++journal;
            } else {
                ouverte = false;
                if (projection && g && held[0]) {
                    std::cout << "REFUSE ACQUISE G\n";
                    ++journal;
                } else if (projection && d && held[1]) {
                    std::cout << "REFUSE ACQUISE D\n";
                    ++journal;
                } else {
                    std::cout << "OK";
                    if (projection) {
                        if (!g) { std::cout << " AVERT G"; ++avertissements; }
                        if (!d) {
                            if (g) std::cout << " AVERT D";
                            else std::cout << " D";
                            ++avertissements;
                        }
                    }
                    std::cout << "\n";
                }
            }
        }
    }
    std::cout << "JOURNAL " << journal << "\n";
    std::cout << "AVERTISSEMENTS " << avertissements << "\n";
    std::cout << "SILENCIEUX " << silencieux << "\n";
    return 0;
}
