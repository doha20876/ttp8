#include <iostream>
#include <string>
#include <vector>
using namespace std;

class SortieAudio {
public:
    virtual void ouvrir() = 0;
    virtual void jouer(const string& son) = 0;
    virtual void fermer() = 0;
    virtual ~SortieAudio() {}
};

class HautParleur : public SortieAudio {
public:
    void ouvrir() override { cout << "Haut-parleur ouvert\n"; }
    void jouer(const string& son) override { cout << "Haut-parleur joue : " << son << endl; }
    void fermer() override { cout << "Haut-parleur ferme\n"; }
};

class CasqueBT : public SortieAudio {
public:
    void ouvrir() override { cout << "Casque Bluetooth connecte\n"; }
    void jouer(const string& son) override { cout << "Casque Bluetooth joue : " << son << endl; }
    void fermer() override { cout << "Casque Bluetooth deconnecte\n"; }
};

class SortieHDMI : public SortieAudio {
public:
    void ouvrir() override { cout << "Sortie HDMI ouverte\n"; }
    void jouer(const string& son) override { cout << "Sortie HDMI diffuse : " << son << endl; }
    void fermer() override { cout << "Sortie HDMI fermee\n"; }
};

void tester(SortieAudio* s) {
    s->ouvrir();
    s->jouer("musique.mp3");
    s->fermer();
}

int main() {
    vector<SortieAudio*> peripheriques = {new HautParleur(), new CasqueBT(), new SortieHDMI()};
    for (auto p : peripheriques) tester(p);
    for (auto p : peripheriques) delete p;
    return 0;
}
