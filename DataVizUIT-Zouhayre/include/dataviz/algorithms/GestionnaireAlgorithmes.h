#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/algorithms/BFS.h"
#include "dataviz/algorithms/DFS.h"
#include "dataviz/algorithms/Dijkstra.h"

#include <memory>
#include <string>
#include <vector>

class StructureDonnees;
class BinarySearchTree;

enum class TypeParcoursGraphe {
    Largeur,
    Profondeur,
    Dijkstra
};

class GestionnaireAlgorithmes {
private:
    std::unique_ptr<Algorithme> algorithmeCourant;

public:
    GestionnaireAlgorithmes() = default;
    ~GestionnaireAlgorithmes() = default;

    void executer(
        const std::string& nom,
        StructureDonnees& structure
    );

    void executerRecherche(
        const BinarySearchTree& arbre,
        int valeur
    );

    void executerParcours(
        const Graph& graphe,
        int depart,
        TypeParcoursGraphe type
    ) {
        switch (type) {
            case TypeParcoursGraphe::Largeur:
                algorithmeCourant = std::make_unique<BFS>(&graphe, depart);
                break;

            case TypeParcoursGraphe::Profondeur:
                algorithmeCourant = std::make_unique<DFS>(&graphe, depart);
                break;

            case TypeParcoursGraphe::Dijkstra:
                algorithmeCourant = std::make_unique<Dijkstra>(&graphe, depart);
                break;
        }

        algorithmeCourant->executer();
    }

    void executerBFS(const Graph& graphe, int depart) {
        executerParcours(graphe, depart, TypeParcoursGraphe::Largeur);
    }

    const std::vector<EtapeAnimation>& obtenirEtapes() const;

    void reinitialiser();
};