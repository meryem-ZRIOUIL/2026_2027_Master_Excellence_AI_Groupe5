#include "dataviz/structures/BinarySearchTree.h"

#include <iostream>

BinarySearchTree::BinarySearchTree()
{
    racine = nullptr;
    taille = 0;
}

BinarySearchTree::~BinarySearchTree()
{
    vider();
}

NoeudArbre* BinarySearchTree::insererRecursif(
    NoeudArbre* noeud, int valeur)
{
    if (noeud == nullptr)
    {
        taille++;
        return new NoeudArbre(valeur);
    }

    if (valeur < noeud->valeur)
        noeud->gauche = insererRecursif(noeud->gauche, valeur);

    else if (valeur > noeud->valeur)
        noeud->droite = insererRecursif(noeud->droite, valeur);

    return noeud;
}

bool BinarySearchTree::inserer(int valeur)
{
    if (rechercher(valeur))
        return false;

    racine = insererRecursif(racine, valeur);
    return true;
}

bool BinarySearchTree::rechercherRecursif(
    NoeudArbre* noeud, int valeur) const
{
    if (noeud == nullptr)
        return false;

    if (valeur == noeud->valeur)
        return true;

    if (valeur < noeud->valeur)
        return rechercherRecursif(noeud->gauche, valeur);

    return rechercherRecursif(noeud->droite, valeur);
}

bool BinarySearchTree::rechercher(int valeur) const
{
    return rechercherRecursif(racine, valeur);
}

NoeudArbre* BinarySearchTree::trouverMinimum(NoeudArbre* noeud) const
{
    while (noeud != nullptr && noeud->gauche != nullptr)
        noeud = noeud->gauche;

    return noeud;
}

NoeudArbre* BinarySearchTree::supprimerRecursif(
    NoeudArbre* noeud, int valeur)
{
    if (noeud == nullptr)
        return nullptr;

    if (valeur < noeud->valeur)
    {
        noeud->gauche = supprimerRecursif(noeud->gauche, valeur);
    }
    else if (valeur > noeud->valeur)
    {
        noeud->droite = supprimerRecursif(noeud->droite, valeur);
    }
    else
    {
        if (noeud->gauche == nullptr)
        {
            NoeudArbre* temporaire = noeud->droite;
            delete noeud;
            taille--;
            return temporaire;
        }

        if (noeud->droite == nullptr)
        {
            NoeudArbre* temporaire = noeud->gauche;
            delete noeud;
            taille--;
            return temporaire;
        }

        NoeudArbre* successeur = trouverMinimum(noeud->droite);
        noeud->valeur = successeur->valeur;

        noeud->droite = supprimerRecursif(
            noeud->droite, successeur->valeur);
    }

    return noeud;
}

bool BinarySearchTree::supprimer(int valeur)
{
    if (!rechercher(valeur))
        return false;

    racine = supprimerRecursif(racine, valeur);
    return true;
}

void BinarySearchTree::afficherInfixeRecursif(
    NoeudArbre* noeud) const
{
    if (noeud == nullptr)
        return;

    afficherInfixeRecursif(noeud->gauche);
    std::cout << noeud->valeur << " ";
    afficherInfixeRecursif(noeud->droite);
}

void BinarySearchTree::afficherInfixe() const
{
    afficherInfixeRecursif(racine);
    std::cout << std::endl;
}

void BinarySearchTree::afficherRecursif(
    NoeudArbre* noeud, int niveau) const
{
    if (noeud == nullptr)
        return;

    afficherRecursif(noeud->droite, niveau + 1);

    for (int i = 0; i < niveau; i++)
        std::cout << "    ";

    std::cout << noeud->valeur << std::endl;

    afficherRecursif(noeud->gauche, niveau + 1);
}

void BinarySearchTree::afficher() const
{
    if (racine == nullptr)
    {
        std::cout << "Arbre vide." << std::endl;
        return;
    }

    afficherRecursif(racine, 0);
}

void BinarySearchTree::viderRecursif(NoeudArbre* noeud)
{
    if (noeud == nullptr)
        return;

    viderRecursif(noeud->gauche);
    viderRecursif(noeud->droite);

    delete noeud;
}

void BinarySearchTree::vider()
{
    viderRecursif(racine);
    racine = nullptr;
    taille = 0;
}

const NoeudArbre* BinarySearchTree::getRacine() const
{
    return racine;
}

std::vector<int> BinarySearchTree::cheminRecherche(int valeur) const
{
    std::vector<int> chemin;
    const NoeudArbre* courant = racine;

    while (courant != nullptr)
    {
        chemin.push_back(courant->valeur);

        if (valeur == courant->valeur)
            break;

        courant = valeur < courant->valeur ? courant->gauche : courant->droite;
    }

    return chemin;
}

void BinarySearchTree::parcoursInfixeRecursif(
    const NoeudArbre* noeud, std::vector<int>& resultat) const
{
    if (noeud == nullptr)
        return;

    parcoursInfixeRecursif(noeud->gauche, resultat);
    resultat.push_back(noeud->valeur);
    parcoursInfixeRecursif(noeud->droite, resultat);
}

std::vector<int> BinarySearchTree::parcoursInfixe() const
{
    std::vector<int> resultat;
    parcoursInfixeRecursif(racine, resultat);
    return resultat;
}


void BinarySearchTree::parcoursPrefixeRecursif(
    const NoeudArbre* noeud, std::vector<int>& resultat) const
{
    if (noeud == nullptr)
        return;

    resultat.push_back(noeud->valeur);
    parcoursPrefixeRecursif(noeud->gauche, resultat);
    parcoursPrefixeRecursif(noeud->droite, resultat);
}

std::vector<int> BinarySearchTree::parcoursPrefixe() const
{
    std::vector<int> resultat;
    parcoursPrefixeRecursif(racine, resultat);
    return resultat;
}

void BinarySearchTree::parcoursPostfixeRecursif(
    const NoeudArbre* noeud, std::vector<int>& resultat) const
{
    if (noeud == nullptr)
        return;

    parcoursPostfixeRecursif(noeud->gauche, resultat);
    parcoursPostfixeRecursif(noeud->droite, resultat);
    resultat.push_back(noeud->valeur);
}

std::vector<int> BinarySearchTree::parcoursPostfixe() const
{
    std::vector<int> resultat;
    parcoursPostfixeRecursif(racine, resultat);
    return resultat;
}
