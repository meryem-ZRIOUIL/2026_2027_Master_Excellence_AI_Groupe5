
#include "dataviz/structures/LinkedList.h"

#include <utility>

LinkedList::LinkedList()
    : tete(nullptr) {
}

LinkedList::~LinkedList() {
    vider();
}

void LinkedList::insererDebut(int valeur) {
    auto nouveau = std::make_unique<NoeudListe>(valeur);

    nouveau->setSuivant(std::move(tete));
    tete = std::move(nouveau);

    ++taille;
}

void LinkedList::insererFin(int valeur) {
    auto nouveau = std::make_unique<NoeudListe>(valeur);

    if (!tete) {
        tete = std::move(nouveau);
    } else {
        NoeudListe* courant = tete.get();

        while (courant->getSuivant()) {
            courant = courant->getSuivant();
        }

        courant->setSuivant(std::move(nouveau));
    }

    ++taille;
}

void LinkedList::supprimer(int valeur) {
    if (!tete) {
        return;
    }

    if (tete->getValeur() == valeur) {
        auto ancienneTete = std::move(tete);
        tete = ancienneTete->suivant ? std::move(ancienneTete->suivant) : nullptr;
        ancienneTete->suivant.reset();

        --taille;
        return;
    }

    NoeudListe* precedent = tete.get();

    while (precedent->getSuivant() &&
           precedent->getSuivant()->getValeur() != valeur) {
        precedent = precedent->getSuivant();
    }

    if (precedent->getSuivant()) {
        auto aSupprimer = std::move(precedent->suivant);
        precedent->setSuivant(std::move(aSupprimer->suivant));
        aSupprimer->suivant.reset();

        --taille;
    }
}

bool LinkedList::rechercher(int valeur) const {
    NoeudListe* courant = tete.get();

    while (courant) {
        if (courant->getValeur() == valeur) {
            return true;
        }

        courant = courant->getSuivant();
    }

    return false;
}

std::vector<int> LinkedList::parcours() const {
    std::vector<int> elements;
    NoeudListe* courant = tete.get();

    while (courant) {
        elements.push_back(courant->getValeur());
        courant = courant->getSuivant();
    }

    return elements;
}

NoeudListe* LinkedList::getTete() const {
    return tete.get();
}

void LinkedList::vider() {
    while (tete) {
        auto suivant = std::move(tete->suivant);
        tete->suivant.reset();
        tete = std::move(suivant);
    }

    taille = 0;
}
