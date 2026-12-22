#include "dataviz/visualization/ui/BoutonIcone.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

#include <cmath>

namespace
{
    void triangle(sf::RenderTarget& cible, sf::Vector2f centre, float taille, bool versDroite, sf::Color couleur)
    {
        const float sens = versDroite ? 1.f : -1.f;
        sf::ConvexShape forme(3);
        forme.setPoint(0, {centre.x + sens * taille * 0.8f, centre.y});
        forme.setPoint(1, {centre.x - sens * taille * 0.6f, centre.y - taille});
        forme.setPoint(2, {centre.x - sens * taille * 0.6f, centre.y + taille});
        forme.setFillColor(couleur);
        cible.draw(forme);
    }

    void barre(sf::RenderTarget& cible, sf::Vector2f centre, float largeur, float hauteur, sf::Color couleur)
    {
        sf::RectangleShape forme({largeur, hauteur});
        forme.setOrigin({largeur / 2.f, hauteur / 2.f});
        forme.setPosition(centre);
        forme.setFillColor(couleur);
        cible.draw(forme);
    }
}

BoutonIcone::BoutonIcone(Icone icone, std::function<void()> action, bool principal)
    : icone(icone), action(std::move(action)), principal(principal)
{
}

void BoutonIcone::setRect(const sf::FloatRect& nouveauRect)
{
    rect = nouveauRect;
}

void BoutonIcone::setIcone(Icone nouvelleIcone)
{
    icone = nouvelleIcone;
}

void BoutonIcone::setActif(bool valeur)
{
    actif = valeur;
}

void BoutonIcone::gererEvenement(const sf::Event& evenement)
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

        const bool declencher = presse && actif && rect.contains(sf::Vector2f(relache->position));
        presse = false;

        if (declencher && action)
            action();
    }
}

void BoutonIcone::dessiner(sf::RenderTarget& cible) const
{
    const sf::Vector2f centre = rect.position + rect.size / 2.f;
    const float rayon = std::min(rect.size.x, rect.size.y) / 2.f;
    const bool eclaire = survol && actif;

    if (eclaire)
        Dessin::lueurCercle(cible, centre, rayon, Theme::cyan, principal ? 0.9f : 0.5f, 9.f);

    if (principal)
    {
        Dessin::cercle(cible, centre, rayon, eclaire ? Theme::primaireSurvolHaut : Theme::primaireHaut,
                       Theme::estClair() ? Theme::primaireHaut : Dessin::avecAlpha(Theme::cyan, 0.9f), 1.5f);
    }
    else
    {
        Dessin::cercle(cible, centre, rayon,
                       presse && eclaire ? Theme::boutonPresse : (eclaire ? Theme::boutonSurvol : Theme::bouton),
                       eclaire ? Theme::cyan : Theme::bordure, 1.f);
    }

    sf::Color couleur = principal ? sf::Color::White : (eclaire ? Theme::cyan : Theme::texte);
    if (!actif)
        couleur = principal && Theme::estClair() ? sf::Color(255, 255, 255, 120) : Theme::texteDesactive;

    const float u = rayon * 0.42f;

    switch (icone)
    {
        case Icone::Lecture:
            triangle(cible, {centre.x + u * 0.15f, centre.y}, u * 1.05f, true, couleur);
            break;

        case Icone::Pause:
            barre(cible, {centre.x - u * 0.5f, centre.y}, u * 0.55f, u * 2.1f, couleur);
            barre(cible, {centre.x + u * 0.5f, centre.y}, u * 0.55f, u * 2.1f, couleur);
            break;

        case Icone::Precedent:
            barre(cible, {centre.x - u * 0.95f, centre.y}, u * 0.4f, u * 2.f, couleur);
            triangle(cible, {centre.x + u * 0.3f, centre.y}, u * 0.95f, false, couleur);
            break;

        case Icone::Suivant:
            barre(cible, {centre.x + u * 0.95f, centre.y}, u * 0.4f, u * 2.f, couleur);
            triangle(cible, {centre.x - u * 0.3f, centre.y}, u * 0.95f, true, couleur);
            break;

        case Icone::Fin:
            triangle(cible, {centre.x - u * 0.65f, centre.y}, u * 0.85f, true, couleur);
            triangle(cible, {centre.x + u * 0.35f, centre.y}, u * 0.85f, true, couleur);
            barre(cible, {centre.x + u * 1.25f, centre.y}, u * 0.35f, u * 1.8f, couleur);
            break;

        case Icone::Rejouer:
        {
            // Circular arrow: an arc that stops short of a full turn, with an arrow head.
            const float r = u * 1.25f;
            const float debut = -0.9f;
            const float fin = 4.3f;
            sf::Vector2f precedent = {centre.x + r * std::cos(debut), centre.y + r * std::sin(debut)};

            for (int i = 1; i <= 24; i++)
            {
                const float angle = debut + (fin - debut) * static_cast<float>(i) / 24.f;
                const sf::Vector2f p = {centre.x + r * std::cos(angle), centre.y + r * std::sin(angle)};
                Dessin::ligne(cible, precedent, p, 2.2f, couleur);
                precedent = p;
            }

            const float angleTete = fin;
            const sf::Vector2f pointe = {centre.x + r * std::cos(angleTete), centre.y + r * std::sin(angleTete)};
            const sf::Vector2f tangente = {-std::sin(angleTete), std::cos(angleTete)};
            const sf::Vector2f normale = {std::cos(angleTete), std::sin(angleTete)};

            sf::ConvexShape tete(3);
            tete.setPoint(0, pointe + tangente * (u * 0.9f));
            tete.setPoint(1, pointe + normale * (u * 0.55f));
            tete.setPoint(2, pointe - normale * (u * 0.55f));
            tete.setFillColor(couleur);
            cible.draw(tete);
            break;
        }

        case Icone::Accueil:
        {
            sf::ConvexShape toit(3);
            toit.setPoint(0, {centre.x, centre.y - u * 1.3f});
            toit.setPoint(1, {centre.x - u * 1.4f, centre.y - u * 0.1f});
            toit.setPoint(2, {centre.x + u * 1.4f, centre.y - u * 0.1f});
            toit.setFillColor(couleur);
            cible.draw(toit);
            barre(cible, {centre.x, centre.y + u * 0.55f}, u * 1.7f, u * 1.2f, couleur);
            break;
        }
    }
}
