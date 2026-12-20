#pragma once

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <string>
#include <vector>

#include "dataviz/application/Controleur.h"

class Application {
public:

    Application() = default;

    void executer();

private:

    // ==========================================
    // 1. Structures disponibles
    // ==========================================

    enum class Structure {
        Graphe,
        Arbre
    };

    // ==========================================
    // 2. Actions disponibles
    // ==========================================

    enum class Action {

        AfficherGraphe,
        AfficherArbre,

        InsererValeur,
        SupprimerValeur,
        RechercherValeur,

        ParcoursInfixe,
        ParcoursPrefixe,
        ParcoursPostfixe,

        AjouterSommet,
        SupprimerSommet,
        RechercherSommet,

        AjouterArete,
        SupprimerArete,

        LancerBFS,
        LancerDFS,
        LancerDijkstra,

        Lire,
        Pause,
        EtapeSuivante,
        Arreter
    };

    // ==========================================
    // 3. Champs de saisie
    // ==========================================

    enum class Champ {

        Aucun,
        ValeurArbre,

        IdSommet,
        NomSommet,
        RechercheSommet,

        SourceArete,
        DestinationArete,
        PoidsArete
    };

    // ==========================================
    // 4. Boutons
    // ==========================================

    struct Bouton {

        Action action;

        sf::FloatRect zone;

        std::string libelle;

        bool actif = true;
    };

    // ==========================================
    // 5. Champs graphiques
    // ==========================================

    struct ChampSaisie {

        Champ champ;

        sf::FloatRect zone;

        std::string libelle;
    };

    // ==========================================
    // 6. Composants SFML
    // ==========================================

    sf::RenderWindow fenetre;

    sf::Clock horloge;

    sf::Font police;

    sf::View vueInterface;

    Controleur controleur;

    // ==========================================
    // 7. Etat de l'application
    // ==========================================

    Structure structureActive =
        Structure::Graphe;

    Champ champActif =
        Champ::Aucun;

    // ==========================================
    // 8. Valeurs de saisie
    // ==========================================

    std::string valeurArbre;

    std::string idSommet;

    std::string nomSommet;

    std::string rechercheSommet;

    std::string sourceArete;

    std::string destinationArete;

    std::string poidsArete = "1";

    // ==========================================
    // 9. Messages et operations
    // ==========================================

    std::string operation;

    std::string message;

    bool messageErreur = false;

    // ==========================================
    // 10. Animation de l'interface
    // ==========================================

    float tempsCurseur = 0.f;

    float tempsClic = 0.f;

    Action dernierClic =
        Action::AfficherGraphe;

    // ==========================================
    // 11. Animation insertion et suppression
    // ==========================================

    bool modificationEnCours = false;

    bool insertionAttendue = false;

    int valeurAttendue = 0;

    std::size_t totalTermine = 0;

    float haloRestant = 0.f;

    void preparerModification(
        bool ajout,
        int valeur
    );

    void finaliserModification();

    // ==========================================
    // 12. Initialisation
    // ==========================================

    bool initialiser();

    void adapterVue(
        sf::Vector2u dimensions
    );

    void traiterEvenements();

    void actualiser(float deltaTemps);

    void dessiner();

    // ==========================================
    // 13. Gestion des interactions
    // ==========================================

    std::vector<Bouton>
    obtenirBoutons() const;

    std::vector<ChampSaisie>
    obtenirChamps() const;

    void traiterClic(
        sf::Vector2f position
    );

    void traiterTexte(
        char32_t caractere
    );

    void traiterTouche(
        sf::Keyboard::Key touche
    );

    std::string& obtenirTexteChamp(
        Champ champ
    );

    // ==========================================
    // 14. Gestion des actions
    // ==========================================

    void changerStructure(
        Structure structure
    );

    void executerAction(
        Action action
    );

    void executerActionArbre(
        Action action
    );

    void executerActionGraphe(
        Action action
    );

    void rechercherSommet();

    void afficherParcours(
        const std::vector<int>& valeurs
    );

    // ==========================================
    // 15. Gestion des messages
    // ==========================================

    void definirMessage(
        const std::string& texte,
        bool erreur = false
    );

    void afficherDescriptionEtape();

    // ==========================================
    // 16. Affichage graphique
    // ==========================================

    void dessinerStructure();

    void dessinerBoutons();

    void dessinerChamps();

    void dessinerLecture();
};