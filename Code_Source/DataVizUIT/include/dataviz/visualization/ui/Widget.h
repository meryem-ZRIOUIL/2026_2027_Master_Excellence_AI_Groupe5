#pragma once

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

class Widget
{
public:
    virtual ~Widget() = default;

    virtual void gererEvenement(const sf::Event& evenement) = 0;
    virtual void dessiner(sf::RenderTarget& cible) const = 0;
};
