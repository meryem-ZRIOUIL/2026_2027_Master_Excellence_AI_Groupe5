#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/StructureDonnees.h"

#include <memory>
#include <string>
#include <vector>

enum class IdAlgorithme
{
    // Array
    TableauInserer,         // a = position, b = value
    TableauSupprimer,       // a = position
    TableauLire,            // a = position
    TriBulles,
    TriSelection,
    TriInsertion,
    TriFusion,
    TriRapide,
    RechercheLineaire,      // a = value (array or list)
    RechercheDichotomique,  // a = value
    // LinkedList
    ListeInserer,           // a = position, b = value
    ListeInsererQueue,      // b = value
    ListeSupprimer,         // a = position
    ListeMilieu,
    ListeInverser,
    // Stack
    PileEmpiler,            // a = value
    PileDepiler,
    PileSommet,
    // Queue
    FileEnfiler,            // a = value
    FileDefiler,
    FilePremier,
    // BinarySearchTree
    ArbreInserer,           // a = value
    ArbreSupprimer,         // a = value
    ArbreRechercher,        // a = value
    ArbrePrefixe,
    ArbreInfixe,
    ArbreSuffixe,
    ArbreLargeur,
    ArbreMinimum,
    ArbreMaximum,
    ArbreHauteur,
    // Graph
    GrapheBFS,              // a = start vertex
    GrapheDFS,
    GrapheDijkstra,
    GrapheTopologique
};

struct ResultatAlgorithme
{
    bool ok = false;
    Message erreur;                         // set when ok is false
    std::string cleNom;                     // translation key of the name
    CodeSource code;                        // listing shown to the student
    std::vector<EtapeAnimation> etapes;
};

// Picks the operation that matches the active structure, runs it on the real
// data and hands back its listing and its steps.
class GestionnaireAlgorithmes
{
private:
    std::unique_ptr<Algorithme> algorithmeCourant;

    static std::unique_ptr<Algorithme> creer(IdAlgorithme id, StructureDonnees& structure, int a, int b);

public:
    // True when the user must give a value or a start vertex.
    static bool aBesoinParametre(IdAlgorithme id);

    ResultatAlgorithme executer(IdAlgorithme id, StructureDonnees& structure, int a = 0, int b = 0);

    const Algorithme* getCourant() const;
};
