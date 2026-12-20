#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/structures/NoeudArbre.h"

#include <memory>
#include <vector>

class BinarySearchTree : public StructureDonnees {
private:

    // Racine de l'arbre
    std::unique_ptr<NoeudArbre> racine;

    // Recherche du lien contenant le noeud
    // ou de la position d'insertion
    std::unique_ptr<NoeudArbre>& trouverLien(int valeur);

    // Types de parcours
    enum class Ordre {
        Infixe,
        Prefixe,
        Postfixe
    };

    // Methode recursive commune aux trois parcours
    static void parcourir(
        const NoeudArbre* noeud,
        Ordre ordre,
        std::vector<int>& resultat
    );

public:

    // Gestion des elements
    bool inserer(int valeur);

    bool supprimer(int valeur);

    bool rechercher(int valeur) const;

    // Chemin suivi pendant une recherche
    std::vector<int> cheminRecherche(int valeur) const;

    // Parcours de l'arbre
    std::vector<int> parcoursInfixe() const;

    std::vector<int> parcoursPrefixe() const;

    std::vector<int> parcoursPostfixe() const;

    // Acces en lecture seule
    const NoeudArbre* getRacine() const;

    // Suppression de tous les elements
    void vider() override;
};