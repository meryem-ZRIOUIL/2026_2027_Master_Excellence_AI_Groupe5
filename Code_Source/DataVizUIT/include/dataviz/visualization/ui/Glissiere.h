#pragma once

#include "dataviz/visualization/ui/Widget.h"

#include <SFML/Graphics/Rect.hpp>

#include <functional>

// Horizontal slider with a value between 0 and 1.
class Glissiere : public Widget
{
private:
    sf::FloatRect rect;
    float valeur = 0.5f;
    bool saisi = false;
    bool survol = false;
    std::function<void(float)> surChangement;

    void definirDepuisSouris(float x);

public:
    void setRect(const sf::FloatRect& nouveauRect);
    void setValeur(float nouvelleValeur);
    float getValeur() const;
    void setSurChangement(std::function<void(float)> action);

    void gererEvenement(const sf::Event& evenement) override;
    void dessiner(sf::RenderTarget& cible) const override;
};
