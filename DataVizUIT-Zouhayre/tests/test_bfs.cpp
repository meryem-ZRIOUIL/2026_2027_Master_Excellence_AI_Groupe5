
#include <iostream>
#include <vector>
#include <cassert>

#include "dataviz/algorithms/BFS.h"

int main() {

    std::cout << "===== TEST BFS =====\n";

    // 1. Creation du graphe
    Graph graphe;

    // 2. Ajout des sommets
    graphe.ajouterSommet(1, "A");
    graphe.ajouterSommet(2, "B");
    graphe.ajouterSommet(3, "C");
    graphe.ajouterSommet(4, "D");
    graphe.ajouterSommet(5, "E");
    graphe.ajouterSommet(6, "F");
    graphe.ajouterSommet(7, "G");

    // 3. Ajout des aretes
    graphe.ajouterArete(1, 2);
    graphe.ajouterArete(1, 3);
    graphe.ajouterArete(2, 4);
    graphe.ajouterArete(2, 5);
    graphe.ajouterArete(3, 6);
    graphe.ajouterArete(3, 7);

    // 4. Execution de BFS
    BFS bfs(&graphe);
    bfs.executer();

    // 5. Recuperation des etapes
    const auto& etapes = bfs.obtenirEtapes();

    // 6. Verification du resultat
    std::vector<int> resultatAttendu = {
        1, 2, 3, 4, 5, 6, 7
    };

    std::vector<int> resultatObtenu;

    for (const auto& etape : etapes) {
        resultatObtenu.push_back(etape.getElementId());
    }

    assert(resultatObtenu == resultatAttendu);

    std::cout << "Ordre BFS : ";

    for (int id : resultatObtenu) {
        std::cout << id << " ";
    }

    std::cout << "\n";
    std::cout << "TEST BFS : REUSSI\n";

    return 0;
}
