#pragma once

#include <SFML/Graphics.hpp>

#include <array>
#include <cstddef>
#include <string>

enum class TypeStructureInterface {
    Graph,
    Arbre
};

enum class TypeOperationGraph {
    AjouterSommet,
    AjouterArete,
    SupprimerSommet,
    SupprimerArete
};

class Interface {
public:
    struct CommandeGraph {
        TypeOperationGraph operation;
        int source = 0;
        int destination = 0;
        float poids = 0.f;
        std::string nom;
    };

    bool chargerPolice(const std::string& chemin);
    void dessiner(sf::RenderTarget& cible) const;

    // Retourne true uniquement si l'utilisateur change de structure.
    bool traiterClic(sf::Vector2i position, sf::Vector2u dimensions);
    void traiterTexte(char32_t caractere);
    void champSuivant();

    bool validationDemandee() const;
    bool lireCommandeGraph(CommandeGraph& commande);
    void terminerCommande(const std::string& message, bool succes);

    TypeStructureInterface obtenirStructureSelectionnee() const;

private:
    sf::Font police;

    TypeStructureInterface structure = TypeStructureInterface::Graph;
    TypeOperationGraph operation = TypeOperationGraph::AjouterSommet;

    std::array<sf::String, 3> champs{};
    int champActif = 0;

    bool demandeValidation = false;
    bool statutSucces = true;
    std::string statut;

    void selectionnerOperation(TypeOperationGraph nouvelleOperation);

    int nombreChamps() const;
    std::string etiquetteChamp(int index) const;
    std::string exempleChamp(int index) const;
    std::string texteBoutonValidation() const;

    static float originePanneau(sf::Vector2u dimensions);
    static sf::FloatRect zoneOperation(sf::Vector2u dimensions, int index);
    static sf::FloatRect zoneChamp(sf::Vector2u dimensions, int index);
    sf::FloatRect zoneValidation(sf::Vector2u dimensions) const;

    static std::string versUtf8(const sf::String& valeur);
    static sf::String depuisUtf8(const std::string& valeur);

    void rectangle(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        sf::Color couleur,
        sf::Color bordure = sf::Color::Transparent
    ) const;

    void texte(
        sf::RenderTarget& cible,
        const std::string& contenu,
        sf::Vector2f position,
        unsigned int taille,
        sf::Color couleur
    ) const;

    void bouton(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        const std::string& contenu,
        sf::Color couleur
    ) const;

    void dessinerFormulaire(sf::RenderTarget& cible) const;
};