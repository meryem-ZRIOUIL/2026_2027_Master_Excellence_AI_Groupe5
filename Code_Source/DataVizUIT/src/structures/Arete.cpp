#include "dataviz/structures/Arete.h"

Arete::Arete(Sommet* source, Sommet* destination, int poids)
    : poids(poids), source(source), destination(destination)
{
}
