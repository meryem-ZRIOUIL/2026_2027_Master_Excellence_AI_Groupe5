
#include <iostream>
#include <vector>
#include <cassert>

#include "dataviz/algorithms/DFS.h"

int main() {

    std::cout << "===== TEST DFS =====\n";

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

    // 4. Execution de DFS
    DFS dfs(&graphe);
    dfs.executer();

    // 5. Recuperation des etapes
    const auto& etapes = dfs.obtenirEtapes();

    // 6. Recuperation de l'ordre de visite
    std::vector<int> resultatObtenu;

    for (const auto& etape : etapes) {
        resultatObtenu.push_back(etape.getElementId());
    }

    // 7. Resultat attendu
    std::vector<int> resultatAttendu = {
        1, 2, 4, 5, 3, 6, 7
    };

    assert(resultatObtenu == resultatAttendu);

    std::cout << "Ordre DFS : ";

    for (int id : resultatObtenu) {
        std::cout << id << " ";
    }

    std::cout << "\n";
    std::cout << "TEST DFS : REUSSI\n";

    return 0;
}
