#pragma once

#include <map>
#include <set>
#include <string>
#include <utility>

enum class EtatVisuel
{
    Normal,
    Actif,      // just inserted / current element
    Trouve,     // found / visited
    Compare,    // compared during a search
    Supprime    // about to be removed
};

// What the visualizer should emphasise after the last operation.
// Keys are indices for Array / LinkedList / Stack / Queue, values for the
// BST and vertex ids for the Graph.
struct Surbrillance
{
    std::map<int, EtatVisuel> elements;
    std::set<std::pair<int, int>> aretes;       // graph edges (source, destination)
    std::map<int, std::string> etiquettes;      // small badges (order, distance)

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
    }
};
