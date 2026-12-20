#pragma once

#include "dataviz/visualization/ui/Widget.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Rect.hpp>

#include <functional>
#include <string>

class Traduction;

enum class StyleBouton
{
    Normal,
    Primaire,
    Onglet
};

class Bouton : public Widget
{
private:
    const sf::Font& police;
    const Traduction& traduction;
    std::string cle;
    std::function<void()> action;

    sf::FloatRect rect;
    StyleBouton style = StyleBouton::Normal;
    unsigned int tailleTexte = 14;

    bool survol = false;
    bool presse = false;
    bool selectionne = false;

public:
    Bouton(const sf::Font& police, const Traduction& traduction,
           std::string cle, std::function<void()> action,
           StyleBouton style = StyleBouton::Normal);

    void setRect(const sf::FloatRect& nouveauRect);
    void setSelectionne(bool valeur);
    void setTailleTexte(unsigned int taille);

    // Width needed to show the label in the current language.
    float largeurIdeale() const;

    void gererEvenement(const sf::Event& evenement) override;
    void dessiner(sf::RenderTarget& cible) const override;
};
