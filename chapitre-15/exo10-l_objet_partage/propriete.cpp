#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long arrivee;
    long long id;
    std::string action;
};

int main() {
    int N;
    if (!(std::cin >> N)) N = 0;
    std::vector<Message> msgs;
    for (int i = 0; i < N; ++i) {
        long long t, id, lat;
        std::string action;
        std::cin >> t >> id >> action >> lat;
        Message m = {t + lat, id, action};
        msgs.push_back(m);
    }
    std::stable_sort(msgs.begin(), msgs.end(),
                     [](const Message& a, const Message& b) { return a.arrivee < b.arrivee; });
    long long proprio = 0;
    int accordes = 0, refuses = 0, ignores = 0;
    for (const Message& m : msgs) {
        const char* res;
        if (m.action == "PRENDRE") {
            if (proprio == 0) {
                proprio = m.id;
                ++accordes;
                res = "ACCORDE";
            } else {
                ++refuses;
                res = "REFUSE";
            }
        } else {
            if (proprio == m.id) {
                proprio = 0;
                res = "RENDU";
            } else {
                ++ignores;
                res = "IGNORE";
            }
        }
        std::printf("%lld %lld %s %s\n", m.arrivee, m.id, m.action.c_str(), res);
    }
    std::printf("ACCORDES %d REFUSES %d IGNORES %d\n", accordes, refuses, ignores);
    std::printf("PROPRIETAIRE %lld\n", proprio);
    return 0;
}
