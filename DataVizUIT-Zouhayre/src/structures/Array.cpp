
#include "dataviz/structures/Array.h"

#include <algorithm>
#include <stdexcept>

void Array::inserer(int position, int valeur) {
    if (position < 0 || position > taille) {
        throw std::out_of_range("Position invalide pour insertion.");
    }

    elements.insert(elements.begin() + position, valeur);
    ++taille;
}

void Array::supprimer(int position) {
    if (position < 0 || position >= taille) {
        throw std::out_of_range("Position invalide pour suppression.");
    }

    elements.erase(elements.begin() + position);
    --taille;
}

int Array::obtenir(int position) const {
    if (position < 0 || position >= taille) {
        throw std::out_of_range("Position invalide pour acceder a l'element.");
    }

    return elements[position];
}

int Array::rechercher(int valeur) const {
    auto it = std::find(elements.begin(), elements.end(), valeur);

    if (it == elements.end()) {
        return -1;
    }

    return static_cast<int>(it - elements.begin());
}

void Array::echanger(int i, int j) {
    if (i < 0 || i >= taille || j < 0 || j >= taille) {
        throw std::out_of_range("Position invalide pour echange.");
    }

    std::swap(elements[i], elements[j]);
}

void Array::vider() {
    elements.clear();
    taille = 0;
}

const std::vector<int>& Array::getElements() const {
    return elements;
}
