#pragma once

#include "dataviz/application/Controleur.h"
#include "dataviz/visualization/PageAccueil.h"
#include "dataviz/visualization/Polices.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/RenderWindow.hpp>

#include <memory>
#include <optional>
#include <string>

// Entry point: opens the window, loads the fonts, owns the home page and
// the controller, and runs the event / update / draw loop.
class Application
{
private:
    enum class Ecran
    {
        Accueil,
        Atelier
    };

    sf::RenderWindow fenetre;
    Polices polices;            // fonts in use, referenced by every widget
    Polices policesSombre;
    Polices policesClair;
    ModeTheme themeApplique = ModeTheme::Sombre;
    Traduction traduction;
    std::unique_ptr<Controleur> controleur;
    std::unique_ptr<PageAccueil> accueil;

    Ecran ecran = Ecran::Accueil;
    std::optional<Ecran> ecranDemande;
    TypeStructure structureDemandee = TypeStructure::Array;
    float fondu = 0.f;              // 0 = clear, 1 = fully black
    bool fonduEntrant = true;

    bool chargerPolices();
    bool creerFenetre(bool redimensionnable = true);
    void construire();
    void appliquerTheme();
    void demanderEcran(Ecran cible, TypeStructure structure = TypeStructure::Array);
    void traiterEvenement(const sf::Event& evenement);
    void mettreAJour(float dt);
    void dessiner();

    void rendre(float secondes);                        // runs frames without waiting (used by --capture)
    void photographier(const std::string& chemin);

public:
    int demarrer();
    // Plays a scripted tour of the app and saves screenshots (developer tool).
    int capturer(const std::string& dossier);
    void fermer();
};
