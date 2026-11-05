#include <iostream>
#include <string>
#include <vector>

int main() {
    long long L, H;
    int F, N;
    std::cin >> L >> H >> F >> N;
    bool offscreen = false, bloque = false;
    std::vector<long long> tw, th;
    int cible = 0;
    long long zw = L, zh = H;
    std::vector<bool> pris(F, false);
    int images = 0;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;
        if (ordre == "allume") {
            std::string nom;
            std::cin >> nom;
            if (!bloque && nom == "OFFSCREEN") offscreen = true;
        } else if (ordre == "cible") {
            long long w, h;
            std::cin >> w >> h;
            if (bloque) continue;
            if (!offscreen) {
                std::cout << "CIBLE NULLE\n";
            } else {
                tw.push_back(w);
                th.push_back(h);
                std::cout << "CIBLE " << tw.size() << " " << w << " " << h << "\n";
            }
        } else if (ordre == "vers") {
            int k;
            std::cin >> k;
            if (bloque) continue;
            if (k == 0 || k <= static_cast<int>(tw.size())) cible = k;
            else std::cout << "VERS REFUSE\n";
        } else if (ordre == "taille") {
            long long w, h;
            std::cin >> w >> h;
            if (!bloque) { zw = w; zh = h; }
        } else if (ordre == "image") {
            if (bloque) continue;
            int n = images + 1;
            int tampon = (n - 1) % F;
            if (pris[tampon]) {
                std::cout << "BLOQUE " << n << "\n";
                bloque = true;
                continue;
            }
            if (cible == 0) {
                std::cout << "IMAGE " << n << " FENETRE\n";
            } else {
                std::cout << "IMAGE " << n << " CIBLE " << cible << "\n";
                if (zw > tw[cible - 1] || zh > th[cible - 1]) pris[tampon] = true;
            }
            ++images;
        }
    }
    std::cout << "IMAGES " << images << "\n";
    std::cout << "ETAT " << (bloque ? "BLOQUE" : "LIBRE") << "\n";
    return 0;
}