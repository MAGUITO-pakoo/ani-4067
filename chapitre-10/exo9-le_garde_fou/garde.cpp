#include <iostream>
#include <string>

class Session {
public:
    bool Wait() {
        if (mOuverte) { ++mRefus; return false; }
        return true;
    }
    bool Begin() {
        if (mOuverte) { ++mRefus; return false; }
        mOuverte = true;
        ++mDebuts;
        return true;
    }
    bool End() {
        if (!mOuverte) { ++mRefus; return false; }
        mOuverte = false;
        ++mFins;
        return true;
    }
    int Debuts() const { return mDebuts; }
    int Fins() const { return mFins; }
    int Refus() const { return mRefus; }
    bool Ouverte() const { return mOuverte; }

private:
    bool mOuverte = false;
    int mDebuts = 0;
    int mFins = 0;
    int mRefus = 0;
};

class GardeTrame {
public:
    explicit GardeTrame(Session &s) : mSession(s) {}
    ~GardeTrame() { mSession.End(); }
    GardeTrame(const GardeTrame &) = delete;
    GardeTrame &operator=(const GardeTrame &) = delete;

private:
    Session &mSession;
};

static int boucleSansGarde(const std::string &mot, Session &s) {
    int images = 0;
    for (char signe : mot) {
        bool etat = s.Wait();
        s.Begin();
        if (!etat && (signe == 'N' || signe == 'C')) signe = 'V';
        if (signe == 'C') continue;
        if (signe == 'R') return images;
        if (signe == 'N') ++images;
        s.End();
    }
    return images;
}

static int boucleAvecGarde(const std::string &mot, Session &s) {
    int images = 0;
    for (char signe : mot) {
        bool etat = s.Wait();
        s.Begin();
        GardeTrame garde(s);
        if (!etat && (signe == 'N' || signe == 'C')) signe = 'V';
        if (signe == 'C') continue;
        if (signe == 'R') return images;
        if (signe == 'N') ++images;
    }
    return images;
}

static void afficher(const char *nom, const Session &s, int images) {
    std::cout << nom << " DEBUTS " << s.Debuts() << " FINS " << s.Fins() << " REFUS "
              << s.Refus() << " IMAGES " << images << " OUVERTE "
              << (s.Ouverte() ? "OUI" : "NON") << "\n";
}

int main() {
    int T;
    std::cin >> T;
    std::string mot;
    if (T > 0) std::cin >> mot;

    Session sans;
    int imagesSans = boucleSansGarde(mot, sans);
    afficher("SANS", sans, imagesSans);

    Session avec;
    int imagesAvec = boucleAvecGarde(mot, avec);
    afficher("AVEC", avec, imagesAvec);
    return 0;
}
