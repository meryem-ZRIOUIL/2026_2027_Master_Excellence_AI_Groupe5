#pragma once

struct Sommet;

// A directed, weighted edge. `source` and `destination` are non-owning:
// the vertices belong to the Graph.
struct Arete
{
    int poids;
    Sommet* source;
    Sommet* destination;

    Arete(Sommet* source, Sommet* destination, int poids);
};
