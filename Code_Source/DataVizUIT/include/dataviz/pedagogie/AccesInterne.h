#pragma once

#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/LinkedList.h"
#include "dataviz/structures/Queue.h"
#include "dataviz/structures/Stack.h"

// Traced operations modify the real structures, not copies. This is the only
// door to their private data.
struct AccesInterne
{
    static int& taille(StructureDonnees& structure) { return structure.taille; }
    static std::vector<int>& elements(Array& tableau) { return tableau.elements; }
    static std::vector<int>& elements(Stack& pile) { return pile.elements; }
    static std::deque<int>& elements(Queue& file) { return file.elements; }
    static NoeudListe*& tete(LinkedList& liste) { return liste.tete; }
    static NoeudArbre*& racine(BinarySearchTree& arbre) { return arbre.racine; }
};
