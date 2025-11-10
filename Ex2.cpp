#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
using namespace std;

struct Vec3 {
    float x, y, z;
    Vec3(float a=0, float b=0, float c=0) : x(a), y(b), z(c) {}
};

class Lumiere {
public:
    virtual float intensite(const Vec3& position) const = 0;
    virtual ~Lumiere() {}
};

class LumiereDirectionnelle : public Lumiere {
    Vec3 direction;
    float intensiteBase;
public:
    LumiereDirectionnelle(const Vec3& dir, float i) : direction(dir), intensiteBase(i) {}
    float intensite(const Vec3&) const override { return intensiteBase; }
};

class LumierePonctuelle : public Lumiere {
    Vec3 position;
    float attenuation;
public:
    LumierePonctuelle(const Vec3& pos, float att) : position(pos), attenuation(att) {}
    float intensite(const Vec3& p) const override {
        float dx = p.x - position.x, dy = p.y - position.y, dz = p.z - position.z;
        float dist2 = dx*dx + dy*dy + dz*dz;
        return 1.0f / (1.0f + attenuation * dist2);
    }
};

class LumiereSpot : public Lumiere {
    Vec3 position;
    Vec3 direction;
    float angle;
public:
    LumiereSpot(const Vec3& pos, const Vec3& dir, float a) : position(pos), direction(dir), angle(a) {}
    float intensite(const Vec3& p) const override {
        float dx = p.x - position.x, dy = p.y - position.y, dz = p.z - position.z;
        float dist = sqrt(dx*dx + dy*dy + dz*dz);
        return (dist < angle) ? 1.0f / (1.0f + dist) : 0.0f;
    }
};

float calculerEclairage(const vector<unique_ptr<Lumiere>>& lumieres, const Vec3& point) {
    float somme = 0;
    for (auto& l : lumieres) somme += l->intensite(point);
    return somme;
}

int main() {
    vector<unique_ptr<Lumiere>> lumieres;
    lumieres.push_back(make_unique<LumiereDirectionnelle>(Vec3(1,0,0), 0.8f));
    lumieres.push_back(make_unique<LumierePonctuelle>(Vec3(0,0,0), 0.1f));
    lumieres.push_back(make_unique<LumiereSpot>(Vec3(0,0,0), Vec3(1,0,0), 5.0f));
    Vec3 point(2,2,2);
    cout << "Eclairage au point (2,2,2) : " << calculerEclairage(lumieres, point) << endl;
    return 0;
}
