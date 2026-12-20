
#include "dataviz/algorithms/BubbleSort.h"

#include <iostream>
#include <cassert>

int main() {
    std::cout << "===== TEST BUBBLE SORT =====\n\n";

    Array tableau;

    // TEST 1 : Insertion des elements
    tableau.inserer(0, 5);
    tableau.inserer(1, 2);
    tableau.inserer(2, 8);
    tableau.inserer(3, 1);
    tableau.inserer(4, 4);

    std::cout << "Tableau initial : ";

    for (int valeur : tableau.getElements()) {
        std::cout << valeur << " ";
    }

    std::cout << "\n";

    // TEST 2 : Execution de BubbleSort
    BubbleSort tri(&tableau);
    tri.executer();

    std::cout << "Tableau trie : ";

    for (int valeur : tableau.getElements()) {
        std::cout << valeur << " ";
    }

    std::cout << "\n";

    // TEST 3 : Verification du resultat
    int resultatAttendu[] = {1, 2, 4, 5, 8};

    for (int i = 0; i < 5; ++i) {
        assert(tableau.obtenir(i) == resultatAttendu[i]);
    }

    std::cout << "Tri croissant : OK\n";

    // TEST 4 : Verification des etapes d'animation
    const auto& etapes = tri.obtenirEtapes();

    int comparaisons = 0;
    int echanges = 0;

    for (const auto& etape : etapes) {
        if (etape.getType() == TypeEtape::COMPARER) {
            ++comparaisons;
        }

        if (etape.getType() == TypeEtape::ECHANGER) {
            ++echanges;
        }
    }

    assert(comparaisons > 0);
    assert(echanges > 0);

    std::cout << "Etapes de comparaison : " << comparaisons << "\n";
    std::cout << "Etapes d'echange : " << echanges << "\n";

    std::cout << "Enregistrement des etapes : OK\n";

    std::cout << "\nTEST BUBBLE SORT : REUSSI\n";

    return 0;
}
