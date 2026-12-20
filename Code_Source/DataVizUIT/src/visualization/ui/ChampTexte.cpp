#include "dataviz/visualization/ui/ChampTexte.h"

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
    sf::Text libelle(police, traduction.texte(cleLibelle), 13);
    libelle.setFillColor(Theme::texteSecondaire);
    libelle.setPosition({rect.position.x, rect.position.y - HAUTEUR_LIBELLE});
    cible.draw(libelle);

    sf::RectangleShape fond(rect.size);
    fond.setPosition(rect.position);
    fond.setFillColor(Theme::champ);
    fond.setOutlineThickness(focus ? 2.f : 1.f);
    fond.setOutlineColor(focus ? Theme::champFocus : Theme::bordure);
    cible.draw(fond);

    const bool afficherExemple = contenu.empty();
    sf::Text texte(police,
                   afficherExemple ? traduction.texte(cleExemple) : sf::String(contenu),
                   15);
    texte.setFillColor(afficherExemple ? Theme::texteDesactive : Theme::texte);

    const float centreY = rect.position.y + rect.size.y / 2.f;
    const sf::FloatRect bornesReference = sf::Text(police, "0", 15).getLocalBounds();
    texte.setPosition({std::round(rect.position.x + 10.f),
                       std::round(centreY - bornesReference.position.y - bornesReference.size.y / 2.f)});
    cible.draw(texte);

    const bool curseurVisible =
        focus && std::fmod(horlogeCurseur.getElapsedTime().asSeconds(), 1.f) < 0.55f;

    if (curseurVisible)
    {
        const float x = afficherExemple
            ? rect.position.x + 10.f
            : texte.getPosition().x + texte.getLocalBounds().position.x + texte.getLocalBounds().size.x + 2.f;

        sf::RectangleShape curseur({1.5f, 18.f});
        curseur.setPosition({x, centreY - 9.f});
        curseur.setFillColor(Theme::texte);
        cible.draw(curseur);
    }
}
