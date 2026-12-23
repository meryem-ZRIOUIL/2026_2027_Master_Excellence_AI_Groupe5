#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/BinarySearchTree.h"

#include <map>
#include <vector>

class OperationArbre : public Algorithme
{
private:
    std::map<int, int> profondeurs;     // last known depth of every node, by key

protected:
    BinarySearchTree& arbre;
    int a;

    void preparer(Traceur& t) override;
    Instantane capturer(const Traceur& t) override;

public:
    explicit OperationArbre(BinarySearchTree& arbre, int a = 0);
};

DECLARER_OPERATION(ArbreInserer, OperationArbre, "op.arbreInserer");
DECLARER_OPERATION(ArbreRechercher, OperationArbre, "op.rechercher");
DECLARER_OPERATION(ArbreMinimum, OperationArbre, "algo.minimum");
DECLARER_OPERATION(ArbreMaximum, OperationArbre, "algo.maximum");
DECLARER_OPERATION(ArbreLargeur, OperationArbre, "algo.largeur");

// Recursive operations: derouler() starts the first call.
class ArbreSupprimer : public OperationArbre
{
private:
    NoeudArbre* retirer(Traceur& t, NoeudArbre* noeud, int valeur);

protected:
    const char* source() const override;
    void derouler(Traceur& t) override;

public:
    using OperationArbre::OperationArbre;
    std::string cleNom() const override { return "op.arbreSupprimer"; }
};

class ArbreHauteur : public OperationArbre
{
private:
    int hauteur(Traceur& t, NoeudArbre* noeud);

protected:
    const char* source() const override;
    void derouler(Traceur& t) override;

public:
    using OperationArbre::OperationArbre;
    std::string cleNom() const override { return "algo.hauteur"; }
};

enum class OrdreParcours
{
    Prefixe,
    Infixe,
    Suffixe
};

class ArbreParcours : public OperationArbre
{
private:
    OrdreParcours ordre;

    void visiter(Traceur& t, NoeudArbre* noeud);
    void prefixe(Traceur& t, NoeudArbre* noeud);
    void infixe(Traceur& t, NoeudArbre* noeud);
    void suffixe(Traceur& t, NoeudArbre* noeud);

protected:
    const char* source() const override;
    void derouler(Traceur& t) override;

public:
    ArbreParcours(BinarySearchTree& arbre, OrdreParcours ordre);
    std::string cleNom() const override;
};
