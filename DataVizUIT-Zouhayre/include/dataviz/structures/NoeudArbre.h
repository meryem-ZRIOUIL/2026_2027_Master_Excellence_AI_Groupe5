#pragma once

#include <memory>

class BinarySearchTree;

class NoeudArbre {
private:
    friend class BinarySearchTree;

    int valeur;
    std::unique_ptr<NoeudArbre> gauche;
    std::unique_ptr<NoeudArbre> droite;

public:
    explicit NoeudArbre(int valeur);

    int getValeur() const;

    // Acces en lecture seule
    const NoeudArbre* getGauche() const;
    const NoeudArbre* getDroite() const;

    // Modification des enfants
    void setGauche(std::unique_ptr<NoeudArbre> noeud);
    void setDroite(std::unique_ptr<NoeudArbre> noeud);
};