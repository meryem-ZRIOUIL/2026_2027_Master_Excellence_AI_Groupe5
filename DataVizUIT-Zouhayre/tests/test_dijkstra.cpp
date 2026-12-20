
#include <iostream>
#include <vector>
#include <cassert>
#include <stdexcept>
#include <unordered_map>
#include <string>

#include "dataviz/algorithms/Dijkstra.h"

int main() {

    std::cout << "===== TEST DIJKSTRA =====\n";

    // 1. Creation du graphe
    Graph graphe;

    graphe.ajouterSommet(1, "A");
    graphe.ajouterSommet(2, "B");
    graphe.ajouterSommet(3, "C");
    graphe.ajouterSommet(4, "D");
    graphe.ajouterSommet(5, "E");

    // 2. Ajout des aretes ponderees
    graphe.ajouterArete(1, 2, 4);
    graphe.ajouterArete(1, 3, 2);
    graphe.ajouterArete(3, 2, 1);
    graphe.ajouterArete(2, 4, 5);
    graphe.ajouterArete(3, 4, 8);
    graphe.ajouterArete(4, 5, 2);
    graphe.ajouterArete(3, 5, 10);

    // 3. Execution depuis A
    Dijkstra dijkstra(&graphe, 1);
    dijkstra.executer();

    const auto& etapes = dijkstra.obtenirEtapes();

    // 4. Recuperer les distances finales
    std::unordered_map<int, float> distances;

    std::vector<int> ordreVisite;

    for (const auto& etape : etapes) {

        if (etape.getType() == TypeEtape::VISITER) {
            ordreVisite.push_back(etape.getElementId());
        }

        if (etape.getType() == TypeEtape::COMPARER) {

            const std::string& description =
                etape.getDescription();

            std::size_t position =
                description.find(" = ");

            assert(position != std::string::npos);

            float distance = std::stof(
                description.substr(position + 3)
            );

            distances[etape.getElementId()] = distance;
        }
    }

    // 5. Verification de l'ordre de visite
    std::vector<int> ordreAttendu = {
        1, 3, 2, 4, 5
    };

    assert(ordreVisite == ordreAttendu);

    // 6. Verification des distances minimales
    assert(distances.at(2) == 3.0f);
    assert(distances.at(3) == 2.0f);
    assert(distances.at(4) == 8.0f);
    assert(distances.at(5) == 10.0f);

    std::cout << "\nDistances minimales :\n";

    std::cout << "A : 0\n";
    std::cout << "B : " << distances.at(2) << "\n";
    std::cout << "C : " << distances.at(3) << "\n";
    std::cout << "D : " << distances.at(4) << "\n";
    std::cout << "E : " << distances.at(5) << "\n";

    std::cout << "\nOrdre de visite : ";

    for (int id : ordreVisite) {
        std::cout << id << " ";
    }

    std::cout << "\n";

    // 7. Test source inexistante
    bool exceptionLevee = false;

    try {
        Dijkstra mauvaisTest(&graphe, 99);
        mauvaisTest.executer();
    }
    catch (const std::invalid_argument&) {
        exceptionLevee = true;
    }

    assert(exceptionLevee);

    std::cout << "Source inexistante : OK\n";

    // 8. Test graphe null
    exceptionLevee = false;

    try {
        Dijkstra mauvaisGraphe(nullptr, 1);
        mauvaisGraphe.executer();
    }
    catch (const std::invalid_argument&) {
        exceptionLevee = true;
    }

    assert(exceptionLevee);

    std::cout << "Graphe null : OK\n";

    std::cout << "\nTEST DIJKSTRA : REUSSI\n";

    return 0;
}
