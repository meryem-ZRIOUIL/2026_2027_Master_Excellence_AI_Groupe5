
#include "dataviz/structures/Sommet.h"

Sommet::Sommet(int id, const std::string& nom, float x, float y)
    : id(id), nom(nom), x(x), y(y) {
}

int Sommet::getId() const {
    return id;
}

const std::string& Sommet::getNom() const {
    return nom;
}

float Sommet::getX() const {
    return x;
}

float Sommet::getY() const {
    return y;
}

void Sommet::setNom(const std::string& nouveauNom) {
    nom = nouveauNom;
}

void Sommet::setPosition(float x, float y) {
    this->x = x;
    this->y = y;
}
