#pragma once

#include "dataviz/application/TypeStructure.h"
#include "dataviz/visualization/Polices.h"
#include "dataviz/visualization/ui/Bouton.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

#include <functional>
#include <memory>
#include <vector>

class Traduction;

// Landing page: logo, one card per data structure, guide, language and quit.
class PageAccueil
{
private:
    struct Particule
    {
        sf::Vector2f position;
        sf::Vector2f vitesse;
        float rayon;
        float phase;
    };

    struct Carte
    {
        TypeStructure type;
        sf::FloatRect rect;
        std::string cleNom;
        std::string cleDescription;
        std::string cleAlgorithmes;
        float survol = 0.f;    // 0..1, animated
        bool sousSouris = false;
    };

    const Polices& polices;
    Traduction& traduction;
    sf::Vector2f taille;
    float temps = 0.f;
    float age = 0.f;

    std::vector<Particule> particules;
    std::vector<Carte> cartes;
    std::unique_ptr<Bouton> boutonLangue;
    std::unique_ptr<Bouton> boutonGuide;
    std::unique_ptr<Bouton> boutonTheme;
    std::unique_ptr<Bouton> boutonCredits;
    std::unique_ptr<Bouton> boutonQuitter;

    enum class Fenetre
    {
        Aucune,
        Guide,
        Credits
    };
    Fenetre fenetreOuverte = Fenetre::Aucune;

    std::function<void(TypeStructure)> surChoix;
    std::function<void()> surQuitter;

    void disposer();
    void disposerBoutons(float margeX);
    void dessinerFond(sf::RenderTarget& cible) const;
    void dessinerLogo(sf::RenderTarget& cible) const;
    void dessinerCarte(sf::RenderTarget& cible, const Carte& carte, int numero) const;
    void dessinerIcone(sf::RenderTarget& cible, TypeStructure type, sf::Vector2f centre, float taille,
                       sf::Color accent, float animation) const;
    sf::FloatRect dessinerFenetre(sf::RenderTarget& cible, const std::string& cleTitre, sf::Vector2f dimensions) const;
    void dessinerGuide(sf::RenderTarget& cible) const;
    void dessinerCredits(sf::RenderTarget& cible) const;

    // Light theme: a plain typographic index instead of cards.
    void dessinerClair(sf::RenderTarget& cible) const;

public:
    PageAccueil(const Polices& polices, Traduction& traduction);

    void setTaille(sf::Vector2f nouvelleTaille);
    void setSurChoix(std::function<void(TypeStructure)> action);
    void setSurQuitter(std::function<void()> action);
    void reinitialiser();    // replays the fade-in

    void gererEvenement(const sf::Event& evenement);
    void mettreAJour(float dt);
    void dessiner(sf::RenderTarget& cible) const;
};
