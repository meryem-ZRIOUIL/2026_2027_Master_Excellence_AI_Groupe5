#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/Array.h"
#include "dataviz/structures/LinkedList.h"

class RechercheLineaire : public Algorithme
{
private:
    std::vector<int> valeurs;
    TypeStructure type;
    int cible;

public:
    RechercheLineaire(const Array& tableau, int cible);
    RechercheLineaire(const LinkedList& liste, int cible);
    void executer() override;
    std::string cleNom() const override { return "algo.lineaire"; }
};

// Needs a sorted array: sets an error otherwise.
class RechercheDichotomique : public Algorithme
{
private:
    std::vector<int> valeurs;
    int cible;

public:
    RechercheDichotomique(const Array& tableau, int cible);
    void executer() override;
    std::string cleNom() const override { return "algo.dichotomique"; }
};

// Slow / fast pointers: finds the middle node in one pass.
class MilieuListe : public Algorithme
{
private:
    std::vector<int> valeurs;

public:
    explicit MilieuListe(const LinkedList& liste);
    void executer() override;
    std::string cleNom() const override { return "algo.milieu"; }
};

// Reverses the list (the real list is reversed too).
class InverserListe : public Algorithme
{
private:
    LinkedList& liste;

public:
    explicit InverserListe(LinkedList& liste);
    void executer() override;
    std::string cleNom() const override { return "algo.inverser"; }
};
