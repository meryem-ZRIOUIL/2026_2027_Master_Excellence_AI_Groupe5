#include "dataviz/structures/StructureDonnees.h"

int StructureDonnees::getTaille() const
{
    return taille;
}

bool StructureDonnees::estVide() const
{
    return taille == 0;
}