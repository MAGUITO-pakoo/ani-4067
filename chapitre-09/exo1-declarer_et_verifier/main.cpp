#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

int main() {
    std::map<std::string, int> usages = {
        {"SELECT", 0},        {"GRAB", 1},           {"MENU", 2},
        {"MOVE", 3},          {"AIM_POSE", 4},       {"GRIP_POSE", 5},
        {"HAPTIC", 6},        {"SELECT_LEFT", 7},    {"GRAB_LEFT", 8},
        {"AIM_POSE_LEFT", 9}, {"GRIP_POSE_LEFT", 10}, {"HAPTIC_LEFT", 11},
        {"MOVE_RIGHT", 12}};

    int N;
    std::cin >> N;
    std::vector<std::string> noms;
    std::set<std::string> vus;
    bool attache = false;
    unsigned long long k = 0;
    int doubles = 0;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;
        if (ordre == "cree") {
            std::string nom, type, usage;
            std::cin >> nom >> type >> usage;
            if (vus.count(nom)) ++doubles;
            vus.insert(nom);
            noms.push_back(nom);
            std::cout << "ACTION " << noms.size() << " " << nom << " " << type
                      << " " << usages[usage] << "\n";
        } else if (ordre == "attache") {
            if (attache) {
                std::cout << "ATTACHE REFUSE\n";
            } else {
                attache = true;
                k = noms.size();
                std::cout << "ATTACHE " << k << "\n";
            }
        } else if (ordre == "lit") {
            unsigned long long h;
            std::cin >> h;
            if (h == 0 || h > noms.size()) {
                std::cout << "LIT " << h << " INVALIDE\n";
            } else if (!attache || h > k) {
                std::cout << "LIT " << h << " INCONNUE\n";
            } else {
                std::cout << "LIT " << h << " " << noms[h - 1] << "\n";
            }
        }
    }
    std::cout << "ACTIONS " << noms.size() << "\n";
    std::cout << "ATTACHEES " << (attache ? k : 0) << "\n";
    std::cout << "NOMS EN DOUBLE " << doubles << "\n";
    return 0;
}
