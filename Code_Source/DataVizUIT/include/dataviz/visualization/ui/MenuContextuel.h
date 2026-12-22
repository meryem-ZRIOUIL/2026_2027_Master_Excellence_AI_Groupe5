#pragma once

#include "dataviz/visualization/Polices.h"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

#include <functional>
#include <string>
#include <vector>

class Traduction;

struct ItemMenu
{
    enum class Genre
    {
        Action,
        Danger,
        Titre,
        Separateur
    };

    Genre genre = Genre::Action;
    std::string cle;
    std::vector<std::string> arguments;
    std::function<void()> action;
    bool actif = true;

    static ItemMenu titre(std::string cle, std::vector<std::string> arguments = {})
    {
        return {Genre::Titre, std::move(cle), std::move(arguments), nullptr, false};
    }

    static ItemMenu separateur()
    {
        return {Genre::Separateur, "", {}, nullptr, false};
    }

    static ItemMenu commande(std::string cle, std::function<void()> action, bool actif = true,
                             std::vector<std::string> arguments = {})
    {
        return {Genre::Action, std::move(cle), std::move(arguments), std::move(action), actif};
    }

    static ItemMenu danger(std::string cle, std::function<void()> action, bool actif = true,
                           std::vector<std::string> arguments = {})
    {
        return {Genre::Danger, std::move(cle), std::move(arguments), std::move(action), actif};
    }
};

// Right-click menu. It closes itself after an item is chosen or when the
// user clicks somewhere else.
class MenuContextuel
{
private:
    const Polices& polices;
    const Traduction& traduction;

    std::vector<ItemMenu> items;
    sf::FloatRect rect;
    bool ouvert = false;
    float age = 0.f;
    int survol = -1;

    static constexpr float HAUTEUR_ITEM = 32.f;
    static constexpr float HAUTEUR_TITRE = 34.f;
    static constexpr float HAUTEUR_SEPARATEUR = 10.f;

    float hauteurItem(const ItemMenu& item) const;
    int itemA(sf::Vector2f point) const;

public:
    MenuContextuel(const Polices& polices, const Traduction& traduction);

    void ouvrir(sf::Vector2f position, std::vector<ItemMenu> nouveauxItems, sf::Vector2f tailleFenetre);
    void fermer();
    bool estOuvert() const;

    // Returns true when the event was used by the menu.
    bool gererEvenement(const sf::Event& evenement);
    void mettreAJour(float dt);
    void dessiner(sf::RenderTarget& cible) const;
};
