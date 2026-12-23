#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/structures/NoeudListe.h"

class LinkedList : public StructureDonnees
{
    friend struct AccesInterne;     // traced operations (pedagogie/) work on the real data

private:
    NoeudListe* tete;

public:
    LinkedList();
    ~LinkedList() override;

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void insererDebut(int valeur);
    void insererFin(int valeur);
    void insererPosition(int position, int valeur);
    bool supprimer(int position);
    int obtenir(int position) const;
    void inverser();
    bool deplacer(int origine, int destination);    // relinks the node, `destination` is the final position
    int rechercher(int valeur) const;
    void afficher() const;
    void vider() override;

    const NoeudListe* getTete() const;
};
