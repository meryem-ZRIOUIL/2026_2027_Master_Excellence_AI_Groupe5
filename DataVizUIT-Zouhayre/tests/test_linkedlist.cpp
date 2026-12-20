
#include <iostream>
#include <cassert>

#include "dataviz/structures/LinkedList.h"

int main() {
    LinkedList liste;

    liste.insererDebut(10);
    liste.insererDebut(5);
    liste.insererFin(20);

    assert(liste.getTaille() == 3);

    auto elements = liste.parcours();

    assert((elements == std::vector<int>{5, 10, 20}));

    assert(liste.rechercher(10));
    assert(!liste.rechercher(99));

    liste.supprimer(10);
    assert((liste.parcours() == std::vector<int>{5, 20}));

    liste.supprimer(5);
    assert((liste.parcours() == std::vector<int>{20}));

    liste.supprimer(20);
    assert(liste.estVide());

    liste.insererFin(30);
    liste.vider();
    assert(liste.estVide());

    std::cout << "Tous les tests LinkedList sont reussis !" << std::endl;

    return 0;
}
