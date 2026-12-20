#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/structures/Sommet.h"
#include "dataviz/structures/Arete.h"

#include <map>
#include <memory>
#include <utility>
#include <vector>

struct ResultatParcours
{
    std::vector<int> ordre;                         // vertices in visiting order
    std::vector<std::pair<int, int>> aretesArbre;   // (parent, child) edges used
};

struct ResultatDijkstra
{
    std::map<int, int> distances;                   // unreachable vertices are absent
    std::vector<std::pair<int, int>> aretesArbre;   // shortest-path tree edges
};

// Directed weighted graph. A vertex owns nothing; the graph owns every
// vertex and edge. An undirected link is modelled as two opposite edges.
class Graph : public StructureDonnees
{
private:
    std::vector<std::unique_ptr<Sommet>> sommets;
    std::vector<std::unique_ptr<Arete>> aretes;

public:
    bool ajouterSommet(int id, float x = 0.f, float y = 0.f);
    bool supprimerSommet(int id);

    bool ajouterArete(int source, int destination, int poids);
    bool supprimerArete(int source, int destination);

    bool contientSommet(int id) const;
    bool contientArete(int source, int destination) const;

    Sommet* rechercherSommet(int id);
    const Sommet* rechercherSommet(int id) const;

    bool deplacerSommet(int id, float x, float y);

    const std::vector<std::unique_ptr<Sommet>>& getSommets() const;
    const std::vector<std::unique_ptr<Arete>>& getAretes() const;
    int getNombreAretes() const;

    // Outgoing neighbours as (destination, weight), sorted by destination.
    std::vector<std::pair<int, int>> obtenirVoisins(int id) const;

    ResultatParcours BFS(int depart) const;
    ResultatParcours DFS(int depart) const;
    ResultatDijkstra Dijkstra(int depart) const;

    void afficher() const;
    void vider() override;
};
