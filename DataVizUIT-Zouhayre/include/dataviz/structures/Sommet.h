
#pragma once

#include <string>

class Sommet {
private:
    int id;
    std::string nom;

    float x;
    float y;

public:
    Sommet(int id, const std::string& nom, float x = 0.0f, float y = 0.0f);

    int getId() const;
    const std::string& getNom() const;

    float getX() const;
    float getY() const;

    void setNom(const std::string& nouveauNom);
    void setPosition(float x, float y);
};
