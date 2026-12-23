#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/Array.h"

// `a` and `b` are the parameters of the operation (value, index).
class OperationTableau : public Algorithme
{
protected:
    Array& tableau;
    int a;
    int b;

    Instantane capturer(const Traceur& t) override;

public:
    explicit OperationTableau(Array& tableau, int a = 0, int b = 0);
};

// Binary search only makes sense on a sorted array.
class OperationTableauTrie : public OperationTableau
{
protected:
    bool verifier() override;

public:
    using OperationTableau::OperationTableau;
};

DECLARER_OPERATION(TableauInserer, OperationTableau, "op.inserer");         // position, value
DECLARER_OPERATION(TableauSupprimer, OperationTableau, "op.supprimer");     // position
DECLARER_OPERATION(TableauLire, OperationTableau, "op.lire");               // position
DECLARER_OPERATION(TableauRechercher, OperationTableau, "algo.lineaire");   // value
DECLARER_OPERATION(RechercheDichotomique, OperationTableauTrie, "algo.dichotomique");
DECLARER_OPERATION(TriBulles, OperationTableau, "algo.bulles");
DECLARER_OPERATION(TriSelection, OperationTableau, "algo.selection");
DECLARER_OPERATION(TriInsertion, OperationTableau, "algo.insertion");

// Recursive sorts: derouler() starts the first call.
class TriFusion : public OperationTableau
{
private:
    void triFusion(Traceur& t, int gauche, int droite);
    void fusionner(Traceur& t, int gauche, int milieu, int droite);

protected:
    const char* source() const override;
    void derouler(Traceur& t) override;

public:
    using OperationTableau::OperationTableau;
    std::string cleNom() const override { return "algo.fusion"; }
};

class TriRapide : public OperationTableau
{
private:
    void triRapide(Traceur& t, int bas, int haut);

protected:
    const char* source() const override;
    void derouler(Traceur& t) override;

public:
    using OperationTableau::OperationTableau;
    std::string cleNom() const override { return "algo.rapide"; }
};
