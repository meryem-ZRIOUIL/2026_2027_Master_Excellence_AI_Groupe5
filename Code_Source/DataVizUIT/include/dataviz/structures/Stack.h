#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include <vector>

class Stack : public StructureDonnees
{
private:
    std::vector<int> elements;

public:
    void push(int valeur);
    bool pop();
    int peek() const;
    void afficher() const;
    void vider() override;

    // Index 0 = bottom of the stack, last index = top.
    const std::vector<int>& getElements() const;
};
