#pragma once

#include "dataviz/application/TypeStructure.h"

#include <climits>
#include <vector>

class StructureDonnees;

// Value of an empty slot (used while elements are being shifted).
inline constexpr int CASE_VIDE = INT_MIN;

struct NoeudVue
{
    int valeur;
    int gauche = -1;    // index in Instantane::noeuds, -1 if none
    int droite = -1;
};

struct SommetVue
{
    int id;
    float x;
    float y;
};

struct AreteVue
{
    int source;
    int destination;
    int poids;
};

// A copy of what a structure looks like at one moment. The visualizer
// draws snapshots, so an animation can show states that no longer exist
// in the real structure.
struct Instantane
{
    TypeStructure type = TypeStructure::Array;

    // Array, LinkedList (head first), Stack (bottom first), Queue (front first)
    std::vector<int> valeurs;

    // BinarySearchTree, index 0 is the root
    std::vector<NoeudVue> noeuds;

    // Graph
    std::vector<SommetVue> sommets;
    std::vector<AreteVue> aretes;

    static Instantane depuis(TypeStructure type, const StructureDonnees& structure);
    static Instantane lineaire(TypeStructure type, std::vector<int> valeurs);

    bool estVide() const;
    int taille() const;
    int indiceNoeud(int valeur) const;   // BST: node holding `valeur`, or -1
    const SommetVue* sommet(int id) const;
};
