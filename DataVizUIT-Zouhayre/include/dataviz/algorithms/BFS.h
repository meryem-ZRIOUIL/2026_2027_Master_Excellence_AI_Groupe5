#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/Graph.h"

#include <optional>

class BFS : public Algorithme {
private:
    const Graph* graphe;
    std::optional<int> source;

public:
    explicit BFS(
        const Graph* graphe,
        std::optional<int> source = std::nullopt
    );

    void executer() override;
};