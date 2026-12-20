#pragma once

#include "dataviz/visualization/ui/Widget.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>

#include <string>

class Traduction;

// Static, translated text. Wraps on word boundaries when a width is given.
class Etiquette : public Widget
{
private:
    const sf::Font& police;
    const Traduction& traduction;
    std::string cle;
    unsigned int tailleTexte;
    sf::Color couleur;

    sf::Vector2f position;
    float largeurMax = 0.f;

public:
    Etiquette(const sf::Font& police, const Traduction& traduction, std::string cle,
              unsigned int tailleTexte, sf::Color couleur);

    void setPosition(sf::Vector2f nouvellePosition);
    void setLargeurMax(float largeur);

    // Height taken once wrapped, in the current language.
    float hauteur() const;

    void gererEvenement(const sf::Event& evenement) override;
    void dessiner(sf::RenderTarget& cible) const override;

    static sf::String couperLignes(const sf::Font& police, const sf::String& texte,
                                   unsigned int taille, float largeurMax);
};
