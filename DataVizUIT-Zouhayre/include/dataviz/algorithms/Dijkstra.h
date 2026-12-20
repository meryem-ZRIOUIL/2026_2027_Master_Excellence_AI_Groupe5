
#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/Graph.h"

class Dijkstra : public Algorithme {
private:
    const Graph* graphe;
    int source;

public:
    Dijkstra(const Graph* graphe, int source);

    void executer() override;
};
