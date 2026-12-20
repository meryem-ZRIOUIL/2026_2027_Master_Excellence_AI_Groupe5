
#include "dataviz/algorithms/GestionnaireAlgorithmes.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/Array.h"

#include <iostream>
#include <cassert>
#include <stdexcept>

int main() {
    std::cout << "===== TEST GESTIONNAIRE =====\n\n";

    GestionnaireAlgorithmes gestionnaire;

    // Creation du Graph
    Graph graphe;
    graphe.ajouterSommet(1, "A");
    graphe.ajouterSommet(2, "B");
    graphe.ajouterSommet(3, "C");

    graphe.ajouterArete(1, 2, 3);
    graphe.ajouterArete(1, 3, 2);
    graphe.ajouterArete(2, 3, 4);

    // TEST 1 : BFS
    gestionnaire.executer("BFS", graphe);
    assert(!gestionnaire.obtenirEtapes().empty());
    std::cout << "Execution BFS : OK\n";

    // TEST 2 : DFS
    gestionnaire.executer("DFS", graphe);
    assert(!gestionnaire.obtenirEtapes().empty());
    std::cout << "Execution DFS : OK\n";

    // TEST 3 : Dijkstra
    gestionnaire.executer("Dijkstra", graphe);
    assert(!gestionnaire.obtenirEtapes().empty());
    std::cout << "Execution Dijkstra : OK\n";

    // Creation du tableau
    Array tableau;
    tableau.inserer(0, 5);
    tableau.inserer(1, 2);
    tableau.inserer(2, 8);
    tableau.inserer(3, 1);

    // TEST 4 : BubbleSort
    gestionnaire.executer("BubbleSort", tableau);

    assert(tableau.obtenir(0) == 1);
    assert(tableau.obtenir(1) == 2);
    assert(tableau.obtenir(2) == 5);
    assert(tableau.obtenir(3) == 8);

    assert(!gestionnaire.obtenirEtapes().empty());

    std::cout << "Execution BubbleSort : OK\n";

    // TEST 5 : Mauvaise structure
    bool erreurStructure = false;

    try {
        gestionnaire.executer("BFS", tableau);
    }
    catch (const std::invalid_argument&) {
        erreurStructure = true;
    }

    assert(erreurStructure);
    std::cout << "Verification du type de structure : OK\n";

    // TEST 6 : Algorithme inconnu
    bool erreurNom = false;

    try {
        gestionnaire.executer("TriInconnu", tableau);
    }
    catch (const std::invalid_argument&) {
        erreurNom = true;
    }

    assert(erreurNom);
    std::cout << "Verification du nom : OK\n";

    std::cout << "\nTEST GESTIONNAIRE : REUSSI\n";

    return 0;
}
