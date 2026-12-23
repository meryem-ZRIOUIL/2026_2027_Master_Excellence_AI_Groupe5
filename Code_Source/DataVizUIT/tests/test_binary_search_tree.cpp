#include "dataviz/structures/BinarySearchTree.h"

#include <cassert>
#include <iostream>
#include <vector>

int main()
{
    BinarySearchTree arbre;

    // Test insertion
    assert(arbre.inserer(50));
    assert(arbre.inserer(30));
    assert(arbre.inserer(70));
    assert(arbre.inserer(20));
    assert(arbre.inserer(40));
    assert(arbre.inserer(60));
    assert(arbre.inserer(80));

    // Refuser les doublons
    assert(!arbre.inserer(50));

    // Test recherche
    assert(arbre.rechercher(40));
    assert(!arbre.rechercher(100));

    // Test des parcours
    assert((arbre.parcoursInfixe() ==
        std::vector<int>{20, 30, 40, 50, 60, 70, 80}));

    assert((arbre.parcoursPrefixe() ==
        std::vector<int>{50, 30, 20, 40, 70, 60, 80}));

    assert((arbre.parcoursPostfixe() ==
        std::vector<int>{20, 40, 30, 60, 80, 70, 50}));

    // Test suppression
    assert(arbre.supprimer(20));
    assert(!arbre.rechercher(20));

    assert(arbre.supprimer(30));
    assert(!arbre.rechercher(30));

    assert(arbre.supprimer(50));
    assert(!arbre.rechercher(50));

    assert(!arbre.supprimer(100));

    // Test vider
    arbre.vider();
    assert(arbre.parcoursInfixe().empty());
    assert(arbre.parcoursPrefixe().empty());
    assert(arbre.parcoursPostfixe().empty());

    std::cout << "All BinarySearchTree tests passed!" << std::endl;

    return 0;
}
