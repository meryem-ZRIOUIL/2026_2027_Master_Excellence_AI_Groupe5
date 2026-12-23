#pragma once

#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

enum class EtatVisuel
{
    Normal,
    Actif,      // just inserted / current element
    Trouve,     // found / visited / in its final place
    Compare,    // being compared
    Supprime,   // about to be removed
    Attenue     // outside the range currently looked at
};

// What the visualizer should emphasise.
// Keys are indices for Array / LinkedList / Stack / Queue, values for the
// BST and vertex ids for the Graph.
struct Surbrillance
{
    std::map<int, EtatVisuel> elements;
    std::set<std::pair<int, int>> aretes;       // graph edges (source, destination)
    std::map<int, std::string> etiquettes;      // small badges (order, distance, pointer names)

    std::map<int, std::vector<std::string>> pointeurs;     // variables designating an element

    EtatVisuel etat(int cle) const
    {
        auto it = elements.find(cle);
        return it == elements.end() ? EtatVisuel::Normal : it->second;
    }

    void effacer()
    {
        elements.clear();
        aretes.clear();
        etiquettes.clear();
        pointeurs.clear();
    }
};
