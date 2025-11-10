#include <iostream>
#include <vector>
#include <memory>
#include <string>
using namespace std;

class Plugin {
public:
    virtual string nom() const = 0;
    virtual string traiter(const string& texte) = 0;
    virtual ~Plugin() {}
    static unique_ptr<Plugin> creerPlugin(const string& type);
};

class CorrecteurOrthographique : public Plugin {
public:
    string nom() const override { return "Correcteur Orthographique"; }
    string traiter(const string& texte) override {
        string t = texte;
        size_t pos = t.find("bonjor");
        if (pos != string::npos) t.replace(pos, 6, "bonjour");
        return t;
    }
};

class TraducteurAnglais : public Plugin {
public:
    string nom() const override { return "Traducteur Anglais"; }
    string traiter(const string& texte) override {
        string t = texte;
        size_t pos = t.find("bonjour");
        if (pos != string::npos) t.replace(pos, 7, "hello");
        return t;
    }
};

class AnalyseurStyle : public Plugin {
public:
    string nom() const override { return "Analyseur de Style"; }
    string traiter(const string& texte) override {
        int count = 0;
        for (char c : texte) if (c == '.') count++;
        string res = texte;
        if (count > 2) res += " [Texte long détecté]";
        return res;
    }
};

unique_ptr<Plugin> Plugin::creerPlugin(const string& type) {
    if (type == "correcteur") return make_unique<CorrecteurOrthographique>();
    if (type == "traducteur") return make_unique<TraducteurAnglais>();
    if (type == "analyseur") return make_unique<AnalyseurStyle>();
    return nullptr;
}

int main() {
    string texte;
    cout << "Entrez un texte : ";
    getline(cin, texte);
    vector<unique_ptr<Plugin>> plugins;
    plugins.push_back(Plugin::creerPlugin("correcteur"));
    plugins.push_back(Plugin::creerPlugin("traducteur"));
    plugins.push_back(Plugin::creerPlugin("analyseur"));
    for (auto& p : plugins) {
        texte = p->traiter(texte);
        cout << "[" << p->nom() << "] => " << texte << endl;
    }
    return 0;
}
