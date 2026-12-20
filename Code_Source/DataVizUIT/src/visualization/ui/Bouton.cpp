#include "dataviz/visualization/ui/Bouton.h"

#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include <cmath>

Bouton::Bouton(const sf::Font& police, const Traduction& traduction,
               std::string cle, std::function<void()> action, StyleBouton style)
    : police(police), traduction(traduction), cle(std::move(cle)),
      action(std::move(action)), style(style)
{
}

void Bouton::setRect(const sf::FloatRect& nouveauRect)
{
    rect = nouveauRect;
}

void Bouton::setSelectionne(bool valeur)
{
    selectionne = valeur;
}

void Bouton::setTailleTexte(unsigned int taille)
{
    tailleTexte = taille;
}

float Bouton::largeurIdeale() const
{
    sf::Text texte(police, traduction.texte(cle), tailleTexte);
    return texte.getLocalBounds().size.x + 28.f;
}

void Bouton::gererEvenement(const sf::Event& evenement)
{
    if (const auto* mouvement = evenement.getIf<sf::Event::MouseMoved>())
    {
        survol = rect.contains(sf::Vector2f(mouvement->position));
    }
    else if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
    {
        if (clic->button == sf::Mouse::Button::Left && rect.contains(sf::Vector2f(clic->position)))
            presse = true;
    }
    else if (const auto* relache = evenement.getIf<sf::Event::MouseButtonReleased>())
    {
        if (relache->button != sf::Mouse::Button::Left)
            return;

        bool declencher = presse && rect.contains(sf::Vector2f(relache->position));
        presse = false;

        if (declencher && action)
            action();
    }
}

void Bouton::dessiner(sf::RenderTarget& cible) const
{
    sf::RectangleShape fond(rect.size);
    fond.setPosition(rect.position);

    sf::Color couleurFond = Theme::bouton;
    sf::Color couleurTexte = Theme::texte;

    switch (style)
    {
        case StyleBouton::Primaire:
            couleurFond = survol ? Theme::accentSurvol : Theme::accent;
            break;

        case StyleBouton::Onglet:
            if (selectionne)
                couleurFond = Theme::accent;
            else if (survol)
                couleurFond = Theme::boutonSurvol;
            else
            {
                couleurFond = Theme::barreHaut;
                couleurTexte = Theme::texteSecondaire;
            }
            break;

        case StyleBouton::Normal:
            if (survol)
                couleurFond = Theme::boutonSurvol;
            break;
    }

    if (presse && survol)
        couleurFond = Theme::boutonPresse;

    fond.setFillColor(couleurFond);

    if (style == StyleBouton::Normal)
    {
        fond.setOutlineThickness(1.f);
        fond.setOutlineColor(Theme::bordure);
    }

    cible.draw(fond);

    sf::Text texte(police, traduction.texte(cle), tailleTexte);
    texte.setFillColor(couleurTexte);

    const sf::FloatRect bornes = texte.getLocalBounds();
    texte.setOrigin({bornes.position.x + bornes.size.x / 2.f,
                     bornes.position.y + bornes.size.y / 2.f});
    texte.setPosition({std::round(rect.position.x + rect.size.x / 2.f),
                       std::round(rect.position.y + rect.size.y / 2.f)});

    cible.draw(texte);
}
