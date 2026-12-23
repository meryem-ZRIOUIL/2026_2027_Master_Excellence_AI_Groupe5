#pragma once

#include <SFML/Graphics/Font.hpp>

struct Polices
{
    sf::Font texte;   // body text: needs accents and arrows (DejaVu Sans)
    sf::Font titre;   // headings and logo (Orbitron)
    sf::Font code;    // listings and variable names (IBM Plex Mono)
};
