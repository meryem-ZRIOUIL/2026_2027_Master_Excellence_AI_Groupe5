#pragma once

#include "dataviz/visualization/Polices.h"
#include "dataviz/visualization/ui/Bouton.h"
#include "dataviz/visualization/ui/ChampTexte.h"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

#include <functional>
#include <memory>
#include <string>
#include <vector>

class Traduction;

struct ChampDialogue
{
    std::string cleLibelle;
    std::string cleExemple;
    std::string valeurParDefaut;
};

// Small modal window asking for one to three integers (the pop-up used
// by "Insert value..." in the context menus).
class BoiteDialogue
{
private:
    const Polices& polices;
    const Traduction& traduction;

    std::string cleTitre;
    std::vector<std::string> argumentsTitre;
    std::vector<std::unique_ptr<ChampTexte>> champs;
    std::unique_ptr<Bouton> boutonOk;
    std::unique_ptr<Bouton> boutonAnnuler;
    std::function<void(const std::vector<int>&)> auValidation;

    sf::Vector2f tailleFenetre;
    sf::FloatRect rect;
    bool ouvert = false;
    float age = 0.f;
    bool erreurChampManquant = false;
    bool validationDemandee = false;

    void disposer();
    void valider();
    void executerValidation();

public:
    BoiteDialogue(const Polices& polices, const Traduction& traduction);

    void ouvrir(std::string cleDuTitre, std::vector<std::string> argumentsDuTitre,
                const std::vector<ChampDialogue>& definitions,
                std::function<void(const std::vector<int>&)> surValidation);
    void fermer();
    bool estOuvert() const;
    void setTailleFenetre(sf::Vector2f taille);

    // A modal window uses every event while it is open.
    void gererEvenement(const sf::Event& evenement);
    void mettreAJour(float dt);
    void dessiner(sf::RenderTarget& cible) const;
};
