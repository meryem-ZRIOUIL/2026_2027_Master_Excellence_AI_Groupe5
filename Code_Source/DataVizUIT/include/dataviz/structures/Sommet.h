#pragma once

#include <string>

// A graph vertex. The position (x, y) is stored in the model so the layout
// chosen by the user (dragging) survives redraws.
struct Sommet
{
    int id;
    std::string nom;
    float x;
    float y;

    Sommet(int id, float x = 0.f, float y = 0.f);
};
