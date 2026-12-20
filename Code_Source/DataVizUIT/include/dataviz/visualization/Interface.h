#pragma once

#include "dataviz/application/TypeStructure.h"
#include "dataviz/visualization/ui/Bouton.h"
#include "dataviz/visualization/ui/ChampTexte.h"
#include "dataviz/visualization/ui/Etiquette.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class Controleur;
class Traduction;

// Window chrome: top bar with the structure tabs and language switch,
// operation panel on the left and status bar at the bottom. It turns
// clicks into calls on the Controleur and never touches structures itself.
class Interface
{
public:
    static constexpr float HAUTEUR_BARRE = 56.f;
    static constexpr float LARGEUR_PANNEAU = 290.f;
    static constexpr float HAUTEUR_STATUT = 40.f;

private:
    using ActionBouton = std::pair<std::string, std::function<void()>>;

    const sf::Font& police;
    Traduction& traduction;
    Controleur& controleur;
    sf::Vector2f taille;

    std::vector<std::pair<TypeStructure, std::unique_ptr<Bouton>>> onglets;
    std::unique_ptr<Bouton> boutonLangue;

    std::vector<std::unique_ptr<Widget>> widgetsPanneau;
    std::vector<ChampTexte*> champs;
    bool reconstructionDemandee = false;
    std::optional<TypeStructure> typePanneau;
    float curseurY = 0.f;

    void disposerBarreHaut();
    void focusSuivant();

    // Panel builders: each one places its widgets below the previous one.
    void ajouterTitre(const std::string& cle);
    void ajouterTexte(const std::string& cle, unsigned int taille, sf::Color couleur);
    void ajouterSection(const std::string& cle);
    std::vector<ChampTexte*> ajouterChamps(const std::vector<std::pair<std::string, std::string>>& definitions);
    void ajouterBoutons(const std::vector<ActionBouton>& actions, bool premierPrincipal = false);

    std::optional<int> lireRequis(ChampTexte* champ);

    void construireArray();
    void construireListe();
    void construirePile();
    void construireFile();
    void construireArbre();
    void construireGraphe();
    void ajouterOutils(bool avecCercle = false);

    void dessinerBarreHaut(sf::RenderTarget& cible) const;
    void dessinerPanneau(sf::RenderTarget& cible) const;
    void dessinerStatut(sf::RenderTarget& cible) const;

public:
    Interface(const sf::Font& police, Traduction& traduction, Controleur& controleur);

    void disposer(sf::Vector2f tailleFenetre);
    sf::FloatRect getZoneCanvas() const;

    void construirePanneau();
    // Safe to call from a button callback: the rebuild happens after the event.
    void demanderReconstruction();

    void gererEvenement(const sf::Event& evenement);
    void dessiner(sf::RenderTarget& cible) const;
};
