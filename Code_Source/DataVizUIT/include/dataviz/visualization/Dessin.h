#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/String.hpp>
#include <SFML/System/Vector2.hpp>

#include <cstdint>
#include <string>

// Small drawing toolbox shared by every screen: rounded boxes, glow,
// gradients, arrows and centred text.
namespace Dessin
{
    sf::Color avecAlpha(sf::Color couleur, float alpha);   // alpha in [0, 1], multiplied
    sf::Color melanger(sf::Color a, sf::Color b, float t);
    sf::Color eclaircir(sf::Color couleur, float quantite);

    void rectArrondi(sf::RenderTarget& cible, const sf::FloatRect& rect, float rayon,
                     sf::Color remplissage, sf::Color contour = sf::Color::Transparent,
                     float epaisseurContour = 0.f);

    // Vertical gradient inside a rounded rectangle.
    void rectDegrade(sf::RenderTarget& cible, const sf::FloatRect& rect, float rayon,
                     sf::Color haut, sf::Color bas, sf::Color contour = sf::Color::Transparent,
                     float epaisseurContour = 0.f);

    void lueurRect(sf::RenderTarget& cible, const sf::FloatRect& rect, float rayon,
                   sf::Color couleur, float intensite = 1.f, float portee = 12.f);
    void lueurCercle(sf::RenderTarget& cible, sf::Vector2f centre, float rayon,
                     sf::Color couleur, float intensite = 1.f, float portee = 12.f);

    void cercle(sf::RenderTarget& cible, sf::Vector2f centre, float rayon, sf::Color remplissage,
                sf::Color contour = sf::Color::Transparent, float epaisseurContour = 0.f);

    void degradeVertical(sf::RenderTarget& cible, const sf::FloatRect& rect, sf::Color haut, sf::Color bas);

    void ligne(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, float epaisseur, sf::Color couleur);
    void ligneLueur(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, float epaisseur,
                    sf::Color couleur, float intensite = 1.f);
    void fleche(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, float epaisseur,
                sf::Color couleur, float tailleTete = 11.f);

    // Cubic Bezier ribbon, used for the links that stretch while dragging.
    void courbe(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f controleA, sf::Vector2f controleB,
                sf::Vector2f b, float epaisseur, sf::Color couleur, bool avecTete = false);

    void texteCentre(sf::RenderTarget& cible, const sf::Font& police, const sf::String& contenu,
                     unsigned int taille, sf::Vector2f centre, sf::Color couleur);
    void texteGauche(sf::RenderTarget& cible, const sf::Font& police, const sf::String& contenu,
                     unsigned int taille, sf::Vector2f positionCentreVertical, sf::Color couleur);
    float largeurTexte(const sf::Font& police, const sf::String& contenu, unsigned int taille);

    void badge(sf::RenderTarget& cible, const sf::Font& police, const std::string& contenuUtf8,
               sf::Vector2f centre, sf::Color couleur);

    // Wraps text on word boundaries so it fits `largeurMax`.
    sf::String couperLignes(const sf::Font& police, const sf::String& texte, unsigned int taille,
                            float largeurMax);

    sf::String depuisUtf8(const std::string& texte);
}
