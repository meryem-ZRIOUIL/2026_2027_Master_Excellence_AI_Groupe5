#include "dataviz/algorithms/BFS.h"

#include <queue>
#include <string>
#include <unordered_set>

BFS::BFS(const Graph* graphe, std::optional<int> source)
    : graphe(graphe), source(source) {
}

void BFS::executer() {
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

    std::queue<int> file;
    std::unordered_set<int> decouverts;

    // Marquer des l'entree dans la file pour eviter les doublons.
    decouverts.insert(depart);
    file.push(depart);

    while (!file.empty()) {
        const int courant = file.front();
        file.pop();

        etapes.emplace_back(
            TypeEtape::VISITER,
            courant,
            "Visite du sommet " + std::to_string(courant)
        );

        for (const Sommet* voisin : graphe->obtenirVoisins(courant)) {
            const int idVoisin = voisin->getId();

            if (decouverts.insert(idVoisin).second) {
                file.push(idVoisin);
            }
        }
    }
}