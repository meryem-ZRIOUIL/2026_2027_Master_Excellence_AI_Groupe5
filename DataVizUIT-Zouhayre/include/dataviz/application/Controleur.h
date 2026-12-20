#pragma once

#include <SFML/Graphics.hpp>

#include <memory>
#include <string>
#include <vector>

#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/algorithms/GestionnaireAlgorithmes.h"
#include "dataviz/animation/MoteurAnimation.h"
#include "dataviz/visualization/Visualiseur.h"

class Controleur {
private:
    std::unique_ptr<StructureDonnees> structureActive;

    Visualiseur visualiseur;
    GestionnaireAlgorithmes gestionnaireAlgorithmes;
    MoteurAnimation moteurAnimation;

    bool afficherEtapeCourante = false;

    void reinitialiserApresModification();
    void chargerAnimationCourante();

public:
    Controleur() = default;
    ~Controleur() = default;

    // Structure active
    void definirStructure(std::unique_ptr<StructureDonnees> structure);
    const StructureDonnees* obtenirStructure() const;

    // Arbre binaire de recherche
    bool insererDansArbre(int valeur);
    bool supprimerDansArbre(int valeur);
    bool rechercherDansArbre(int valeur);

    std::vector<int> obtenirParcoursInfixe() const;
    std::vector<int> obtenirParcoursPrefixe() const;
    std::vector<int> obtenirParcoursPostfixe() const;

    // Sommets et arêtes du graphe
    bool ajouterSommet(int id, const std::string& nom);
    bool supprimerSommet(int id);

    bool ajouterArete(int source, int destination, float poids = 1.0f);
    bool supprimerArete(int source, int destination);

    // Algorithmes
    void executerAlgorithme(const std::string& nom);

    // Commandes de lecture de l'animation
    void demarrerAnimation();
    void mettreEnPause();
    void etapeSuivante();
    void arreterAnimation();
    void reglerVitesse(float vitesse);

    // Mise à jour et dessin
    void actualiser(float deltaTemps);
    void dessiner(sf::RenderTarget& cible);
    void dessinerDansVue(sf::RenderTarget& cible);

    // Accès aux composants
    Visualiseur& obtenirVisualiseur();
    MoteurAnimation& obtenirMoteurAnimation();
};