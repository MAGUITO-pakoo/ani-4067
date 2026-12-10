#include <iostream>
#include <string>
#include <vector>

struct Segment {
    long long debut, fin;
    std::string genre, risque;
};

static std::string risqueDe(const std::string &genre) {
    if (genre == "TETE" || genre == "MARCHE") return "NUL";
    if (genre == "CONSTANTE") return "FAIBLE";
    if (genre == "ACCELERE" || genre == "VERTICAL") return "FORT";
    return "TRES_FORT";
}

int main() {
    long long T;
    int N = 0;
    std::cin >> T >> N;
    std::vector<Segment> segments;
    long long premierSigne = -1;
    std::string genreSigne;
    for (int i = 0; i < N; ++i) {
        long long t;
        std::string type, genre;
        std::cin >> t >> type >> genre;
        if (type == "MOUVEMENT") {
            if (!segments.empty()) segments.back().fin = t;
            Segment s;
            s.debut = t;
            s.fin = T;
            s.genre = genre;
            s.risque = risqueDe(genre);
            segments.push_back(s);
        } else if (type == "SIGNE" && premierSigne < 0) {
            premierSigne = t;
            genreSigne = genre;
        }
    }
    if (segments.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    } else {
        for (const Segment &s : segments) {
            std::cout << "SEGMENT " << s.debut << " " << s.fin << " " << s.genre << " " << s.risque << "\n";
        }
    }
    long long arret = (premierSigne < 0) ? T : premierSigne;
    if (premierSigne < 0) std::cout << "PREMIER_SIGNE AUCUN\n";
    else std::cout << "PREMIER_SIGNE " << premierSigne << " " << genreSigne << "\n";
    std::cout << "ARRET " << arret << "\n";
    long long conflit = 0;
    for (const Segment &s : segments) {
        if (s.risque == "FORT" || s.risque == "TRES_FORT") {
            long long fin = s.fin < arret ? s.fin : arret;
            if (fin > s.debut) conflit += fin - s.debut;
        }
    }
    std::cout << "CONFLIT " << conflit << "\n";
    std::cout << "DE_TROP " << T - arret << "\n";
    return 0;
}
