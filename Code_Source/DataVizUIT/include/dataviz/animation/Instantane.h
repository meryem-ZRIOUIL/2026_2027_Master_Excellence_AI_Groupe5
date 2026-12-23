#pragma once

#include "dataviz/application/TypeStructure.h"
#include "dataviz/visualization/Surbrillance.h"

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
    int cle = 0;            // identity on screen: the value, unless it was overwritten
    int profondeur = -1;    // forced depth of a node that is not linked to the tree
};

// List node with its real pointer, so links can be shown while they change.
struct NoeudListeVue
{
    int cle;
    int valeur;
    int suivant = -1;       // key of the next node, -1 for nullptr
    float place = 0.f;      // position in the row; new nodes sit between two places
    bool nouveau = false;   // created by the operation: drawn under the row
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

    // LinkedList while an operation is traced. `valeurs` is empty then.
    bool chainee = false;
    std::vector<NoeudListeVue> chaine;
    int tete = -1;
    int places = 0;         // number of places in the row

    // BinarySearchTree
    std::vector<NoeudVue> noeuds;
    int racine = 0;         // index of the root, -1 when nothing is linked

    // Graph
    std::vector<SommetVue> sommets;
    std::vector<AreteVue> aretes;

    static Instantane depuis(TypeStructure type, const StructureDonnees& structure);
    static Instantane lineaire(TypeStructure type, std::vector<int> valeurs);

    bool estVide() const;
    int taille() const;
    int indiceNoeud(int valeur) const;   // BST: node holding `valeur`, or -1
    const SommetVue* sommet(int id) const;

    // Keys in reading order: from the head for a list, by value for a tree.
    std::vector<int> clesOrdonnees() const;
};

bool operator==(const Instantane& a, const Instantane& b);

// Moves highlights from the keys of a traced picture to those of a live one
// showing the same content.
Surbrillance traduireCles(const Surbrillance& surbrillance, const Instantane& trace, const Instantane& vivant);
