#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/structures/NoeudArbre.h"

#include <vector>

class BinarySearchTree : public StructureDonnees
{
    friend struct AccesInterne;     // traced operations (pedagogie/) work on the real data

private:
    NoeudArbre* racine;

    NoeudArbre* insererRecursif(NoeudArbre* noeud, int valeur);
    NoeudArbre* supprimerRecursif(NoeudArbre* noeud, int valeur);
    NoeudArbre* trouverMinimum(NoeudArbre* noeud) const;
    bool rechercherRecursif(NoeudArbre* noeud, int valeur) const;

    void afficherInfixeRecursif(NoeudArbre* noeud) const;
    void afficherRecursif(NoeudArbre* noeud, int niveau) const;
    void viderRecursif(NoeudArbre* noeud);
    void parcoursInfixeRecursif(const NoeudArbre* noeud, std::vector<int>& resultat) const;

public:
    BinarySearchTree();
    ~BinarySearchTree() override;

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    bool inserer(int valeur);
    bool supprimer(int valeur);
    bool rechercher(int valeur) const;

    void afficherInfixe() const;
    void afficher() const;

    void vider() override;

    const NoeudArbre* getRacine() const;

    // Values compared while searching for `valeur`, from the root downwards.
    // The last value equals `valeur` only if it is in the tree.
    std::vector<int> cheminRecherche(int valeur) const;

    std::vector<int> parcoursInfixe() const;
};
