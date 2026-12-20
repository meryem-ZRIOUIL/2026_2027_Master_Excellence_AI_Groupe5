#pragma once

#include "dataviz/visualization/Surbrillance.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

#include <optional>

class StructureDonnees;
class Array;
class LinkedList;
class Stack;
class Queue;
class BinarySearchTree;
class Graph;
class Traduction;

// Draws the active structure inside the canvas area. It only reads the
// structures (through const accessors) and never modifies them.
class Visualiseur
{
private:
    const sf::Font& police;
    const Traduction& traduction;
    sf::FloatRect zone;

    sf::FloatRect zoneDessin() const;   // zone minus header and legend margins

    void dessinerFond(sf::RenderTarget& cible) const;
    void dessinerEntete(sf::RenderTarget& cible, const StructureDonnees& structure) const;
    void dessinerLegende(sf::RenderTarget& cible) const;
    void dessinerMessageVide(sf::RenderTarget& cible) const;

public:
    static constexpr float RAYON_SOMMET = 24.f;

    Visualiseur(const sf::Font& police, const Traduction& traduction);

    void setZone(const sf::FloatRect& nouvelleZone);
    sf::FloatRect getZone() const;

    void dessiner(sf::RenderTarget& cible, const StructureDonnees& structure,
                  const Surbrillance& surbrillance) const;

    void dessinerArray(sf::RenderTarget& cible, const Array& tableau, const Surbrillance& s) const;
    void dessinerListe(sf::RenderTarget& cible, const LinkedList& liste, const Surbrillance& s) const;
    void dessinerPile(sf::RenderTarget& cible, const Stack& pile, const Surbrillance& s) const;
    void dessinerFile(sf::RenderTarget& cible, const Queue& file, const Surbrillance& s) const;
    void dessinerArbre(sf::RenderTarget& cible, const BinarySearchTree& arbre, const Surbrillance& s) const;
    void dessinerGraphe(sf::RenderTarget& cible, const Graph& graphe, const Surbrillance& s) const;

    // Graph vertices are stored in canvas-local coordinates.
    sf::Vector2f versLocal(sf::Vector2f pointEcran) const;
    sf::Vector2f limiterAuCanvas(sf::Vector2f pointLocal) const;
    std::optional<int> sommetALaPosition(const Graph& graphe, sf::Vector2f pointEcran) const;
};
