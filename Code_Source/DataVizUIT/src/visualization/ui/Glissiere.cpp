#include "dataviz/visualization/ui/Glissiere.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"

#include <algorithm>

void Glissiere::setRect(const sf::FloatRect& nouveauRect)
{
    rect = nouveauRect;
}

void Glissiere::setValeur(float nouvelleValeur)
{
    valeur = std::clamp(nouvelleValeur, 0.f, 1.f);
}

float Glissiere::getValeur() const
{
    return valeur;
}

void Glissiere::setSurChangement(std::function<void(float)> action)
{
    surChangement = std::move(action);
}

void Glissiere::definirDepuisSouris(float x)
{
    valeur = std::clamp((x - rect.position.x) / std::max(1.f, rect.size.x), 0.f, 1.f);

    if (surChangement)
        surChangement(valeur);
}

void Glissiere::gererEvenement(const sf::Event& evenement)
{
    // The clickable area is taller than the track so it is easy to grab.
    const sf::FloatRect zoneSaisie({rect.position.x - 8.f, rect.position.y - 10.f},
                                   {rect.size.x + 16.f, rect.size.y + 20.f});

    if (const auto* mouvement = evenement.getIf<sf::Event::MouseMoved>())
    {
        survol = zoneSaisie.contains(sf::Vector2f(mouvement->position));

        if (saisi)
            definirDepuisSouris(static_cast<float>(mouvement->position.x));
    }
    else if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
    {
        if (clic->button == sf::Mouse::Button::Left && zoneSaisie.contains(sf::Vector2f(clic->position)))
        {
            saisi = true;
            definirDepuisSouris(static_cast<float>(clic->position.x));
        }
    }
    else if (const auto* relache = evenement.getIf<sf::Event::MouseButtonReleased>())
    {
        if (relache->button == sf::Mouse::Button::Left)
            saisi = false;
    }
}

void Glissiere::dessiner(sf::RenderTarget& cible) const
{
    const float y = rect.position.y + rect.size.y / 2.f;
    const float xCurseur = rect.position.x + valeur * rect.size.x;

    Dessin::rectArrondi(cible, {{rect.position.x, y - 2.f}, {rect.size.x, 4.f}}, 2.f, Theme::champ, Theme::bordure, 1.f);
    Dessin::rectArrondi(cible, {{rect.position.x, y - 2.f}, {std::max(0.f, xCurseur - rect.position.x), 4.f}}, 2.f,
                        Theme::cyan);

    if (survol || saisi)
        Dessin::lueurCercle(cible, {xCurseur, y}, 7.f, Theme::cyan, 0.9f, 9.f);

    Dessin::cercle(cible, {xCurseur, y}, 7.f, Theme::fond, Theme::cyan, 2.f);
}
