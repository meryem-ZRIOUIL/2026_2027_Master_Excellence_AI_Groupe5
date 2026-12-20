#pragma once

#include "dataviz/visualization/ui/Widget.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Clock.hpp>

#include <functional>
#include <optional>
#include <string>

class Traduction;

// Integer input field with a label drawn above it.
class ChampTexte : public Widget
{
private:
    const sf::Font& police;
    const Traduction& traduction;
    std::string cleLibelle;
    std::string cleExemple;

    sf::FloatRect rect;
    std::string contenu;
    bool focus = false;
    std::function<void()> actionEntree;
    sf::Clock horlogeCurseur;

public:
    static constexpr float HAUTEUR_LIBELLE = 20.f;
    static constexpr std::size_t LONGUEUR_MAX = 4;   // digits, sign excluded

    ChampTexte(const sf::Font& police, const Traduction& traduction,
               std::string cleLibelle, std::string cleExemple);

    void setRect(const sf::FloatRect& nouveauRect);
    void setActionEntree(std::function<void()> action);

    std::optional<int> getValeur() const;
    std::string getCleLibelle() const;
    const std::string& getContenu() const;
    void setContenu(const std::string& texte);
    void effacer();

    bool aFocus() const;
    void setFocus(bool valeur);

    void gererEvenement(const sf::Event& evenement) override;
    void dessiner(sf::RenderTarget& cible) const override;
};
