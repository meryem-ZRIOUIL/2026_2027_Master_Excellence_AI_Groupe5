
#include "dataviz/structures/Array.h"
#include <iostream>
#include <cassert>

int main() {
    std::cout << "===== TEST ARRAY =====\n";

    Array tableau;

    // TEST 1 : Insertion
    tableau.inserer(0, 10);
    tableau.inserer(1, 20);
    tableau.inserer(2, 30);
    tableau.inserer(1, 15);

    assert(tableau.getTaille() == 4);

    std::cout << "Insertion : OK\n";

    // TEST 2 : Affichage
    std::cout << "Elements : ";

    for (int valeur : tableau.getElements()) {
        std::cout << valeur << " ";
    }

    std::cout << "\n";

    // TEST 3 : Recherche
    assert(tableau.rechercher(20) == 2);
    assert(tableau.rechercher(99) == -1);

    std::cout << "Recherche : OK\n";

    // TEST 4 : Acces
    assert(tableau.obtenir(0) == 10);
    assert(tableau.obtenir(2) == 20);

    std::cout << "Acces aux elements : OK\n";

    // TEST 5 : Echange
    tableau.echanger(0, 3);

    assert(tableau.obtenir(0) == 30);
    assert(tableau.obtenir(3) == 10);

    std::cout << "Echange : OK\n";

    // TEST 6 : Suppression
    tableau.supprimer(1);

    assert(tableau.getTaille() == 3);
    assert(tableau.obtenir(1) == 20);

    std::cout << "Suppression : OK\n";

    // TEST 7 : Vider
    tableau.vider();

    assert(tableau.estVide());
    assert(tableau.getTaille() == 0);

    std::cout << "Vider : OK\n";

    std::cout << "\nTEST ARRAY : REUSSI\n";

    return 0;
}
