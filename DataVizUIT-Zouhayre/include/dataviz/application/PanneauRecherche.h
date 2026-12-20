#pragma once

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <optional>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

class PanneauRecherche {
public:
    enum class Action {
        Aucune,
        Rechercher,
        Inserer,
        Supprimer,
        ParcoursInfixe
    };

    bool chargerPolice(const std::string& chemin) {
        return police.openFromFile(chemin);
    }

    void reinitialiser() {
        saisie.clear();
        champActif = true;
        terminerAffichageParcours();
        definirMessage("Choisissez une opération sur l’arbre.");
    }

    void definirValeur(int valeur) {
        saisie = std::to_string(valeur);
    }

    void definirMessage(const std::string& texte) {
        message = texte;
        afficherErreur = false;
    }

    void commencerAffichageParcours(std::vector<int> ordre) {
        ordreParcours = std::move(ordre);
        nombreVisite = 0;
        parcoursActif = true;
    }

    void terminerAffichageParcours() {
        parcoursActif = false;
        nombreVisite = 0;
        ordreParcours.clear();
    }

    void afficherProgression(std::size_t nombre) {
        nombreVisite = std::min(nombre, ordreParcours.size());
    }

    Action traiterClic(sf::Vector2f position, sf::Vector2u dimensions) {
        champActif = zoneChamp(dimensions).contains(position);

        if (zoneRecherche(dimensions).contains(position)) {
            return Action::Rechercher;
        }

        if (zoneInsertion(dimensions).contains(position)) {
            return Action::Inserer;
        }

        if (zoneSuppression(dimensions).contains(position)) {
            return Action::Supprimer;
        }

        if (zoneParcours(dimensions).contains(position)) {
            return Action::ParcoursInfixe;
        }

        return Action::Aucune;
    }

    void traiterTexte(char32_t caractere) {
        if (!champActif) {
            return;
        }

        if (caractere == U'\b') {
            if (!saisie.empty()) {
                saisie.pop_back();
            }
            return;
        }

        if (saisie.size() >= 11) {
            return;
        }

        if (caractere >= U'0' && caractere <= U'9') {
            saisie.push_back(static_cast<char>(caractere));
        } else if (caractere == U'-' && saisie.empty()) {
            saisie.push_back('-');
        }
    }

    std::optional<int> lireValeur() {
        int valeur = 0;
        const char* debut = saisie.data();
        const char* fin = debut + saisie.size();
        const auto lecture = std::from_chars(debut, fin, valeur);

        if (lecture.ec != std::errc{} || lecture.ptr != fin) {
            champActif = true;
            afficherErreur = true;
            message = "Entrez un entier entre -2147483648 et 2147483647.";
            return std::nullopt;
        }

        afficherErreur = false;
        return valeur;
    }

    void dessiner(sf::RenderTarget& cible) const {
        const auto dimensions = cible.getSize();
        const float x = gauche(dimensions);

        const sf::Color fond(18, 22, 38);
        const sf::Color clair(235, 238, 250);
        const sf::Color secondaire(170, 179, 202);

        // Recouvre l'ancienne zone de statut du panneau droit.
        const float hauteurDisponible =
            static_cast<float>(dimensions.y) - 285.f;

        if (hauteurDisponible > 0.f) {
            rectangle(
                cible,
                sf::FloatRect({x - 1.f, 265.f}, {245.f, hauteurDisponible}),
                fond
            );
        }

        texte(cible, "VALEUR", {x, 278.f}, 14, secondaire);

        const auto champ = zoneChamp(dimensions);

        rectangle(
            cible, champ, sf::Color(11, 15, 28),
            champActif ? sf::Color(153, 128, 255) : sf::Color(68, 76, 100)
        );

        texte(
            cible, saisie.empty() ? "Ex. 50" : saisie,
            {champ.position.x + 12.f, champ.position.y + 7.f},
            18, saisie.empty() ? secondaire : clair
        );

        bouton(cible, zoneRecherche(dimensions), "Rechercher",
               sf::Color(75, 55, 145));

        bouton(cible, zoneInsertion(dimensions), "Insérer",
               sf::Color(32, 109, 99));

        bouton(cible, zoneSuppression(dimensions), "Supprimer",
               sf::Color(140, 56, 72));

        bouton(cible, zoneParcours(dimensions), "Parcours infixe",
               sf::Color(45, 75, 127));

        texte(cible, "SUIVI DE L’OPÉRATION", {x, 507.f}, 14, secondaire);

        const float finMessage = texteMultiligne(
            cible, message, {x, 533.f}, 239.f,
            afficherErreur ? sf::Color(255, 153, 144) : clair
        );

        if (parcoursActif && nombreVisite > 0) {
            const float yOrdre = finMessage + 12.f;

            texte(
                cible, "ORDRE DE VISITE",
                {x, yOrdre}, 14, sf::Color(108, 211, 188)
            );

            texteMultiligne(
                cible, ordreVisible(), {x, yOrdre + 24.f}, 239.f, clair
            );
        }
    }

private:
    sf::Font police;
    std::string saisie;
    std::string message;

    bool champActif = true;
    bool afficherErreur = false;

    bool parcoursActif = false;
    std::vector<int> ordreParcours;
    std::size_t nombreVisite = 0;

    std::string ordreVisible() const {
        // Limite l'affichage aux dernieres valeurs sur un grand arbre.
        constexpr std::size_t maximumVisible = 10;
        const std::size_t debut =
            nombreVisite > maximumVisible ? nombreVisite - maximumVisible : 0;

        std::string resultat = debut > 0 ? "… " : "";

        for (std::size_t i = debut; i < nombreVisite; ++i) {
            if (i > debut) {
                resultat += ", ";
            }

            resultat += std::to_string(ordreParcours[i]);
        }

        return resultat;
    }

    static float gauche(sf::Vector2u dimensions) {
        return static_cast<float>(dimensions.x) - 275.f;
    }

    static sf::FloatRect zoneChamp(sf::Vector2u dimensions) {
        return sf::FloatRect({gauche(dimensions), 305.f}, {243.f, 38.f});
    }

    static sf::FloatRect zoneRecherche(sf::Vector2u dimensions) {
        return sf::FloatRect({gauche(dimensions), 351.f}, {243.f, 36.f});
    }

    static sf::FloatRect zoneInsertion(sf::Vector2u dimensions) {
        return sf::FloatRect({gauche(dimensions), 395.f}, {117.f, 36.f});
    }

    static sf::FloatRect zoneSuppression(sf::Vector2u dimensions) {
        return sf::FloatRect(
            {gauche(dimensions) + 125.f, 395.f}, {118.f, 36.f}
        );
    }

    static sf::FloatRect zoneParcours(sf::Vector2u dimensions) {
        return sf::FloatRect({gauche(dimensions), 439.f}, {243.f, 36.f});
    }

    static sf::String utf8(const std::string& valeur) {
        return sf::String::fromUtf8(valeur.begin(), valeur.end());
    }

    static void rectangle(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        sf::Color fond,
        sf::Color bordure = sf::Color::Transparent
    ) {
        sf::RectangleShape forme(zone.size);
        forme.setPosition(zone.position);
        forme.setFillColor(fond);
        forme.setOutlineColor(bordure);
        forme.setOutlineThickness(1.f);
        cible.draw(forme);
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

    void bouton(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        const std::string& nom,
        sf::Color couleur
    ) const {
        rectangle(cible, zone, couleur);

        texte(
            cible, nom,
            {zone.position.x + 12.f, zone.position.y + 7.f},
            16, sf::Color::White
        );
    }

    float texteMultiligne(
        sf::RenderTarget& cible,
        const std::string& contenu,
        sf::Vector2f position,
        float largeurMax,
        sf::Color couleur
    ) const {
        std::string ligne;
        std::size_t debut = 0;

        while (debut < contenu.size()) {
            const auto espace = contenu.find(' ', debut);
            const std::string mot = contenu.substr(debut, espace - debut);
            const std::string essai = ligne.empty() ? mot : ligne + " " + mot;

            sf::Text mesure(police, utf8(essai), 15);

            if (!ligne.empty() && mesure.getLocalBounds().size.x > largeurMax) {
                texte(cible, ligne, position, 15, couleur);
                position.y += 22.f;
                ligne = mot;
            } else {
                ligne = essai;
            }

            if (espace == std::string::npos) {
                break;
            }

            debut = espace + 1;
        }

        if (!ligne.empty()) {
            texte(cible, ligne, position, 15, couleur);
            position.y += 22.f;
        }

        return position.y;
    }
};