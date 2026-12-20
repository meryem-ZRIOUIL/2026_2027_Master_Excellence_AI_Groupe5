#include "dataviz/algorithms/DFS.h"

#include <stack>
#include <string>
#include <unordered_set>

DFS::DFS(const Graph* graphe, std::optional<int> source)
    : graphe(graphe), source(source) {
}

void DFS::executer() {
    etapes.clear();

    if (!graphe || graphe->estVide()) {
        return;
    }

    const int depart = source.value_or(
        graphe->getSommets().front()->getId()
    );

    if (!graphe->rechercherSommet(depart)) {
        return;
    }

    std::stack<int> pile;
    std::unordered_set<int> visites;

    pile.push(depart);

    while (!pile.empty()) {
        const int courant = pile.top();
        pile.pop();

        // Un sommet peut avoir ete empile depuis plusieurs branches.
        // Seul son premier passage produit une visite.
        if (!visites.insert(courant).second) {
            continue;
        }

        etapes.emplace_back(
            TypeEtape::VISITER,
            courant,
            "Visite du sommet " + std::to_string(courant)
        );

        const auto voisins = graphe->obtenirVoisins(courant);

        for (auto it = voisins.rbegin(); it != voisins.rend(); ++it) {
            const int idVoisin = (*it)->getId();

            if (visites.count(idVoisin) == 0) {
                pile.push(idVoisin);
            }
        }
    }
}