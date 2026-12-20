#include "dataviz/application/Interface.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <locale>
#include <sstream>
#include <string>
#include <system_error>

namespace {

using Operation = TypeOperationGraph;

constexpr std::array<Operation, 4> operations = {
    Operation::AjouterSommet,
    Operation::AjouterArete,
    Operation::SupprimerSommet,
    Operation::SupprimerArete
};

const std::array<std::string, 4> nomsOperations = {
    "+ Sommet",
    "+ Arête",
    "− Sommet",
    "− Arête"
};

const sf::Color fondPanneau(18, 22, 38);
const sf::Color bordure(48, 53, 78);
const sf::Color clair(235, 238, 250);
const sf::Color discret(166, 175, 198);
const sf::Color violet(79, 59, 146);
const sf::Color vert(32, 109, 99);
const sf::Color rouge(139, 55, 72);

std::string nettoyer(const std::string& texte) {
    const auto debut = texte.find_first_not_of(" \t\r\n");

    if (debut == std::string::npos) {
        return {};
    }

    const auto fin = texte.find_last_not_of(" \t\r\n");
    return texte.substr(debut, fin - debut + 1);
}

bool lireEntier(const std::string& texte, int& resultat) {
    const std::string valeur = nettoyer(texte);

    if (valeur.empty()) {
        return false;
    }

    const char* debut = valeur.data();
    const char* fin = debut + valeur.size();

    const auto lecture = std::from_chars(debut, fin, resultat);

    return lecture.ec == std::errc{} && lecture.ptr == fin;
}

bool lirePoids(const std::string& texte, float& resultat) {
    std::string valeur = nettoyer(texte);

    if (valeur.empty()) {
        return false;
    }

    std::replace(valeur.begin(), valeur.end(), ',', '.');

    std::istringstream flux(valeur);
    flux.imbue(std::locale::classic());
    flux >> std::noskipws >> resultat;

    return !flux.fail()
        && flux.eof()
        && std::isfinite(resultat)
        && resultat >= 0.f;
}

} // namespace

bool Interface::chargerPolice(const std::string& chemin) {
    return police.openFromFile(chemin);
}

TypeStructureInterface Interface::obtenirStructureSelectionnee() const {
    return structure;
}

bool Interface::validationDemandee() const {
    return demandeValidation;
}

std::string Interface::versUtf8(const sf::String& valeur) {
    const auto octets = valeur.toUtf8();
    return std::string(octets.begin(), octets.end());
}

sf::String Interface::depuisUtf8(const std::string& valeur) {
    return sf::String::fromUtf8(valeur.begin(), valeur.end());
}

// Positions communes au dessin et aux clics

float Interface::originePanneau(sf::Vector2u dimensions) {
    return static_cast<float>(dimensions.x) - 291.f;
}

sf::FloatRect Interface::zoneOperation(
    sf::Vector2u dimensions,
    int index
) {
    const float x = originePanneau(dimensions) + 16.f;
    const float colonne = static_cast<float>(index % 2);
    const float ligne = static_cast<float>(index / 2);

    return sf::FloatRect(
        {x + colonne * 124.f, 265.f + ligne * 40.f},
        {118.f, 33.f}
    );
}

sf::FloatRect Interface::zoneChamp(
    sf::Vector2u dimensions,
    int index
) {
    return sf::FloatRect(
        {
            originePanneau(dimensions) + 16.f,
            369.f + static_cast<float>(index) * 63.f
        },
        {242.f, 34.f}
    );
}

sf::FloatRect Interface::zoneValidation(sf::Vector2u dimensions) const {
    return sf::FloatRect(
        {
            originePanneau(dimensions) + 16.f,
            359.f + static_cast<float>(nombreChamps()) * 63.f
        },
        {242.f, 36.f}
    );
}

// Definition des formulaires

int Interface::nombreChamps() const {
    switch (operation) {
        case Operation::AjouterSommet:
        case Operation::SupprimerArete:
            return 2;

        case Operation::AjouterArete:
            return 3;

        case Operation::SupprimerSommet:
            return 1;
    }

    return 0;
}

std::string Interface::etiquetteChamp(int index) const {
    if (operation == Operation::AjouterSommet) {
        return index == 0 ? "Identifiant du sommet" : "Nom du sommet";
    }

    if (operation == Operation::SupprimerSommet) {
        return "Identifiant du sommet";
    }

    if (index == 0) {
        return "Source (ID)";
    }

    if (index == 1) {
        return "Destination (ID)";
    }

    return "Poids";
}

std::string Interface::exempleChamp(int index) const {
    if (operation == Operation::AjouterSommet) {
        return index == 0 ? "Ex. 6" : "Ex. F";
    }

    if (operation == Operation::SupprimerSommet) {
        return "Ex. 6";
    }

    if (index == 0) {
        return "Ex. 2";
    }

    if (index == 1) {
        return "Ex. 6";
    }

    return "Ex. 3,5";
}

std::string Interface::texteBoutonValidation() const {
    switch (operation) {
        case Operation::AjouterSommet:
            return "Ajouter le sommet";
        case Operation::AjouterArete:
            return "Ajouter l’arête";
        case Operation::SupprimerSommet:
            return "Supprimer le sommet";
        case Operation::SupprimerArete:
            return "Supprimer l’arête";
    }

    return "Valider";
}

void Interface::selectionnerOperation(Operation nouvelleOperation) {
    operation = nouvelleOperation;

    for (auto& champ : champs) {
        champ.clear();
    }

    champActif = 0;
    demandeValidation = false;
    statut.clear();
    statutSucces = true;
}

// Clics, clavier et validation

bool Interface::traiterClic(
    sf::Vector2i position,
    sf::Vector2u dimensions
) {
    const sf::Vector2f point(
        static_cast<float>(position.x),
        static_cast<float>(position.y)
    );

    const sf::FloatRect choixGraph({25.f, 125.f}, {215.f, 38.f});
    const sf::FloatRect choixArbre({25.f, 170.f}, {215.f, 38.f});

    if (choixGraph.contains(point) || choixArbre.contains(point)) {
        const auto choix = choixGraph.contains(point)
            ? TypeStructureInterface::Graph
            : TypeStructureInterface::Arbre;

        if (choix == structure) {
            return false;
        }

        structure = choix;
        selectionnerOperation(Operation::AjouterSommet);
        return true;
    }

    if (structure != TypeStructureInterface::Graph) {
        return false;
    }

    for (int i = 0; i < 4; ++i) {
        if (zoneOperation(dimensions, i).contains(point)) {
            selectionnerOperation(operations[i]);
            return false;
        }
    }

    for (int i = 0; i < nombreChamps(); ++i) {
        if (zoneChamp(dimensions, i).contains(point)) {
            champActif = i;
            return false;
        }
    }

    if (zoneValidation(dimensions).contains(point)) {
        demandeValidation = true;
        return false;
    }

    champActif = -1;
    return false;
}

void Interface::traiterTexte(char32_t caractere) {
    if (structure != TypeStructureInterface::Graph ||
        champActif < 0 || champActif >= nombreChamps()) {
        return;
    }

    sf::String& champ = champs[champActif];

    if (caractere == U'\b') {
        if (!champ.isEmpty()) {
            champ.erase(champ.getSize() - 1, 1);
        }
        return;
    }

    const bool champNom =
        operation == Operation::AjouterSommet && champActif == 1;

    if (caractere < U' ' || caractere == 127) {
        return;
    }

    if (champ.getSize() >= (champNom ? 18u : 20u)) {
        return;
    }

    champ += sf::String(caractere);
}

void Interface::champSuivant() {
    if (structure == TypeStructureInterface::Graph) {
        champActif = (champActif + 1) % nombreChamps();
    }
}

bool Interface::lireCommandeGraph(CommandeGraph& commande) {
    demandeValidation = false;

    if (structure != TypeStructureInterface::Graph) {
        return false;
    }

    commande = {};
    commande.operation = operation;

    if (!lireEntier(versUtf8(champs[0]), commande.source)) {
        terminerCommande("Identifiant entier requis.", false);
        champActif = 0;
        return false;
    }

    if (operation == Operation::AjouterSommet) {
        commande.nom = nettoyer(versUtf8(champs[1]));

        if (commande.nom.empty()) {
            terminerCommande("Saisissez le nom du sommet.", false);
            champActif = 1;
            return false;
        }
    }

    if (operation == Operation::AjouterArete ||
        operation == Operation::SupprimerArete) {
        if (!lireEntier(versUtf8(champs[1]), commande.destination)) {
            terminerCommande("Destination entière requise.", false);
            champActif = 1;
            return false;
        }
    }

    if (operation == Operation::AjouterArete &&
        !lirePoids(versUtf8(champs[2]), commande.poids)) {
        terminerCommande("Poids fini et positif ou nul requis.", false);
        champActif = 2;
        return false;
    }

    return true;
}

void Interface::terminerCommande(
    const std::string& message,
    bool succes
) {
    statut = message;
    statutSucces = succes;

    if (succes) {
        for (auto& champ : champs) {
            champ.clear();
        }
        champActif = 0;
    }
}

// Dessin

void Interface::rectangle(
    sf::RenderTarget& cible,
    const sf::FloatRect& zone,
    sf::Color couleur,
    sf::Color couleurBordure
) const {
    sf::RectangleShape forme(zone.size);
    forme.setPosition(zone.position);
    forme.setFillColor(couleur);
    forme.setOutlineThickness(1.f);
    forme.setOutlineColor(couleurBordure);
    cible.draw(forme);
}

void Interface::texte(
    sf::RenderTarget& cible,
    const std::string& contenu,
    sf::Vector2f position,
    unsigned int taille,
    sf::Color couleur
) const {
    sf::Text label(police, depuisUtf8(contenu), taille);
    label.setPosition(position);
    label.setFillColor(couleur);
    cible.draw(label);
}

void Interface::bouton(
    sf::RenderTarget& cible,
    const sf::FloatRect& zone,
    const std::string& contenu,
    sf::Color couleur
) const {
    rectangle(cible, zone, couleur);
    texte(
        cible, contenu,
        {zone.position.x + 10.f, zone.position.y + 6.f},
        15, clair
    );
}

void Interface::dessinerFormulaire(sf::RenderTarget& cible) const {
    const auto dimensions = cible.getSize();
    const float x = originePanneau(dimensions) + 16.f;

    texte(cible, "GRAPHE ORIENTÉ", {x, 190.f}, 14, discret);
    texte(cible, "Sommets et arêtes", {x, 219.f}, 21, clair);

    for (int i = 0; i < 4; ++i) {
        const sf::Color couleur = operations[i] == operation
            ? violet : sf::Color(40, 44, 68);

        bouton(cible, zoneOperation(dimensions, i), nomsOperations[i], couleur);
    }

    for (int i = 0; i < nombreChamps(); ++i) {
        const auto zone = zoneChamp(dimensions, i);

        texte(
            cible, etiquetteChamp(i),
            {zone.position.x, zone.position.y - 22.f}, 14, discret
        );

        rectangle(
            cible, zone, sf::Color(11, 15, 28),
            champActif == i ? sf::Color(157, 129, 248) : bordure
        );

        const bool vide = champs[i].isEmpty();

        texte(
            cible, vide ? exempleChamp(i) : versUtf8(champs[i]),
            {zone.position.x + 9.f, zone.position.y + 5.f},
            16, vide ? discret : clair
        );
    }

    const bool suppression =
        operation == Operation::SupprimerSommet ||
        operation == Operation::SupprimerArete;

    const auto valider = zoneValidation(dimensions);

    bouton(
        cible, valider, texteBoutonValidation(),
        suppression ? rouge : vert
    );

    texte(
        cible, statut,
        {x, valider.position.y + 47.f}, 13,
        statutSucces ? sf::Color(125, 221, 186) : sf::Color(255, 157, 150)
    );
}

void Interface::dessiner(sf::RenderTarget& cible) const {
    const auto dimensions = cible.getSize();
    const float largeur = static_cast<float>(dimensions.x);
    const float hauteur = static_cast<float>(dimensions.y);

    rectangle(
        cible, sf::FloatRect({0.f, 0.f}, {largeur, 64.f}),
        sf::Color(12, 15, 27)
    );

    texte(cible, "DataVizUIT", {24.f, 15.f}, 27, clair);

    if (hauteur <= 200.f || largeur <= 600.f) {
        return;
    }

    rectangle(
        cible, sf::FloatRect({16.f, 80.f}, {245.f, hauteur - 96.f}),
        fondPanneau, bordure
    );

    texte(cible, "STRUCTURES", {29.f, 96.f}, 14, discret);

    const bool graph = structure == TypeStructureInterface::Graph;

    bouton(cible, sf::FloatRect({25.f, 125.f}, {215.f, 38.f}),
           "Graphe", graph ? violet : fondPanneau);

    bouton(cible, sf::FloatRect({25.f, 170.f}, {215.f, 38.f}),
           "Arbre binaire", graph ? fondPanneau : violet);

    texte(
        cible, graph ? "Graphe orienté pondéré" : "Arbre binaire de recherche",
        {275.f, 88.f}, 26, clair
    );

    rectangle(
        cible,
        sf::FloatRect(
            {originePanneau(dimensions), 170.f},
            {275.f, hauteur - 190.f}
        ),
        fondPanneau, bordure
    );

    if (graph) {
        dessinerFormulaire(cible);
    } else {
        const float x = originePanneau(dimensions) + 16.f;
        texte(cible, "OPÉRATIONS", {x, 190.f}, 14, discret);
        texte(cible, "Arbre binaire", {x, 219.f}, 21, clair);
    }

    const float largeurBas = largeur - 582.f;

    if (largeurBas > 0.f && hauteur >= 500.f) {
        rectangle(
            cible,
            sf::FloatRect({275.f, hauteur - 156.f}, {largeurBas, 135.f}),
            fondPanneau, bordure
        );

        texte(
            cible, graph ? "ÉDITION DU GRAPHE" : "LECTURE",
            {292.f, hauteur - 139.f}, 14, discret
        );

        if (graph) {
            texte(cible, "Tab : champ suivant",
                  {292.f, hauteur - 102.f}, 15, clair);
            texte(cible, "Entrée : valider",
                  {292.f, hauteur - 76.f}, 15, clair);
        } else {
            texte(cible, "P : pause     Espace : reprendre",
                  {292.f, hauteur - 102.f}, 15, clair);
            texte(cible, "Flèche droite : étape suivante",
                  {292.f, hauteur - 76.f}, 15, clair);
        }
    }
}