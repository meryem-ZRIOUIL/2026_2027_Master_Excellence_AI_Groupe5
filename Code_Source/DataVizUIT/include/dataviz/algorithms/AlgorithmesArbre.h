#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/BinarySearchTree.h"

enum class OrdreParcours
{
    Prefixe,
    Infixe,
    Suffixe,
    Largeur
};

class ParcoursArbre : public Algorithme
{
private:
    Instantane arbre;
    OrdreParcours ordre;

public:
    ParcoursArbre(const BinarySearchTree& arbre, OrdreParcours ordre);
    void executer() override;
    std::string cleNom() const override;
};

// Walks down the leftmost (minimum) or rightmost (maximum) branch.
class ExtremeArbre : public Algorithme
{
private:
    Instantane arbre;
    bool minimum;

public:
    ExtremeArbre(const BinarySearchTree& arbre, bool minimum);
    void executer() override;
    std::string cleNom() const override { return minimum ? "algo.minimum" : "algo.maximum"; }
};

// Longest root-to-leaf path.
class HauteurArbre : public Algorithme
{
private:
    Instantane arbre;

public:
    explicit HauteurArbre(const BinarySearchTree& arbre);
    void executer() override;
    std::string cleNom() const override { return "algo.hauteur"; }
};
