#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>
#include <utility>

#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/animation/TypeEtape.h"

class Visualiseur {
private:

    // Police
    sf::Font police;
    bool policeChargee = false;

    // Animation
    int elementActif = -1;

    TypeEtape typeEtapeActuelle =
        TypeEtape::VISITER;

    double tempsAnimation = 0.0;

    // Cache du placement du graphe
    std::vector<int> anciensSommets;

    std::vector<std::pair<int, int>>
        anciennesAretes;

    std::vector<int> ordreOptimise;

    // Couleur selon l'animation
    sf::Color obtenirCouleurElement(
        int id
    ) const;

    // Dessin des noeuds et sommets
    void dessinerNoeudModerne(
        sf::RenderTarget& cible,
        float x,
        float y,
        const std::string& texte,
        int id,
        float rayon,
        bool arbre
    );

    // Optimisation des croisements
    void optimiserPlacement(
        const Graph& graphe
    );

public:

    Visualiseur() = default;

    ~Visualiseur() = default;

    bool chargerPolice(
        const std::string& chemin
    );

    void definirElementActif(
        int id,
        TypeEtape type
    );

    void reinitialiserSurlignage();

    void actualiser(float deltaTemps);

    void dessinerArbre(
        sf::RenderTarget& cible,
        const BinarySearchTree& arbre
    );

    void dessinerGraphe(
        sf::RenderTarget& cible,
        const Graph& graphe
    );

    int getElementActif() const;
};