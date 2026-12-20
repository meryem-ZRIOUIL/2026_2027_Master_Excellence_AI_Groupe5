
#pragma once

#include "dataviz/structures/Sommet.h"

class Arete {
private:
    Sommet* source;
    Sommet* destination;
    float poids;

public:
    Arete(Sommet* source, Sommet* destination, float poids = 1.0f);

    Sommet* getSource() const;
    Sommet* getDestination() const;

    float getPoids() const;

    void setPoids(float nouveauPoids);
};
