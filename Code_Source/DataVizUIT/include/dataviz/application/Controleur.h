#pragma once

#include "dataviz/algorithms/GestionnaireAlgorithmes.h"
#include "dataviz/animation/MoteurAnimation.h"
#include "dataviz/application/Message.h"
#include "dataviz/application/TypeStructure.h"
#include "dataviz/pedagogie/Predicteur.h"
#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/visualization/Interface.h"
#include "dataviz/visualization/PanneauLecon.h"
#include "dataviz/visualization/Polices.h"
#include "dataviz/visualization/Traduction.h"
#include "dataviz/visualization/Visualiseur.h"

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

class Graph;

// Receives the user's actions (panel buttons, mouse, menus, keyboard),
// runs the matching operation on the active structure, and hands its steps to
// the animation engine. In learning mode it also runs the lesson: code,
// variables, explanations and prediction questions.
class Controleur
{
public:
    static constexpr int LIMITE_TABLEAU = 40;
    static constexpr int LIMITE_LISTE = 20;
    static constexpr int LIMITE_PILE = 20;
    static constexpr int LIMITE_FILE = 30;
    static constexpr int LIMITE_ARBRE = 31;
    static constexpr int LIMITE_GRAPHE = 30;

private:
    Traduction& traduction;
    std::unique_ptr<StructureDonnees> structureActive;
    TypeStructure typeActif = TypeStructure::Array;

    // Structures left when switching tab, so their content is kept.
    std::map<TypeStructure, std::unique_ptr<StructureDonnees>> structuresEnAttente;

    MoteurAnimation moteur;
    GestionnaireAlgorithmes gestionnaire;

    // Learning
    bool apprentissage = true;
    bool prediction = false;
    bool detailOperations = false;      // step by operation instead of by line
    std::optional<EtatLecon> lecon;     // set while the lesson panels are open
    Predicteur predicteur;
    bool lectureAvantQuestion = false;

    Visualiseur visualiseur;
    Interface interface;

    Message message;
    std::string cleAlgorithme;
    std::mt19937 generateur;
    std::function<void()> surAccueil;

    float temps = 0.f;
    bool etaitEnCours = false;

    // Mouse state
    std::optional<int> selection;
    struct DebutGlisse
    {
        int cle;
        sf::Vector2f point;
    };

    std::optional<DebutGlisse> debutGlisse;     // pressed, may become a drag
    std::optional<int> sommetDeplace;
    sf::Vector2f decalageDeplacement;
    std::optional<int> sourceNouvelleArete;
    float tempsDernierClic = -10.f;
    sf::Vector2f positionDernierClic;

    template <typename T>
    T& structure();

    void succes(const std::string& cle, std::vector<std::string> arguments = {});
    void erreur(const std::string& cle, std::vector<std::string> arguments = {});
    void information(const std::string& cle, std::vector<std::string> arguments = {});

    void preparerOperation();
    bool lancer(IdAlgorithme id, int a = 0, int b = 0);     // runs a traced operation
    void jouer(std::vector<EtapeAnimation> etapes, const std::string& cleNomAlgorithme = "");
    bool poserQuestion();
    void conclureQuestion(bool juste);
    void refuserReponse();
    void appliquerEtape();
    Instantane instantaneVivant() const;
    void afficherDirect(const Surbrillance& surbrillance, const std::string& cle,
                        std::vector<std::string> arguments, TypeMessage type);

    int aleatoire(int minimum, int maximum);
    int plusPetitIdLibre() const;
    sf::Vector2f positionLibre(const Graph& graphe) const;

    void gererSourisCanvas(const sf::Event& evenement);
    void gererClavier(const sf::Event& evenement);
    void suivreGlisse(sf::Vector2f point);
    void deposerGlisse();
    void annulerGlisse();
    void selectionner(std::optional<int> cle);
    void supprimerSelection();

    void demanderValeur(const std::string& cleTitre, std::vector<std::string> argumentsTitre,
                        std::function<void(int)> action, const std::string& valeurParDefaut = "");
    void ouvrirMenuContextuel(sf::Vector2f position);
    std::vector<ItemMenu> menuTableau(std::optional<int> element);
    std::vector<ItemMenu> menuListe(std::optional<int> element);
    std::vector<ItemMenu> menuPile(std::optional<int> element);
    std::vector<ItemMenu> menuFile(std::optional<int> element);
    std::vector<ItemMenu> menuArbre(std::optional<int> element);
    std::vector<ItemMenu> menuGraphe(std::optional<int> sommet, std::optional<std::pair<int, int>> arete,
                                     sf::Vector2f position);
    void ajouterSommetIci(sf::Vector2f positionEcran);
    void commencerArete(int source);
    void terminerArete(int destination);

public:
    Controleur(const Polices& polices, Traduction& traduction, sf::Vector2u tailleFenetre);

    void setSurAccueil(std::function<void()> action);
    void retourAccueil();
    void ouvrir(TypeStructure type);    // coming from the home page

    void gererEvenement(const sf::Event& evenement);
    void redimensionner(sf::Vector2u taille);
    void appliquerTheme();              // fonts changed: lay everything out again
    void mettreAJour(float dt);
    void dessiner(sf::RenderTarget& cible);
    void dessinerPopups(sf::RenderTarget& cible) const;

    void selectionnerStructure(TypeStructure type);
    TypeStructure getTypeActif() const;
    const Message& getMessage() const;
    const MoteurAnimation& getMoteur() const;
    const std::string& getCleAlgorithme() const;
    const StructureDonnees& getStructureActive() const;
    Traduction& getTraduction();
    sf::Vector2f positionElement(int cle) const;    // on screen: box corner or circle centre

    // Learning
    const std::optional<EtatLecon>& getLecon() const;
    bool estEnApprentissage() const;
    bool estEnPrediction() const;
    bool estEnDetailOperations() const;
    void basculerApprentissage();
    void basculerPrediction();
    void basculerDetail();
    void fermerLecon();
    void passerQuestion();
    void repondreCondition(bool reponse);
    void repondreLigne(int ligne);
    void repondreCible(std::optional<int> cle);     // nullopt: nullptr

    // Playback
    void basculerLecture();
    void etapeSuivante();
    void etapePrecedente();
    void terminerAnimation();
    void reglerVitesse(float vitesse);

    // Common
    void vider();
    void remplirAleatoirement();
    bool lancerAlgorithme(IdAlgorithme id, std::optional<int> parametre);

    // Array
    bool arrayInserer(std::optional<int> indice, int valeur);
    bool arraySupprimer(int indice);
    bool arrayRechercher(int valeur);
    bool arrayLire(int indice);

    bool arrayDeplacer(int origine, int destination);

    // Linked list
    bool listeDeplacer(int origine, int destination);
    bool listeInsererTete(int valeur);
    bool listeInsererQueue(int valeur);
    bool listeInsererPosition(int position, int valeur);
    bool listeSupprimer(int position);
    bool listeRechercher(int valeur);

    // Stack
    bool pileEmpiler(int valeur);
    bool pileDepiler();
    bool pileSommet();

    // Queue
    bool fileEnfiler(int valeur);
    bool fileDefiler();
    bool filePremier();

    // Binary search tree
    bool arbreInserer(int valeur);
    bool arbreSupprimer(int valeur);
    bool arbreRechercher(int valeur);

    // Graph
    bool grapheAjouterSommet(int id, std::optional<sf::Vector2f> positionLocale = std::nullopt);
    bool grapheSupprimerSommet(int id);
    bool grapheAjouterArete(int source, int destination, int poids);
    bool grapheSupprimerArete(int source, int destination);
    bool grapheModifierPoids(int source, int destination, int poids);
    void grapheDisposerEnCercle();

    // Reports a missing input on the status bar.
    void champManquant(const std::string& cleChamp);
};
