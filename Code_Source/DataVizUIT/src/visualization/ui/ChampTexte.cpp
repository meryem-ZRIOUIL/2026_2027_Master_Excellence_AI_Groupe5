#include "dataviz/visualization/ui/ChampTexte.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Time.hpp>

#include <cmath>

ChampTexte::ChampTexte(const sf::Font& police, const Traduction& traduction,
                       std::string cleLibelle, std::string cleExemple)
    : police(police), traduction(traduction),
      cleLibelle(std::move(cleLibelle)), cleExemple(std::move(cleExemple))
{
}

void ChampTexte::setRect(const sf::FloatRect& nouveauRect)
{
    rect = nouveauRect;
}

void ChampTexte::setActionEntree(std::function<void()> action)
{
    actionEntree = std::move(action);
}

std::optional<int> ChampTexte::getValeur() const
{
    if (contenu.empty() || contenu == "-")
        return std::nullopt;

    return std::stoi(contenu);
}

std::string ChampTexte::getCleLibelle() const
{
    return cleLibelle;
}

const std::string& ChampTexte::getContenu() const
{
    return contenu;
}

void ChampTexte::setContenu(const std::string& texte)
{
    contenu = texte;
}

void ChampTexte::effacer()
{
    contenu.clear();
}

bool ChampTexte::aFocus() const
{
    return focus;
}

void ChampTexte::setFocus(bool valeur)
{
    focus = valeur;
    horlogeCurseur.restart();
}

void ChampTexte::gererEvenement(const sf::Event& evenement)
{
    if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
    {
        if (clic->button == sf::Mouse::Button::Left)
            setFocus(rect.contains(sf::Vector2f(clic->position)));
        return;
    }

    if (!focus)
        return;

    if (const auto* saisie = evenement.getIf<sf::Event::TextEntered>())
    {
        const char32_t caractere = saisie->unicode;
        const std::size_t chiffres = contenu.size() - (!contenu.empty() && contenu[0] == '-' ? 1 : 0);

        if (caractere >= U'0' && caractere <= U'9' && chiffres < LONGUEUR_MAX)
            contenu.push_back(static_cast<char>(caractere));
        else if (caractere == U'-' && contenu.empty())
            contenu.push_back('-');

        horlogeCurseur.restart();
    }
    else if (const auto* touche = evenement.getIf<sf::Event::KeyPressed>())
    {
        if (touche->code == sf::Keyboard::Key::Backspace && !contenu.empty())
        {
            contenu.pop_back();
            horlogeCurseur.restart();
        }
        else if (touche->code == sf::Keyboard::Key::Enter && actionEntree)
        {
            actionEntree();
        }
        else if (touche->code == sf::Keyboard::Key::Escape)
        {
            setFocus(false);
        }
    }
}

void ChampTexte::dessiner(sf::RenderTarget& cible) const
{
    Dessin::texteGauche(cible, police, traduction.texte(cleLibelle), 12,
                        {rect.position.x + 2.f, rect.position.y - HAUTEUR_LIBELLE / 2.f - 1.f},
                        focus ? Theme::cyan : Theme::texteSecondaire);

    if (focus)
        Dessin::lueurRect(cible, rect, 7.f, Theme::cyan, 0.6f, 8.f);

    Dessin::rectArrondi(cible, rect, 7.f, Theme::champ,
                        focus ? Theme::cyan : Theme::bordure, focus ? 1.5f : 1.f);

    const bool afficherExemple = contenu.empty();
    const float centreY = rect.position.y + rect.size.y / 2.f;

    Dessin::texteGauche(cible, police, afficherExemple ? traduction.texte(cleExemple) : sf::String(contenu), 15,
                        {rect.position.x + 11.f, centreY},
                        afficherExemple ? Theme::texteDesactive : Theme::texte);

    const bool curseurVisible =
        focus && std::fmod(horlogeCurseur.getElapsedTime().asSeconds(), 1.f) < 0.55f;

    if (curseurVisible)
    {
        const float x = afficherExemple
            ? rect.position.x + 11.f
            : rect.position.x + 11.f + Dessin::largeurTexte(police, sf::String(contenu), 15) + 2.f;

        sf::RectangleShape curseur({1.5f, 18.f});
        curseur.setPosition({x, centreY - 9.f});
        curseur.setFillColor(Theme::cyan);
        cible.draw(curseur);
    }
}
