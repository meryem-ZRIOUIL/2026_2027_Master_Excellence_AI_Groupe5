#include "dataviz/structures/Queue.h"
#include <iostream>
#include <stdexcept>

void Queue::enqueue(int valeur)
{
    elements.push_back(valeur);
    taille++;
}

bool Queue::dequeue()
{
    if (estVide())
        return false;

    elements.pop_front();
    taille--;

    return true;
}

int Queue::front() const
{
    if (estVide())
        throw std::out_of_range("Queue is empty");

    return elements.front();
}

void Queue::afficher() const
{
    std::cout << "FRONT -> ";

    for (int valeur : elements)
        std::cout << valeur << " -> ";

    std::cout << "REAR\n";
}

const std::deque<int>& Queue::getElements() const
{
    return elements;
}

void Queue::vider()
{
    elements.clear();
    taille = 0;
}
