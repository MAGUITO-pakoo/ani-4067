#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Hote {
    std::string ip, code;
    long long derniere;
};

int main() {
    long long T;
    int N;
    if (!(std::cin >> T >> N)) return 0;
    std::vector<Hote> liste;
    int arrivees = 0, partis = 0;
    for (int i = 0; i < N; ++i) {
        long long t;
        std::string type;
        std::cin >> t >> type;
        std::vector<Hote> reste;
        for (const Hote& h : liste) {
            if (t - h.derniere > T) {
                std::printf("%lld PARTI %s %s\n", t, h.ip.c_str(), h.code.c_str());
                ++partis;
            } else {
                reste.push_back(h);
            }
        }
        liste = reste;
        if (type == "BALISE") {
            std::string ip, code;
            std::cin >> ip >> code;
            bool connu = false;
            for (Hote& h : liste) {
                if (h.ip == ip && h.code == code) {
                    h.derniere = t;
                    connu = true;
                }
            }
            if (!connu) {
                Hote h = {ip, code, t};
                liste.push_back(h);
                ++arrivees;
            }
        } else {
            if (liste.empty()) {
                std::printf("%lld VIDE\n", t);
            } else {
                for (const Hote& h : liste)
                    std::printf("%lld HOTE %s %s %lld\n", t, h.ip.c_str(), h.code.c_str(), t - h.derniere);
            }
        }
    }
    std::printf("ARRIVEES %d PARTIS %d\n", arrivees, partis);
    return 0;
}
