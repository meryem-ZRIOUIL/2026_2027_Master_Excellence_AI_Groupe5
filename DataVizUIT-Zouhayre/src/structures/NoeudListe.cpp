#include "dataviz/structures/NoeudListe.h"

#include <utility>

NoeudListe::NoeudListe(int valeur)
    : valeur(valeur), suivant(nullptr) {
}

int NoeudListe::getValeur() const {
    return valeur;
}

NoeudListe* NoeudListe::getSuivant() const {
    return suivant.get();
}

void NoeudListe::setSuivant(std::unique_ptr<NoeudListe> noeud) {
    suivant = std::move(noeud);
}