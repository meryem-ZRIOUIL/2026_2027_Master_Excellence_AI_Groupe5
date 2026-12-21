#pragma once

#include "dataviz/visualization/ui/Widget.h"

#include <SFML/Graphics/Rect.hpp>

#include <functional>

enum class Icone
{
    Lecture,
    Pause,
    Precedent,
    Suivant,
    Fin,
    Rejouer,
    Accueil
};

// Round button whose icon is drawn with shapes (no icon font needed).
class BoutonIcone : public Widget
{
private:
    Icone icone;
    std::function<void()> action;
    sf::FloatRect rect;
    bool survol = false;
    bool presse = false;
    bool actif = true;
    bool principal = false;

public:
    BoutonIcone(Icone icone, std::function<void()> action, bool principal = false);

    void setRect(const sf::FloatRect& nouveauRect);
    void setIcone(Icone nouvelleIcone);
    void setActif(bool valeur);

    void gererEvenement(const sf::Event& evenement) override;
    void dessiner(sf::RenderTarget& cible) const override;
};
