#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Liaison {
    std::string main;
    std::string commande;
};

int main() {
    std::map<std::string, Liaison> table = {
        {"SELECT", {"DROITE", "SOURIS_G"}},
        {"GRAB", {"DROITE", "SOURIS_D"}},
        {"MENU", {"GAUCHE", "TAB"}},
        {"MOVE", {"GAUCHE", "FLECHES"}},
        {"AIM_POSE", {"DROITE", "AUCUNE"}},
        {"GRIP_POSE", {"DROITE", "AUCUNE"}},
        {"HAPTIC", {"DROITE", "AUCUNE"}},
        {"SELECT_LEFT", {"GAUCHE", "SOURIS_M"}},
        {"GRAB_LEFT", {"GAUCHE", "MAJ_G"}},
        {"AIM_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"GRIP_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"HAPTIC_LEFT", {"GAUCHE", "AUCUNE"}},
        {"MOVE_RIGHT", {"DROITE", "IJKL"}}};

    int A, T;
    std::cin >> A >> T;
    std::vector<Liaison> actions;
    int droite = 0, gauche = 0;
    for (int i = 0; i < A; ++i) {
        std::string nom, usage;
        std::cin >> nom >> usage;
        Liaison l = table[usage];
        actions.push_back(l);
        if (l.main == "DROITE") ++droite; else ++gauche;
        std::cout << nom << " " << l.main << " " << l.commande << "\n";
    }

    const std::set<std::string> tete = {"Z", "Q", "S", "D", "W", "A"};
    int imagesTete = 0;
    for (int t = 1; t <= T; ++t) {
        int k;
        std::cin >> k;
        std::set<std::string> tenues;
        for (int j = 0; j < k; ++j) {
            std::string c;
            std::cin >> c;
            tenues.insert(c);
        }
        bool bougeTete = false;
        for (const std::string &c : tenues) {
            if (tete.count(c)) bougeTete = true;
        }
        if (bougeTete) ++imagesTete;

        std::cout << t;
        for (const Liaison &l : actions) {
            std::cout << " ";
            const std::string &c = l.commande;
            if (c == "AUCUNE") {
                std::cout << "-";
            } else if (c == "FLECHES") {
                int x = (tenues.count("F_DROITE") ? 1 : 0) - (tenues.count("F_GAUCHE") ? 1 : 0);
                int y = (tenues.count("F_HAUT") ? 1 : 0) - (tenues.count("F_BAS") ? 1 : 0);
                std::cout << x << "," << y;
            } else if (c == "IJKL") {
                int x = (tenues.count("L") ? 1 : 0) - (tenues.count("J") ? 1 : 0);
                int y = (tenues.count("I") ? 1 : 0) - (tenues.count("K") ? 1 : 0);
                std::cout << x << "," << y;
            } else {
                std::cout << (tenues.count(c) ? 1 : 0);
            }
        }
        std::cout << "\n";
    }
    std::cout << "DROITE " << droite << "\n";
    std::cout << "GAUCHE " << gauche << "\n";
    std::cout << "TETE " << imagesTete << "\n";
    return 0;
}
