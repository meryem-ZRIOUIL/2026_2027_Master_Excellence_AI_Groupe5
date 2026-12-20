#include "dataviz/structures/Stack.h"
#include <iostream>
#include <stdexcept>

void Stack::push(int valeur)
{
    elements.push_back(valeur);
    taille++;
}

bool Stack::pop()
{
    if (estVide())
        return false;

    elements.pop_back();
    taille--;

    return true;
}

int Stack::peek() const
{
    if (estVide())
        throw std::out_of_range("Stack is empty");

    return elements.back();
}

void Stack::afficher() const
{
    std::cout << "TOP -> ";

    for (int i = taille - 1; i >= 0; i--)
        std::cout << elements[i] << " -> ";

    std::cout << "BOTTOM\n";
}

const std::vector<int>& Stack::getElements() const
{
    return elements;
}

void Stack::vider()
{
    elements.clear();
    taille = 0;
}
