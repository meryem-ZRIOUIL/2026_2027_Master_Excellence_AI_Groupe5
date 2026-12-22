#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/application/TypeStructure.h"
#include "dataviz/structures/StructureDonnees.h"

#include <memory>
#include <string>
#include <vector>

enum class IdAlgorithme
{
    // Array: sorting
    TriBulles,
    TriSelection,
    TriInsertion,
    TriFusion,
    TriRapide,
    // Array / LinkedList: searching
    RechercheLineaire,
    RechercheDichotomique,
    // LinkedList
    ListeMilieu,
    ListeInverser,
    // BinarySearchTree
    ArbrePrefixe,
    ArbreInfixe,
    ArbreSuffixe,
    ArbreLargeur,
    ArbreMinimum,
    ArbreMaximum,
    ArbreHauteur,
    // Graph
    GrapheBFS,
    GrapheDFS,
    GrapheDijkstra,
    GrapheTopologique
};

struct ResultatAlgorithme
{
    bool ok = false;
    Message erreur;                         // set when ok is false
    std::string cleNom;                     // translation key of the algorithm name
    std::vector<EtapeAnimation> etapes;
};

// Picks the algorithm that matches the active structure, runs it and hands
// back its animation steps.
class GestionnaireAlgorithmes
{
private:
    std::unique_ptr<Algorithme> algorithmeCourant;

public:
    static TypeStructure structureAttendue(IdAlgorithme id);
    static bool aBesoinParametre(IdAlgorithme id);     // start vertex or searched value

    // `parametre` is the searched value or the start vertex.
    ResultatAlgorithme executer(IdAlgorithme id, StructureDonnees& structure, int parametre = 0);
};
