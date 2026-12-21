#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/Graph.h"

class AlgorithmeGraphe : public Algorithme
{
protected:
    const Graph& graphe;
    Instantane base;
    int depart;

public:
    AlgorithmeGraphe(const Graph& graphe, int depart);
};

class ParcoursLargeur : public AlgorithmeGraphe
{
public:
    using AlgorithmeGraphe::AlgorithmeGraphe;
    void executer() override;
    std::string cleNom() const override { return "algo.bfs"; }
};

class ParcoursProfondeur : public AlgorithmeGraphe
{
public:
    using AlgorithmeGraphe::AlgorithmeGraphe;
    void executer() override;
    std::string cleNom() const override { return "algo.dfs"; }
};

class PlusCourtChemin : public AlgorithmeGraphe
{
public:
    using AlgorithmeGraphe::AlgorithmeGraphe;
    void executer() override;
    std::string cleNom() const override { return "algo.dijkstra"; }
};

// Kahn's algorithm. The start vertex is not used.
class TriTopologique : public AlgorithmeGraphe
{
public:
    explicit TriTopologique(const Graph& graphe);
    void executer() override;
    std::string cleNom() const override { return "algo.topologique"; }
};
