#pragma once

#include <SFML/Graphics.hpp>

#include "dataviz/algorithms/GestionnaireAlgorithmes.h"
#include "dataviz/structures/Graph.h"

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class PanneauBFS {
public:
    enum class Action {
        Aucune,
        ChangerDepart,
        DemarrerBFS,
        DemarrerDFS,
        DemarrerDijkstra,
        LecturePause,
        Suivant
    };

    bool chargerPolice(const std::string& chemin) {
        return police.openFromFile(chemin);
    }

    void synchroniser(const Graph& graphe) {
        if (depart && graphe.rechercherSommet(*depart)) {
            return;
        }

        depart.reset();

        if (!graphe.getSommets().empty()) {
            depart = graphe.getSommets().front()->getId();
        }
    }

    std::optional<int> obtenirDepart() const {
        return depart;
    }

    void effacerParcours() {
        ordre.clear();
        distances.clear();
        fixes.clear();
        message.clear();
        actif.reset();
        total = 0;
        jouees = 0;
        page = 0;
    }

    void commencer(TypeParcoursGraphe type, std::size_t nombreEtapes) {
        effacerParcours();
        parcours = type;
        total = nombreEtapes;

        if (estDijkstra() && depart) {
            distances[*depart] = 0.0;
        }
    }

    bool estActif() const {
        return total > 0;
    }

    bool estTermine() const {
        return estActif() && jouees == total;
    }

    void noterEtape(
        std::size_t index,
        const EtapeAnimation& etape,
        const Graph& graphe
    ) {
        if (index != jouees || index >= total) {
            return;
        }

        ++jouees;

        const int id = etape.getElementId();
        actif = id;

        if (!estDijkstra()) {
            ordre.push_back(id);
            return;
        }

        const auto valeur = etape.getDistance();

        if (!valeur) {
            return;
        }

        const auto ancienne = distances.find(id);
        const std::string avant = ancienne == distances.end()
            ? "∞"
            : formaterDistance(ancienne->second);

        distances[id] = *valeur;

        const auto* sommet = graphe.rechercherSommet(id);
        const std::string nom = sommet ? sommet->getNom() : std::to_string(id);
        const std::string apres = formaterDistance(*valeur);

        if (etape.getType() == TypeEtape::VISITER) {
            fixes.insert(id);
            message = nom + " : " + apres + " (fixée)";
        } else {
            message = nom + " : " + avant + " → " + apres;
        }

        // Montrer automatiquement la ligne qui vient de changer.
        const auto& sommets = graphe.getSommets();

        for (std::size_t i = 0; i < sommets.size(); ++i) {
            if (sommets[i]->getId() == id) {
                page = i / lignesParPage;
                break;
            }
        }
    }

    Action traiterClic(sf::Vector2f point, const Graph& graphe) {
        const auto& sommets = graphe.getSommets();

        if (sommets.empty()) {
            return Action::Aucune;
        }

        if (zoneMoins().contains(point) || zonePlus().contains(point)) {
            const auto it = std::find_if(
                sommets.begin(), sommets.end(),
                [this](const auto& sommet) {
                    return depart && sommet->getId() == *depart;
                }
            );

            std::size_t index = it == sommets.end()
                ? 0
                : static_cast<std::size_t>(it - sommets.begin());

            if (zonePlus().contains(point)) {
                index = (index + 1) % sommets.size();
            } else {
                index = (index + sommets.size() - 1) % sommets.size();
            }

            const int nouveau = sommets[index]->getId();

            if (depart && *depart == nouveau) {
                return Action::Aucune;
            }

            depart = nouveau;
            return Action::ChangerDepart;
        }

        if (zoneBFS().contains(point)) {
            return Action::DemarrerBFS;
        }
        if (zoneDFS().contains(point)) {
            return Action::DemarrerDFS;
        }
        if (zoneDijkstra().contains(point)) {
            return Action::DemarrerDijkstra;
        }

        if (estActif() && !estTermine()) {
            if (zoneLecture().contains(point)) {
                return Action::LecturePause;
            }
            if (zoneSuivant().contains(point)) {
                return Action::Suivant;
            }
        }

        if (estDijkstra() && estActif()) {
            const auto pages = nombrePages(sommets.size());

            if (zonePageAvant().contains(point) && page > 0) {
                --page;
            } else if (zonePageApres().contains(point) && page + 1 < pages) {
                ++page;
            }
        }

        return Action::Aucune;
    }

    void dessiner(
        sf::RenderTarget& cible,
        const Graph& graphe,
        bool enLecture
    ) const {
        const sf::Color clair(235, 238, 250);
        const sf::Color gris(170, 179, 202);
        const sf::Color normal(43, 47, 71);
        const sf::Color inactif(30, 33, 48);
        const sf::Color selection(79, 59, 146);

        texte(cible, "ALGORITHMES", {29.f, 232.f}, 14, gris);
        texte(cible, "Sommet de départ", {29.f, 260.f}, 16, clair);

        bouton(cible, zoneMoins(), "−", normal);
        bouton(cible, zonePlus(), "+", normal);

        std::string choix = "Aucun sommet";

        if (depart) {
            if (const auto* sommet = graphe.rechercherSommet(*depart)) {
                choix = sommet->getNom() + " [" + std::to_string(*depart) + "]";
            }
        }

        texteAjuste(cible, choix, {71.f, 294.f}, 124.f, 15, clair);

        const auto couleurAlgo = [&](TypeParcoursGraphe type) {
            if (!depart) {
                return inactif;
            }
            return estActif() && parcours == type ? selection : normal;
        };

        bouton(cible, zoneBFS(), "BFS", couleurAlgo(TypeParcoursGraphe::Largeur));
        bouton(cible, zoneDFS(), "DFS", couleurAlgo(TypeParcoursGraphe::Profondeur));
        bouton(cible, zoneDijkstra(), "Dijkstra", couleurAlgo(TypeParcoursGraphe::Dijkstra));

        const auto couleurLecture = estActif() && !estTermine() ? normal : inactif;

        bouton(cible, zoneLecture(), enLecture ? "Pause" : "Lecture", couleurLecture);
        bouton(cible, zoneSuivant(), "Étape suivante", couleurLecture);

        if (!estActif()) {
            texteAjuste(
                cible,
                depart ? "Choisissez un algorithme." : "Ajoutez un sommet.",
                {29.f, 425.f}, 211.f, 14, gris
            );
            return;
        }

        const std::string progression =
            nomParcours() + (estTermine() ? " terminé  " : "  ")
            + std::to_string(jouees) + "/" + std::to_string(total);

        texteAjuste(
            cible, progression, {29.f, 423.f}, 211.f,
            15, sf::Color(125, 221, 186)
        );

        if (estDijkstra()) {
            dessinerDistances(cible, graphe);
        } else {
            dessinerOrdre(cible, graphe);
        }
    }

private:
    static constexpr std::size_t lignesParPage = 5;

    sf::Font police;
    std::optional<int> depart;
    std::optional<int> actif;

    TypeParcoursGraphe parcours = TypeParcoursGraphe::Largeur;

    std::vector<int> ordre;
    std::unordered_map<int, double> distances;
    std::unordered_set<int> fixes;

    std::size_t total = 0;
    std::size_t jouees = 0;
    std::size_t page = 0;
    std::string message;

    bool estDijkstra() const {
        return parcours == TypeParcoursGraphe::Dijkstra;
    }

    std::string nomParcours() const {
        switch (parcours) {
            case TypeParcoursGraphe::Largeur:
                return "BFS";
            case TypeParcoursGraphe::Profondeur:
                return "DFS";
            case TypeParcoursGraphe::Dijkstra:
                return "Dijkstra";
        }
        return {};
    }

    static std::size_t nombrePages(std::size_t nombre) {
        return (nombre + lignesParPage - 1) / lignesParPage;
    }

    static std::string formaterDistance(double valeur) {
        std::ostringstream flux;
        flux << std::setprecision(7) << valeur;
        return flux.str();
    }

    void dessinerDistances(sf::RenderTarget& cible, const Graph& graphe) const {
        const sf::Color clair(235, 238, 250);
        const sf::Color gris(170, 179, 202);
        const sf::Color menthe(125, 221, 186);
        const sf::Color ambre(246, 196, 105);

        texteAjuste(cible, message, {29.f, 449.f}, 211.f, 15, ambre);
        texte(cible, "Sommet", {29.f, 481.f}, 14, gris);
        texte(cible, "Distance", {154.f, 481.f}, 14, gris);

        const auto& sommets = graphe.getSommets();
        const auto debut = page * lignesParPage;
        const auto fin = std::min(debut + lignesParPage, sommets.size());

        for (std::size_t i = debut; i < fin; ++i) {
            const auto& sommet = sommets[i];
            const int id = sommet->getId();
            const float y = 507.f + 24.f * static_cast<float>(i - debut);

            const auto it = distances.find(id);
            const std::string valeur =
                it == distances.end() ? "∞" : formaterDistance(it->second);

            const bool fixe = fixes.count(id) != 0;
            const bool courant = actif && id == *actif;
            const auto couleur = fixe ? menthe : (courant ? ambre : clair);

            const std::string nom =
                sommet->getNom() + " [" + std::to_string(id) + "]";

            texteAjuste(cible, nom, {29.f, y}, 114.f, 15, couleur);
            texteAjuste(cible, valeur, {154.f, y}, 85.f, 15, couleur);
        }

        texte(cible, "Vert : distance fixée", {29.f, 631.f}, 13, menthe);

        const auto pages = nombrePages(sommets.size());

        if (pages > 1) {
            bouton(cible, zonePageAvant(), "−", sf::Color(43, 47, 71));
            bouton(cible, zonePageApres(), "+", sf::Color(43, 47, 71));

            texte(
                cible,
                "Page " + std::to_string(page + 1) + "/" + std::to_string(pages),
                {79.f, 665.f}, 14, gris
            );
        }
    }

    void dessinerOrdre(sf::RenderTarget& cible, const Graph& graphe) const {
        const sf::Color gris(170, 179, 202);
        const sf::Color clair(235, 238, 250);

        texte(cible, "ORDRE DE VISITE", {29.f, 463.f}, 14, gris);

        const auto premiere = ordre.size() > 6 ? ordre.size() - 6 : 0;
        float y = 492.f;

        if (premiere > 0) {
            texte(cible, "…", {31.f, y}, 14, gris);
            y += 20.f;
        }

        for (std::size_t i = premiere; i < ordre.size(); ++i) {
            if (const auto* sommet = graphe.rechercherSommet(ordre[i])) {
                const std::string ligne =
                    std::to_string(i + 1) + ". " + sommet->getNom()
                    + " [" + std::to_string(ordre[i]) + "]";

                texteAjuste(cible, ligne, {31.f, y}, 206.f, 15,
                            i + 1 == ordre.size() ? clair : gris);

                y += 23.f;
            }
        }
    }

    static sf::FloatRect zoneMoins() {
        return sf::FloatRect({29.f, 288.f}, {34.f, 32.f});
    }

    static sf::FloatRect zonePlus() {
        return sf::FloatRect({205.f, 288.f}, {34.f, 32.f});
    }

    static sf::FloatRect zoneBFS() {
        return sf::FloatRect({29.f, 330.f}, {56.f, 34.f});
    }

    static sf::FloatRect zoneDFS() {
        return sf::FloatRect({91.f, 330.f}, {56.f, 34.f});
    }

    static sf::FloatRect zoneDijkstra() {
        return sf::FloatRect({153.f, 330.f}, {86.f, 34.f});
    }

    static sf::FloatRect zoneLecture() {
        return sf::FloatRect({29.f, 375.f}, {78.f, 34.f});
    }

    static sf::FloatRect zoneSuivant() {
        return sf::FloatRect({114.f, 375.f}, {125.f, 34.f});
    }

    static sf::FloatRect zonePageAvant() {
        return sf::FloatRect({29.f, 659.f}, {34.f, 30.f});
    }

    static sf::FloatRect zonePageApres() {
        return sf::FloatRect({205.f, 659.f}, {34.f, 30.f});
    }

    static sf::String utf8(const std::string& contenu) {
        return sf::String::fromUtf8(contenu.begin(), contenu.end());
    }

    void texte(
        sf::RenderTarget& cible,
        const std::string& contenu,
        sf::Vector2f position,
        unsigned int taille,
        sf::Color couleur
    ) const {
        sf::Text label(police, utf8(contenu), taille);
        label.setPosition(position);
        label.setFillColor(couleur);
        cible.draw(label);
    }

    void texteAjuste(
        sf::RenderTarget& cible,
        const std::string& contenu,
        sf::Vector2f position,
        float largeurMax,
        unsigned int taille,
        sf::Color couleur
    ) const {
        sf::String chaine = utf8(contenu);
        sf::Text label(police, chaine, taille);

        while (label.getLocalBounds().size.x > largeurMax &&
               chaine.getSize() > 1) {
            chaine.erase(chaine.getSize() - 1, 1);
            label.setString(chaine + utf8("…"));
        }

        label.setPosition(position);
        label.setFillColor(couleur);
        cible.draw(label);
    }

    void bouton(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        const std::string& contenu,
        sf::Color couleur
    ) const {
        sf::RectangleShape forme(zone.size);
        forme.setPosition(zone.position);
        forme.setFillColor(couleur);
        cible.draw(forme);

        texte(cible, contenu,
              {zone.position.x + 7.f, zone.position.y + 6.f},
              15, sf::Color(235, 238, 250));
    }
};