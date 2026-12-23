#pragma once

#include "dataviz/application/Message.h"
#include "dataviz/pedagogie/CodeSource.h"
#include "dataviz/pedagogie/EtatProgramme.h"
#include "dataviz/pedagogie/Predicteur.h"
#include "dataviz/visualization/Polices.h"
#include "dataviz/visualization/ui/Bouton.h"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

#include <functional>
#include <memory>
#include <string>

class Traduction;

// What the lesson shows right now. Owned by the controller.
struct EtatLecon
{
    std::string cleNom;
    CodeSource code;
    std::optional<EtatProgramme> programme;     // state after the current line
    std::optional<Question> question;           // asked about the next line
    std::optional<TexteBilingue> retour;        // reaction to the last answer
    bool retourPositif = false;
    int justes = 0;
    int posees = 0;
};

// The lesson screen around the drawing: code with the current line, variables
// and call stack on the left, explanation or question under the drawing. All
// of it reads the same step, so the parts cannot disagree.
class PanneauLecon
{
public:
    static constexpr float LARGEUR = 480.f;
    static constexpr float HAUTEUR_EXPLICATION = 124.f;

    struct Actions
    {
        std::function<void()> fermer;
        std::function<void()> basculerDetail;
        std::function<void()> basculerPrediction;
        std::function<void()> passerQuestion;
        std::function<void(bool)> repondreCondition;
        std::function<void(int)> repondreLigne;
        std::function<void()> repondreNul;
    };

private:
    const Polices& polices;
    const Traduction& traduction;
    Actions actions;

    std::unique_ptr<Bouton> boutonFermer;
    std::unique_ptr<Bouton> boutonDetail;
    std::unique_ptr<Bouton> boutonPrediction;
    std::unique_ptr<Bouton> boutonVrai;
    std::unique_ptr<Bouton> boutonFaux;
    std::unique_ptr<Bouton> boutonNul;
    std::unique_ptr<Bouton> boutonPasser;

    sf::FloatRect zoneCode;             // whole left column
    sf::FloatRect zoneExplication;
    float defilement = 0.f;             // in lines
    int ligneSurvolee = -1;
    int derniereLigne = -1;             // last line scrolled to

    struct Mesures
    {
        unsigned int police;
        float caractere;
        float ligne;
        float haut;         // top of the listing
        float hauteur;      // height given to the listing
        int visibles;
    };

    Mesures mesurer(const CodeSource& code) const;
    int ligneA(const EtatLecon& etat, sf::Vector2f point) const;

    void dessinerCode(sf::RenderTarget& cible, const EtatLecon& etat) const;
    void dessinerLigne(sf::RenderTarget& cible, const LigneCode& ligne, sf::Vector2f position, const Mesures& m,
                       bool active) const;
    void dessinerVariables(sf::RenderTarget& cible, const EtatProgramme& programme, float haut) const;
    void dessinerExplication(sf::RenderTarget& cible, const EtatLecon& etat) const;
    void dessinerQuestion(sf::RenderTarget& cible, const EtatLecon& etat) const;

public:
    PanneauLecon(const Polices& polices, const Traduction& traduction, Actions actions);

    void disposer(const sf::FloatRect& colonne, const sf::FloatRect& explication);
    void setModes(bool operations, bool prediction);
    void recommencer();     // new lesson: back to the top of the listing

    void gererEvenement(const sf::Event& evenement, const EtatLecon& etat);
    void mettreAJour(const EtatLecon& etat);
    void dessiner(sf::RenderTarget& cible, const EtatLecon& etat) const;
};
