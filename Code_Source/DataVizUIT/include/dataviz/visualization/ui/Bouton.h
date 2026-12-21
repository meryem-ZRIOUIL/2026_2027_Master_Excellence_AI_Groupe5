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
    Onglet,
    Discret,    // small text button (algorithms list)
    Danger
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
    bool actif = true;

public:
    Bouton(const sf::Font& police, const Traduction& traduction,
           std::string cle, std::function<void()> action,
           StyleBouton style = StyleBouton::Normal);

    void setRect(const sf::FloatRect& nouveauRect);
    void setSelectionne(bool valeur);
    void setActif(bool valeur);
    void setTailleTexte(unsigned int taille);
    void setCle(std::string nouvelleCle);

    // Width needed to show the label in the current language.
    float largeurIdeale() const;

    void gererEvenement(const sf::Event& evenement) override;
    void dessiner(sf::RenderTarget& cible) const override;
};
