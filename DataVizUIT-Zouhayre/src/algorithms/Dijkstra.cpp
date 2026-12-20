#include "dataviz/algorithms/Dijkstra.h"

#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

Dijkstra::Dijkstra(const Graph* graphe, int source)
    : graphe(graphe), source(source) {
}

void Dijkstra::executer() {
    etapes.clear();

    if (!graphe) {
        throw std::invalid_argument("Le graphe ne peut pas etre nul.");
    }

    if (!graphe->rechercherSommet(source)) {
        throw std::invalid_argument("Le sommet source n'existe pas.");
    }

    const double infini = std::numeric_limits<double>::infinity();
    std::unordered_map<int, double> distances;

    for (const auto& sommet : graphe->getSommets()) {
        distances[sommet->getId()] = infini;
    }

    distances[source] = 0.0;

    using Element = std::pair<double, int>;

    std::priority_queue<
        Element,
        std::vector<Element>,
        std::greater<Element>
    > filePriorite;

    filePriorite.push({0.0, source});

    while (!filePriorite.empty()) {
        const auto [distanceActuelle, idActuel] = filePriorite.top();
        filePriorite.pop();

        // Une meilleure distance a deja ete trouvee entre-temps.
        if (distanceActuelle > distances.at(idActuel)) {
            continue;
        }

        etapes.emplace_back(
            TypeEtape::VISITER,
            idActuel,
            "Distance fixée pour le sommet " + std::to_string(idActuel),
            distanceActuelle
        );

        for (const auto& arete : graphe->getAretes()) {
            if (arete->getSource()->getId() != idActuel) {
                continue;
            }

            const int destination = arete->getDestination()->getId();
            const double candidate = distanceActuelle + arete->getPoids();

            if (candidate < distances.at(destination)) {
                distances[destination] = candidate;
                filePriorite.push({candidate, destination});

                // Le format " = " conserve la compatibilite avec test_dijkstra.cpp.
                etapes.emplace_back(
                    TypeEtape::COMPARER,
                    destination,
                    "Distance vers " + std::to_string(destination)
                        + " depuis " + std::to_string(idActuel)
                        + " = " + std::to_string(candidate),
                    candidate
                );
            }
        }
    }
}