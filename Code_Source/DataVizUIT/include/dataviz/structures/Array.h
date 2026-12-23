#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include <vector>

class Array : public StructureDonnees
{
    friend struct AccesInterne;     // traced operations (pedagogie/) work on the real data

private:
    std::vector<int> elements;

public:
    void inserer(int position, int valeur);
    bool supprimer(int position);
    int obtenir(int position) const;
    int rechercher(int valeur) const;
    void echanger(int i, int j);
    bool deplacer(int origine, int destination);    // `destination` is the final index
    void vider() override;
    void afficher() const;

    const std::vector<int>& getElements() const;
};
