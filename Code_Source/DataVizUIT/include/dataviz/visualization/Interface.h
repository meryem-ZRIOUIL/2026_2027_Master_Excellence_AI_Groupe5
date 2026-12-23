#pragma once

#include "dataviz/algorithms/GestionnaireAlgorithmes.h"
#include "dataviz/application/TypeStructure.h"
#include "dataviz/visualization/PanneauLecon.h"
#include "dataviz/visualization/Polices.h"
#include "dataviz/visualization/ui/BoiteDialogue.h"
#include "dataviz/visualization/ui/Bouton.h"
#include "dataviz/visualization/ui/BoutonIcone.h"
#include "dataviz/visualization/ui/ChampTexte.h"
#include "dataviz/visualization/ui/Etiquette.h"
#include "dataviz/visualization/ui/Glissiere.h"
#include "dataviz/visualization/ui/MenuContextuel.h"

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

// Window chrome of the workspace: top bar (home button, structure tabs,
// language), operations panel, playback bar, status bar, plus the
// context menu and the input dialog. It turns clicks into calls on the
// Controleur and never touches structures itself.
class Interface
{
public:
    static constexpr float HAUTEUR_BARRE = 60.f;
    static constexpr float LARGEUR_PANNEAU = 300.f;
    static constexpr float HAUTEUR_LECTURE = 58.f;
    static constexpr float HAUTEUR_STATUT = 34.f;

private:
    using ActionBouton = std::pair<std::string, std::function<void()>>;

    const Polices& polices;
    Traduction& traduction;
    Controleur& controleur;
    sf::Vector2f taille;
    float temps = 0.f;

    std::vector<std::pair<TypeStructure, std::unique_ptr<Bouton>>> onglets;
    std::unique_ptr<Bouton> boutonLangue;
    std::unique_ptr<Bouton> boutonTheme;
    std::unique_ptr<BoutonIcone> boutonAccueil;

    // Panel (rebuilt when the structure or the language changes)
    std::vector<std::unique_ptr<Widget>> widgetsPanneau;
    std::vector<ChampTexte*> champs;
    bool reconstructionDemandee = false;
    std::optional<TypeStructure> typePanneau;
    float curseurY = 0.f;

    // Playback bar
    std::unique_ptr<BoutonIcone> boutonPrecedent;
    std::unique_ptr<BoutonIcone> boutonLecture;
    std::unique_ptr<BoutonIcone> boutonSuivant;
    std::unique_ptr<BoutonIcone> boutonFin;
    std::unique_ptr<Glissiere> glissiereVitesse;
    sf::FloatRect rectProgression;

    std::unique_ptr<PanneauLecon> panneauLecon;     // replaces the operations panel during a lesson

    MenuContextuel menu;
    BoiteDialogue dialogue;

    void disposerBarreHaut();
    void disposerLecture();
    void focusSuivant();
    float hautLecture() const;

    void ajouterTitre(const std::string& cle);
    void ajouterTexte(const std::string& cle, unsigned int taille, sf::Color couleur);
    void ajouterSection(const std::string& cle);
    std::vector<ChampTexte*> ajouterChamps(const std::vector<std::pair<std::string, std::string>>& definitions);
    void ajouterBoutons(const std::vector<ActionBouton>& actions, bool premierPrincipal = false);
    void ajouterAlgorithmes(const std::vector<std::pair<std::string, std::function<void()>>>& algorithmes);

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
    void dessinerLecture(sf::RenderTarget& cible) const;
    void dessinerStatut(sf::RenderTarget& cible) const;

public:
    Interface(const Polices& polices, Traduction& traduction, Controleur& controleur);

    void disposer(sf::Vector2f tailleFenetre);
    sf::FloatRect getZoneCanvas() const;
    sf::FloatRect getZoneCanvasLibre() const;   // without the lesson panels
    sf::Vector2f getTaille() const;

    void nouvelleLecon();       // a lesson has just been opened
    void construirePanneau();
    // Safe to call from a button callback: the rebuild happens after the event.
    void demanderReconstruction();

    void ouvrirMenu(sf::Vector2f position, std::vector<ItemMenu> items);
    void ouvrirDialogue(std::string cleTitre, std::vector<std::string> argumentsTitre,
                        const std::vector<ChampDialogue>& champsDialogue,
                        std::function<void(const std::vector<int>&)> surValidation);
    bool popupOuvert() const;
    bool champActif() const;

    // Returns true when a popup used the event, so the canvas must ignore it.
    bool gererEvenement(const sf::Event& evenement);
    void mettreAJour(float dt);
    void dessiner(sf::RenderTarget& cible) const;       // everything except the popups
    void dessinerPopups(sf::RenderTarget& cible) const;
};
