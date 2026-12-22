#include "dataviz/structures/LinkedList.h"
#include <iostream>
#include <stdexcept>

LinkedList::LinkedList()
{
    tete = nullptr;
    taille = 0;
}

LinkedList::~LinkedList()
{
    vider();
}

void LinkedList::insererDebut(int valeur)
{
    NoeudListe* nouveau = new NoeudListe(valeur);

    nouveau->suivant = tete;
    tete = nouveau;

    taille++;
}

void LinkedList::insererFin(int valeur)
{
    NoeudListe* nouveau = new NoeudListe(valeur);

    if (tete == nullptr)
    {
        tete = nouveau;
    }
    else
    {
        NoeudListe* courant = tete;

        while (courant->suivant != nullptr)
            courant = courant->suivant;

        courant->suivant = nouveau;
    }

    taille++;
}

void LinkedList::insererPosition(int position, int valeur)
{
    if (position < 0 || position > taille)
        return;

    if (position == 0)
    {
        insererDebut(valeur);
        return;
    }

    if (position == taille)
    {
        insererFin(valeur);
        return;
    }

    NoeudListe* nouveau = new NoeudListe(valeur);
    NoeudListe* courant = tete;

    for (int i = 0; i < position - 1; i++)
        courant = courant->suivant;

    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;

    taille++;
}

bool LinkedList::supprimer(int position)
{
    if (position < 0 || position >= taille)
        return false;

    NoeudListe* temporaire = tete;

    if (position == 0)
    {
        tete = tete->suivant;
        delete temporaire;
        taille--;
        return true;
    }

    NoeudListe* precedent = nullptr;

    for (int i = 0; i < position; i++)
    {
        precedent = temporaire;
        temporaire = temporaire->suivant;
    }

    precedent->suivant = temporaire->suivant;

    delete temporaire;
    taille--;

    return true;
}

int LinkedList::obtenir(int position) const
{
    if (position < 0 || position >= taille)
        throw std::out_of_range("Position invalide");

    const NoeudListe* courant = tete;

    for (int i = 0; i < position; i++)
        courant = courant->suivant;

    return courant->valeur;
}

bool LinkedList::deplacer(int origine, int destination)
{
    if (origine < 0 || origine >= taille || destination < 0 || destination >= taille)
        return false;

    // `lien` is the pointer to change: the head or some node's `suivant`.
    NoeudListe** lien = &tete;

    for (int i = 0; i < origine; i++)
        lien = &(*lien)->suivant;

    NoeudListe* noeud = *lien;
    *lien = noeud->suivant;

    lien = &tete;

    for (int i = 0; i < destination; i++)
        lien = &(*lien)->suivant;

    noeud->suivant = *lien;
    *lien = noeud;

    return true;
}

void LinkedList::inverser()
{
    NoeudListe* precedent = nullptr;
    NoeudListe* courant = tete;

    while (courant != nullptr)
    {
        NoeudListe* suivant = courant->suivant;
        courant->suivant = precedent;
        precedent = courant;
        courant = suivant;
    }

    tete = precedent;
}

const NoeudListe* LinkedList::getTete() const
{
    return tete;
}

int LinkedList::rechercher(int valeur) const
{
    NoeudListe* courant = tete;
    int position = 0;

    while (courant != nullptr)
    {
        if (courant->valeur == valeur)
            return position;

        courant = courant->suivant;
        position++;
    }

    return -1;
}

void LinkedList::afficher() const
{
    NoeudListe* courant = tete;

    std::cout << "HEAD -> ";

    while (courant != nullptr)
    {
        std::cout << courant->valeur << " -> ";
        courant = courant->suivant;
    }

    std::cout << "NULL\n";
}

void LinkedList::vider()
{
    while (tete != nullptr)
    {
        NoeudListe* temporaire = tete;
        tete = tete->suivant;

        delete temporaire;
    }

    taille = 0;
}
