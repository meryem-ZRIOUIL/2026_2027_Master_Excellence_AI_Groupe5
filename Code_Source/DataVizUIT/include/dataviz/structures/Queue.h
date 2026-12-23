#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include <deque>

class Queue : public StructureDonnees
{
    friend struct AccesInterne;     // traced operations (pedagogie/) work on the real data

private:
    std::deque<int> elements;

public:
    void enqueue(int valeur);
    bool dequeue();
    int front() const;
    void afficher() const;
    void vider() override;

    // Index 0 = front of the queue, last index = rear.
    const std::deque<int>& getElements() const;
};
