
#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include <vector>

class Array : public StructureDonnees {
private:
    std::vector<int> elements;

public:
    Array() = default;
    ~Array() override = default;

    void inserer(int position, int valeur);
    void supprimer(int position);
    int obtenir(int position) const;
    int rechercher(int valeur) const;
    void echanger(int i, int j);
    void vider() override;

    const std::vector<int>& getElements() const;
};
