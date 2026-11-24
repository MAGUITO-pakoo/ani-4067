#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Drapeaux {
    bool lit = false;
    bool ecrit = false;
    bool env = false;
    bool getenv = false;
};

int main() {
    int R = 0;
    std::cin >> R;
    std::vector<std::string> ordre;
    std::map<std::string, Drapeaux> reglages;

    for (int i = 0; i < R; ++i) {
        std::string nom, action;
        std::cin >> nom >> action;
        if (!reglages.count(nom)) ordre.push_back(nom);
        Drapeaux &d = reglages[nom];
        if (action == "LIT") d.lit = true;
        else if (action == "ECRIT") d.ecrit = true;
        else if (action == "ENV") d.env = true;
        else if (action == "GETENV") d.getenv = true;
    }

    int menus = 0;
    for (const std::string &nom : ordre) {
        const Drapeaux &d = reglages[nom];
        std::string classe;
        if (d.getenv) classe = "CACHE";
        else if (!d.lit) classe = "FANTOME";
        else if (!d.ecrit && !d.env) classe = "CONSTANTE";
        else classe = "MENU";
        if (classe == "MENU") ++menus;
        std::cout << nom << " " << classe << "\n";
    }
    std::cout << "MENU " << menus << " SUR " << ordre.size() << "\n";
    return 0;
}
