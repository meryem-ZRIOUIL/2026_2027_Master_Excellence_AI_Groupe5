#pragma once

#include "dataviz/application/Controleur.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#include <memory>

// Entry point: opens the window, loads the font, owns the controller and
// runs the event / draw loop.
class Application
{
private:
    sf::RenderWindow fenetre;
    sf::Font police;
    std::unique_ptr<Controleur> controleur;

    bool chargerPolice();

public:
    int demarrer();
    void fermer();
};
