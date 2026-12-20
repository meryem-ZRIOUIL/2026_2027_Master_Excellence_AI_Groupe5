#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/BinarySearchTree.h"

class RechercheArbre : public Algorithme {
private:
    const BinarySearchTree& arbre;
    int cible;

public:
    RechercheArbre(const BinarySearchTree& arbre, int cible);

    void executer() override;
};