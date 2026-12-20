#include "dataviz/structures/Sommet.h"

Sommet::Sommet(int id, float x, float y)
    : id(id), nom(std::to_string(id)), x(x), y(y)
{
}
