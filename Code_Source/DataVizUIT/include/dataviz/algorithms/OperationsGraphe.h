#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/Graph.h"

#include <map>
#include <vector>

struct Voisin;

class OperationGraphe : public Algorithme
{
protected:
    const Graph& graphe;
    int depart;

    Instantane capturer(const Traceur& t) override;

    std::vector<int> sommets() const;               // sorted ids
    std::vector<Voisin> voisins(int sommet) const;

public:
    explicit OperationGraphe(const Graph& graphe, int depart = 0);
};

DECLARER_OPERATION(GrapheBFS, OperationGraphe, "algo.bfs");
DECLARER_OPERATION(GrapheDFS, OperationGraphe, "algo.dfs");
DECLARER_OPERATION(GrapheTriTopologique, OperationGraphe, "algo.topologique");

class GrapheDijkstra : public OperationGraphe
{
private:
    std::map<int, int> distancesFinales;

protected:
    const char* source() const override;
    void derouler(Traceur& t) override;

public:
    using OperationGraphe::OperationGraphe;
    std::string cleNom() const override { return "algo.dijkstra"; }
    const std::map<int, int>& getDistances() const { return distancesFinales; }
};
