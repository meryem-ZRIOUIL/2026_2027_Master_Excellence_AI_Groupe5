#include "dataviz/structures/Array.h"
#include <iostream>
#include <stdexcept>

// Insertion
void Array::inserer(int position, int valeur)
{
    if (position < 0 || position > taille)
        throw std::out_of_range("Position invalide");

    elements.insert(elements.begin() + position, valeur);
    taille++;
}

// Suppression
bool Array::supprimer(int position)
{
    if (position < 0 || position >= taille)
        return false;

    elements.erase(elements.begin() + position);
    taille--;

    return true;
}

// Obtenir un element
int Array::obtenir(int position) const
{
    if (position < 0 || position >= taille)
        throw std::out_of_range("Position invalide");

    return elements[position];
}

// Recherche
int Array::rechercher(int valeur) const
{
    for (int i = 0; i < taille; i++)
    {
        if (elements[i] == valeur)
            return i;
    }

    return -1;
}

// Echange de deux elements
void Array::echanger(int i, int j)
{
    if (i < 0 || i >= taille || j < 0 || j >= taille)
        throw std::out_of_range("Indice invalide");

    std::swap(elements[i], elements[j]);
}

// Deplacement d'un element vers un autre indice
bool Array::deplacer(int origine, int destination)
{
    if (origine < 0 || origine >= taille || destination < 0 || destination >= taille)
        return false;

    const int valeur = elements[origine];
    elements.erase(elements.begin() + origine);
    elements.insert(elements.begin() + destination, valeur);

    return true;
}

// Vider le tableau
void Array::vider()
{
    elements.clear();
    taille = 0;
}

const std::vector<int>& Array::getElements() const
{
    return elements;
}

// Affichage
void Array::afficher() const
{
    std::cout << "[ ";

    for (int valeur : elements)
        std::cout << valeur << " ";

    std::cout << "]" << std::endl;
}