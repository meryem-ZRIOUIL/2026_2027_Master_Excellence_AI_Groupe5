
#include "dataviz/structures/NoeudArbre.h"

#include <utility>

NoeudArbre::NoeudArbre(int valeur)
    : valeur(valeur),
      gauche(nullptr),
      droite(nullptr) {
}

int NoeudArbre::getValeur() const {
    return valeur;
}

const NoeudArbre* NoeudArbre::getGauche() const {
    return gauche.get();
}

const NoeudArbre* NoeudArbre::getDroite() const {
    return droite.get();
}

void NoeudArbre::setGauche(std::unique_ptr<NoeudArbre> noeud) {
    gauche = std::move(noeud);
}

void NoeudArbre::setDroite(std::unique_ptr<NoeudArbre> noeud) {
    droite = std::move(noeud);
}
