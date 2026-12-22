#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/Array.h"

#include <set>
#include <vector>

// Base of the sorting algorithms. They sort a local copy step by step and
// write the sorted values back into the Array when they are done.
class AlgorithmeTri : public Algorithme
{
protected:
    Array& tableau;
    std::vector<int> a;
    std::set<int> tries;    // indices already in their final place

    Instantane etat() const;
    Surbrillance base() const;
    void pas(TypeEtape type, Surbrillance surbrillance, const std::string& cle,
             std::vector<std::string> arguments = {}, float poids = 1.f);
    void terminerTri();

public:
    explicit AlgorithmeTri(Array& tableau);
};

class SelectionSort : public AlgorithmeTri
{
public:
    using AlgorithmeTri::AlgorithmeTri;
    void executer() override;
    std::string cleNom() const override { return "algo.selection"; }
};

class InsertionSort : public AlgorithmeTri
{
public:
    using AlgorithmeTri::AlgorithmeTri;
    void executer() override;
    std::string cleNom() const override { return "algo.insertion"; }
};

class MergeSort : public AlgorithmeTri
{
private:
    void trier(int gauche, int droite);
    void fusionner(int gauche, int milieu, int droite);

public:
    using AlgorithmeTri::AlgorithmeTri;
    void executer() override;
    std::string cleNom() const override { return "algo.fusion"; }
};

class QuickSort : public AlgorithmeTri
{
private:
    void trier(int bas, int haut);

public:
    using AlgorithmeTri::AlgorithmeTri;
    void executer() override;
    std::string cleNom() const override { return "algo.rapide"; }
};

// Bubble sort written by the team (BubbleSort.h): this class runs it and
// turns its recorded execution steps into animation steps.
class TriBullesAnime : public Algorithme
{
private:
    Array& tableau;

public:
    explicit TriBullesAnime(Array& tableau);
    void executer() override;
    std::string cleNom() const override { return "algo.bulles"; }
};
