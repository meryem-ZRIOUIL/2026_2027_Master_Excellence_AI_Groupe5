#pragma once

#include "dataviz/application/Message.h"
#include "dataviz/application/TypeStructure.h"
#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/visualization/Interface.h"
#include "dataviz/visualization/Surbrillance.h"
#include "dataviz/visualization/Traduction.h"
#include "dataviz/visualization/Visualiseur.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

#include <map>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

class Graph;

// Receives the user's actions from the Interface, applies them to the
// active structure, then records what to highlight and which message to show.
class Controleur
{
private:
    Traduction traduction;
    std::unique_ptr<StructureDonnees> structureActive;
    TypeStructure typeActif = TypeStructure::Array;

    // Structures left when switching tab, so their content is kept.
    std::map<TypeStructure, std::unique_ptr<StructureDonnees>> structuresEnAttente;

    Visualiseur visualiseur;
    Interface interface;

    Surbrillance surbrillance;
    Message message;
    std::mt19937 generateur;

    std::optional<int> sommetDeplace;
    sf::Vector2f decalageDeplacement;

    template <typename T>
    T& structure();

    void succes(const std::string& cle, std::vector<std::string> arguments = {});
    void erreur(const std::string& cle, std::vector<std::string> arguments = {});
    void information(const std::string& cle, std::vector<std::string> arguments = {});
    void preparerOperation();

    int aleatoire(int minimum, int maximum);
    sf::Vector2f positionLibre(const Graph& graphe) const;
    void gererDeplacementSommet(const sf::Event& evenement);

public:
    Controleur(const sf::Font& police, sf::Vector2u tailleFenetre);

    void gererEvenement(const sf::Event& evenement);
    void redimensionner(sf::Vector2u taille);
    void actualiserAffichage(sf::RenderTarget& cible) const;

    void selectionnerStructure(TypeStructure type);
    TypeStructure getTypeActif() const;
    const Message& getMessage() const;
    const StructureDonnees& getStructureActive() const;
    Traduction& getTraduction();

    // Common
    void vider();
    void remplirAleatoirement();

    // Array
    bool arrayInserer(std::optional<int> indice, int valeur);
    bool arraySupprimer(int indice);
    bool arrayRechercher(int valeur);
    bool arrayLire(int indice);

    // Linked list
    bool listeInsererTete(int valeur);
    bool listeInsererQueue(int valeur);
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
    bool arbreParcoursInfixe();

    // Graph
    bool grapheAjouterSommet(int id);
    bool grapheSupprimerSommet(int id);
    bool grapheAjouterArete(int source, int destination, int poids);
    bool grapheSupprimerArete(int source, int destination);
    bool grapheBFS(int depart);
    bool grapheDFS(int depart);
    bool grapheDijkstra(int depart);
    void grapheDisposerEnCercle();

    // Reports a missing input on the status bar.
    void champManquant(const std::string& cleChamp);
};
