#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/LinkedList.h"
#include "dataviz/structures/Queue.h"
#include "dataviz/structures/Stack.h"

// ------------------------------------------------------------------
// Linked list: the picture follows the real pointers, node by node.
// ------------------------------------------------------------------
class OperationListe : public Algorithme
{
private:
    int placesInitiales = 0;

protected:
    LinkedList& liste;
    int a;
    int b;
    float placeNouveau = 0.f;   // where a created node is drawn, between two places

    void preparer(Traceur& t) override;
    Instantane capturer(const Traceur& t) override;

public:
    explicit OperationListe(LinkedList& liste, int a = 0, int b = 0);
};

DECLARER_OPERATION(ListeInsererDebut, OperationListe, "op.insererTete");        // value
DECLARER_OPERATION(ListeInsererFin, OperationListe, "op.insererQueue");         // value
DECLARER_OPERATION(ListeInsererPosition, OperationListe, "op.insererPosition"); // position (>= 1), value
DECLARER_OPERATION(ListeSupprimer, OperationListe, "op.supprimer");             // position
DECLARER_OPERATION(ListeRechercher, OperationListe, "algo.lineaire");           // value
DECLARER_OPERATION(ListeMilieu, OperationListe, "algo.milieu");
DECLARER_OPERATION(ListeInverser, OperationListe, "algo.inverser");

// ------------------------------------------------------------------
// Stack and queue
// ------------------------------------------------------------------
class OperationPile : public Algorithme
{
protected:
    Stack& pile;
    int a;

    Instantane capturer(const Traceur& t) override;

public:
    explicit OperationPile(Stack& pile, int a = 0);
};

DECLARER_OPERATION(PileEmpiler, OperationPile, "op.empiler");
DECLARER_OPERATION(PileDepiler, OperationPile, "op.depiler");
DECLARER_OPERATION(PileSommet, OperationPile, "op.sommetPile");

class OperationFile : public Algorithme
{
protected:
    Queue& file;
    int a;

    Instantane capturer(const Traceur& t) override;

public:
    explicit OperationFile(Queue& file, int a = 0);
};

DECLARER_OPERATION(FileEnfiler, OperationFile, "op.enfiler");
DECLARER_OPERATION(FileDefiler, OperationFile, "op.defiler");
DECLARER_OPERATION(FilePremier, OperationFile, "op.premier");
