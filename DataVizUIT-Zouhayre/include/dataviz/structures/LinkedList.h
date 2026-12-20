
#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/structures/NoeudListe.h"

#include <memory>
#include <vector>

class LinkedList : public StructureDonnees {
private:
    std::unique_ptr<NoeudListe> tete;

public:
    LinkedList();
    ~LinkedList() override;

    void insererDebut(int valeur);
    void insererFin(int valeur);
    void supprimer(int valeur);

    bool rechercher(int valeur) const;
    std::vector<int> parcours() const;

    NoeudListe* getTete() const;

    void vider() override;
};
