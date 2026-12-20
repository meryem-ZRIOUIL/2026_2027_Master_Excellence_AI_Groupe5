
#include <iostream>
#include <cassert>
#include <cmath>
#include <limits>
#include <vector>

#include "dataviz/structures/Graph.h"

void verifier(bool condition, const std::string& message) {
    if (condition) {
        std::cout << "[PASS] " << message << '\n';
    } else {
        std::cerr << "[FAIL] " << message << '\n';
        std::abort();
    }
}

int main() {
    Graph graph;

    std::cout << "\n===== TEST 1 : SOMMETS =====\n";

    verifier(graph.estVide(), "Graph initialement vide");

    verifier(graph.ajouterSommet(1, "A"), "Ajout sommet A");
    verifier(graph.ajouterSommet(2, "B"), "Ajout sommet B");
    verifier(graph.ajouterSommet(3, "C"), "Ajout sommet C");

    verifier(!graph.ajouterSommet(1, "A2"), "Refus ID duplique");
    verifier(graph.getTaille() == 3, "Nombre de sommets = 3");

    std::cout << "\n===== TEST 2 : RECHERCHE =====\n";

    verifier(graph.rechercherSommet(2) != nullptr, "Recherche sommet B");
    verifier(graph.rechercherSommet(99) == nullptr, "Sommet inexistant");

    std::cout << "\n===== TEST 3 : ARETES =====\n";

    verifier(graph.ajouterArete(1, 2, 5.0f), "Ajout A -> B");
    verifier(graph.ajouterArete(1, 3, 2.0f), "Ajout A -> C");
    verifier(graph.ajouterArete(2, 1, 3.0f), "Ajout B -> A");

    verifier(!graph.ajouterArete(1, 2), "Refus arete dupliquee");
    verifier(!graph.ajouterArete(1, 99), "Refus sommet inexistant");
    verifier(!graph.ajouterArete(1, 3, -2.0f), "Refus poids negatif");

    verifier(
        !graph.ajouterArete(1, 3, std::numeric_limits<float>::infinity()),
        "Refus poids Infinity"
    );

    verifier(
        !graph.ajouterArete(1, 3, std::numeric_limits<float>::quiet_NaN()),
        "Refus poids NaN"
    );

    verifier(graph.ajouterArete(3, 2, 0.0f), "Acceptation poids zero");

    verifier(graph.getNombreAretes() == 4, "Nombre d'aretes = 4");

    std::cout << "\n===== TEST 4 : ORIENTATION =====\n";

    verifier(
        graph.rechercherSommet(1) != nullptr &&
        graph.rechercherSommet(2) != nullptr,
        "Sommets A et B existent"
    );

    auto voisinsA = graph.obtenirVoisins(1);
    auto voisinsB = graph.obtenirVoisins(2);

    verifier(voisinsA.size() == 2, "A possede deux voisins");
    verifier(voisinsB.size() == 1, "B possede un voisin");

    verifier(
        voisinsB[0]->getId() == 1,
        "B -> A est distinct de A -> B"
    );

    verifier(
        graph.obtenirVoisins(99).empty(),
        "Voisins d'un sommet inexistant"
    );

    std::cout << "\n===== TEST 5 : SUPPRESSION ARETE =====\n";

    verifier(graph.supprimerArete(1, 2), "Suppression A -> B");
    verifier(!graph.supprimerArete(1, 2), "Refus suppression repetee");
    verifier(graph.getNombreAretes() == 3, "Nombre d'aretes apres suppression");

    std::cout << "\n===== TEST 6 : SUPPRESSION SOMMET =====\n";

    verifier(graph.supprimerSommet(3), "Suppression sommet C");
    verifier(graph.rechercherSommet(3) == nullptr, "C n'existe plus");

    verifier(
        graph.getNombreAretes() == 1,
        "Suppression des aretes entrantes et sortantes de C"
    );

    verifier(graph.getTaille() == 2, "Nombre de sommets = 2");

    std::cout << "\n===== TEST 7 : SUPPRESSION INEXISTANTE =====\n";

    verifier(!graph.supprimerSommet(99), "Refus sommet inexistant");
    verifier(!graph.supprimerArete(1, 99), "Refus arete inexistante");

    std::cout << "\n===== TEST 8 : VIDER =====\n";

    graph.vider();

    verifier(graph.estVide(), "Graph vide apres vider");
    verifier(graph.getTaille() == 0, "Taille = 0");
    verifier(graph.getNombreAretes() == 0, "Nombre d'aretes = 0");

    std::cout << "\n===== RESULTAT FINAL =====\n";
    std::cout << "Tous les tests sont passes.\n";

    return 0;
}
