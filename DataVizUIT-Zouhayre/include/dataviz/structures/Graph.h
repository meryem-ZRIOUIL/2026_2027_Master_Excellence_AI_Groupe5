#pragma once

#include "dataviz/structures/StructureDonnees.h"
#include "dataviz/structures/Sommet.h"
#include "dataviz/structures/Arete.h"

#include <memory>
#include <string>
#include <vector>

class Graph : public StructureDonnees {
private:

    // Le graphe possede ses sommets et ses aretes
    std::vector<std::unique_ptr<Sommet>> sommets;

    std::vector<std::unique_ptr<Arete>> aretes;

public:

    // Constructeur et destructeur
    Graph() = default;

    ~Graph() override = default;

    // =================================================
    // 1. Gestion des sommets
    // =================================================

    // Ajouter un sommet avec un nom personnalise
    bool ajouterSommet(
        int id,
        const std::string& nom,
        float x = 0.0f,
        float y = 0.0f
    );

    // Ajouter un sommet avec un nom automatique
    bool ajouterSommet(
        int id,
        float x = 0.0f,
        float y = 0.0f
    );

    // Recherche avec possibilite de modification
    Sommet* rechercherSommet(int id);

    // Recherche en lecture seule
    const Sommet* rechercherSommet(int id) const;

    // Modifier la position d'un sommet
    bool deplacerSommet(
        int id,
        float x,
        float y
    );

    // Supprimer un sommet et ses aretes
    bool supprimerSommet(int id);

    // =================================================
    // 2. Gestion des aretes
    // =================================================

    bool ajouterArete(
        int idSource,
        int idDestination,
        float poids = 1.0f
    );

    bool supprimerArete(
        int idSource,
        int idDestination
    );

    // =================================================
    // 3. Gestion des voisins
    // =================================================

    std::vector<Sommet*> obtenirVoisins(
        int id
    ) const;

    // =================================================
    // 4. Acces aux collections
    // =================================================

    const std::vector<std::unique_ptr<Sommet>>&
    getSommets() const;

    const std::vector<std::unique_ptr<Arete>>&
    getAretes() const;

    int getNombreAretes() const;

    // =================================================
    // 5. Reinitialisation
    // =================================================

    void vider() override;
};