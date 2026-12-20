#include "dataviz/animation/EtapeAnimation.h"
#include "dataviz/animation/TypeEtape.h"
#include "dataviz/application/Application.h"

#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"

#include <algorithm>
#include <fstream>
#include <charconv>
#include <cmath>
#include <exception>
#include <iostream>
#include <locale>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

// Dimensions logiques de l'interface.
constexpr float LARGEUR = 1280.f;
constexpr float HAUTEUR = 800.f;

constexpr float SCENE_X = 338.f;
constexpr float SCENE_Y = 132.f;
constexpr float INSPECTEUR = 284.f;
constexpr float MARGE = 18.f;

sf::FloatRect scene(sf::Vector2f taille) {
    return {{SCENE_X, SCENE_Y},
            {taille.x - SCENE_X - INSPECTEUR - 2.f * MARGE,
             taille.y - SCENE_Y - 80.f}};
}

const sf::Color FOND(7, 17, 32);
const sf::Color PANNEAU(14, 32, 54);
const sf::Color SURFACE(25, 52, 81);
const sf::Color BORD(72, 109, 145);
const sf::Color ENCRE(247, 251, 255);
const sf::Color SECONDAIRE(194, 216, 237);
const sf::Color BLEU(83, 229, 188);
const sf::Color BLEU_DOUX(128, 201, 255);
const sf::Color ERREUR(255, 178, 165);

// La police fournie avec le projet reste disponible hors Windows.
sf::Font& policeTitres() {
    static sf::Font semiGras;
    return semiGras;
}
bool semiGrasDisponible = false;

sf::String versSFML(const std::string& texte) {
    return sf::String::fromUtf8(texte.begin(), texte.end());
}

std::string versUTF8(const sf::String& texte) {
    const auto octets = texte.toUtf8();
    return std::string(octets.begin(), octets.end());
}

void rectangle(
    sf::RenderTarget& cible,
    const sf::FloatRect& zone,
    sf::Color couleur
) {
    sf::RectangleShape forme(zone.size);
    forme.setPosition(zone.position);
    forme.setFillColor(couleur);
    cible.draw(forme);
}

void arrondi(sf::RenderTarget& cible, const sf::FloatRect& zone,
             float rayon, sf::Color fond, sf::Color bord) {
    const sf::Vector2f centres[] = {
        {zone.size.x - rayon, rayon},
        {zone.size.x - rayon, zone.size.y - rayon},
        {rayon, zone.size.y - rayon},
        {rayon, rayon}
    };
    sf::ConvexShape forme(28);
    for (int coin = 0; coin < 4; ++coin) {
        for (int point = 0; point < 7; ++point) {
            const float angle = (-90.f + 90.f * coin + 15.f * point)
                              * 3.14159265f / 180.f;
            forme.setPoint(coin * 7 + point, centres[coin] + sf::Vector2f{
                rayon * std::cos(angle), rayon * std::sin(angle)
            });
        }
    }
    forme.setPosition(zone.position);
    forme.setFillColor(fond);
    forme.setOutlineThickness(1.f);
    forme.setOutlineColor(bord);
    cible.draw(forme);
}

void dessinerLogo(sf::RenderTarget& cible) {
    const sf::Vector2f origine{27.f, 36.f};
    for (float direction : {-32.f, 32.f}) {
        sf::RectangleShape lien({19.f, 1.5f});
        lien.setOrigin({0.f, 0.75f});
        lien.setPosition(origine);
        lien.setRotation(sf::degrees(direction));
        lien.setFillColor(BLEU);
        cible.draw(lien);

        const float angle = direction * 3.14159265f / 180.f;
        sf::CircleShape sommet(3.5f, 32);
        sommet.setOrigin({3.5f, 3.5f});
        sommet.setPosition(origine + sf::Vector2f{19.f * std::cos(angle),
                                                  19.f * std::sin(angle)});
        sommet.setFillColor(BLEU_DOUX);
        cible.draw(sommet);
    }

    sf::CircleShape sommet(5.f, 32);
    sommet.setOrigin({5.f, 5.f});
    sommet.setPosition(origine);
    sommet.setFillColor(BLEU);
    cible.draw(sommet);
}

void ecrire(
    sf::RenderTarget& cible,
    const sf::Font& police,
    const std::string& contenu,
    float x,
    float y,
    unsigned int taille,
    sf::Color couleur,
    bool gras = false
) {
    sf::Text texte(gras && semiGrasDisponible ? policeTitres() : police, versSFML(contenu), taille);
    texte.setPosition({x, y});
    texte.setFillColor(couleur);
    if (gras && !semiGrasDisponible) {
        texte.setStyle(sf::Text::Bold);
    }
    cible.draw(texte);
}

float mesurer(
    const sf::Font& police,
    const sf::String& contenu,
    unsigned int taille
) {
    sf::Text texte(police, contenu, taille);
    return texte.findCharacterPos(contenu.getSize()).x;
}

// Le champ reste lisible quand son texte dépasse sa largeur.
sf::String finVisible(
    const sf::Font& police,
    const sf::String& contenu,
    float largeur
) {
    std::size_t debut = 0;

    while (debut < contenu.getSize() &&
           mesurer(police, contenu.substring(debut), 17) > largeur) {
        ++debut;
    }

    return contenu.substring(debut);
}

bool lireEntier(const std::string& saisie, int& resultat) {
    if (saisie.empty()) {
        return false;
    }

    const char* debut = saisie.data();
    const char* fin = debut + saisie.size();
    const auto conversion = std::from_chars(debut, fin, resultat);

    return conversion.ec == std::errc{} && conversion.ptr == fin;
}

bool lirePoids(std::string saisie, float& resultat) {
    // Accepte 2.5 et 2,5.
    std::replace(saisie.begin(), saisie.end(), ',', '.');

    std::istringstream flux(saisie);
    flux.imbue(std::locale::classic());
    flux >> std::noskipws >> resultat;

    if (flux.fail()) {
        return false;
    }

    return flux.eof() && std::isfinite(resultat) && resultat >= 0.f;
}

std::unique_ptr<Graph> creerGrapheDemo() {
    auto graphe = std::make_unique<Graph>();

    graphe->ajouterSommet(1, "A");
    graphe->ajouterSommet(2, "B");
    graphe->ajouterSommet(3, "C");
    graphe->ajouterSommet(4, "D");
    graphe->ajouterSommet(5, "E");

    graphe->ajouterArete(1, 2);
    graphe->ajouterArete(1, 3);
    graphe->ajouterArete(2, 4);
    graphe->ajouterArete(2, 5);
    graphe->ajouterArete(3, 5);

    return graphe;
}

std::unique_ptr<BinarySearchTree> creerArbreDemo() {
    auto arbre = std::make_unique<BinarySearchTree>();

    for (int valeur : {50, 30, 70, 20, 40, 60, 80}) {
        arbre->inserer(valeur);
    }

    return arbre;
}

} // namespace

// =====================================================
// 1. Initialisation
// =====================================================

bool Application::initialiser() {
    sf::ContextSettings options;
    options.antiAliasingLevel = 4;

    fenetre.create(
        sf::VideoMode({1280, 800}),
        "DataVizUIT",
        sf::State::Windowed,
        options
    );

    if (!fenetre.isOpen()) {
        return false;
    }

    std::string cheminPolice = "assets/fonts/DejaVuSans.ttf";
    bool chargee = false;
#ifdef _WIN32
    const std::string normale = "C:/Windows/Fonts/segoeui.ttf";
    const std::string titres = "C:/Windows/Fonts/seguisb.ttf";
    if (std::ifstream(normale).good() && police.openFromFile(normale)) {
        cheminPolice = normale;
        chargee = true;
        semiGrasDisponible = std::ifstream(titres).good() && policeTitres().openFromFile(titres);
    }
#endif
    if ((!chargee && !police.openFromFile(cheminPolice)) ||
        !controleur.obtenirVisualiseur().chargerPolice(cheminPolice)) {
        std::cerr << "Police introuvable : " << cheminPolice << '\n';
        return false;
    }

    fenetre.setFramerateLimit(60);
    adapterVue(fenetre.getSize());

    structureActive = Structure::Graphe;
    controleur.definirStructure(creerGrapheDemo());
    operation = "Graphe de démonstration";
    definirMessage("Sommets disponibles : 1 = A, 2 = B, 3 = C, 4 = D, 5 = E.");

    return true;
}

void Application::adapterVue(sf::Vector2u dimensions) {
    if (dimensions.x == 0 || dimensions.y == 0) {
        return;
    }

    const float echelle = std::min(dimensions.x / LARGEUR, dimensions.y / HAUTEUR);
    vueInterface = sf::View(sf::FloatRect(
        {0.f, 0.f}, {dimensions.x / echelle, dimensions.y / echelle}
    ));
    fenetre.setView(vueInterface);
}

// =====================================================
// 2. Boutons et champs
// =====================================================

std::vector<Application::Bouton> Application::obtenirBoutons() const {
    std::vector<Bouton> boutons;

    auto ajouter = [&](Action action, float x, float y, float largeur,
                       const std::string& texte) {
        boutons.push_back({
            action,
            sf::FloatRect({x, y}, {largeur, 36.f}),
            texte,
            true
        });
    };

    ajouter(Action::AfficherGraphe, 260, 18, 100, "Graphe");
    ajouter(Action::AfficherArbre, 370, 18, 100, "Arbre");

    if (structureActive == Structure::Arbre) {
        ajouter(Action::InsererValeur, 24, 242, 138, "Insérer");
        ajouter(Action::SupprimerValeur, 172, 242, 138, "Supprimer");
        ajouter(Action::RechercherValeur, 24, 288, 286, "Rechercher");

        ajouter(Action::ParcoursInfixe, 24, 388, 286, "Parcours infixe");
        ajouter(Action::ParcoursPrefixe, 24, 434, 286, "Parcours préfixe");
        ajouter(Action::ParcoursPostfixe, 24, 480, 286, "Parcours postfixe");
    } else {
        ajouter(Action::AjouterSommet, 24, 236, 138, "Ajouter sommet");
        ajouter(Action::SupprimerSommet, 172, 236, 138, "Suppr. sommet");

        ajouter(Action::AjouterArete, 24, 410, 138, "Ajouter arête");
        ajouter(Action::SupprimerArete, 172, 410, 138, "Suppr. arête");

        ajouter(Action::LancerBFS, 24, 516, 82, "BFS");
        ajouter(Action::LancerDFS, 116, 516, 82, "DFS");
        ajouter(Action::LancerDijkstra, 208, 516, 102, "Dijkstra");
        ajouter(Action::RechercherSommet, 24, 684, 286, "Rechercher un sommet");
    }

    const float bas = vueInterface.getSize().y - 55.f;
    ajouter(Action::Lire, SCENE_X, bas, 130, "Lire");
    ajouter(Action::Pause, 486, bas, 130, "Pause");
    ajouter(Action::EtapeSuivante, 628, bas, 168, "Pas suivant");
    ajouter(Action::Arreter, 808, bas, 130, "Arrêter");

    return boutons;
}

std::vector<Application::ChampSaisie> Application::obtenirChamps() const {
    if (structureActive == Structure::Arbre) {
        return {
            {Champ::ValeurArbre, {{24, 186}, {286, 38}}, "Valeur entière"}
        };
    }

    return {
        {Champ::IdSommet, {{24, 182}, {82, 38}}, "ID"},
        {Champ::NomSommet, {{116, 182}, {194, 38}}, "Nom"},
        {Champ::SourceArete, {{24, 356}, {86, 38}}, "Source"},
        {Champ::DestinationArete, {{120, 356}, {104, 38}}, "Destination"},
        {Champ::PoidsArete, {{234, 356}, {76, 38}}, "Poids"},
        {Champ::RechercheSommet, {{24, 630}, {286, 38}}, "ID ou nom exact"}
    };
}

std::string& Application::obtenirTexteChamp(Champ champ) {
    switch (champ) {
        case Champ::ValeurArbre:      return valeurArbre;
        case Champ::IdSommet:         return idSommet;
        case Champ::NomSommet:        return nomSommet;
        case Champ::RechercheSommet:  return rechercheSommet;
        case Champ::SourceArete:      return sourceArete;
        case Champ::DestinationArete: return destinationArete;
        case Champ::PoidsArete:       return poidsArete;
        case Champ::Aucun:            break;
    }

    throw std::logic_error("Aucun champ de saisie actif.");
}

// =====================================================
// 3. Messages et changement de structure
// =====================================================

void Application::definirMessage(const std::string& texte, bool erreur) {
    message = texte;
    messageErreur = erreur;
    fenetre.setTitle(versSFML("DataVizUIT | " + operation));
}

void Application::afficherDescriptionEtape() {
    const auto* etape =
        controleur.obtenirMoteurAnimation().obtenirEtapeCourante();

    if (etape) {
        definirMessage(etape->getDescription());
    }
}

void Application::changerStructure(Structure structure) {
    if (structure == structureActive) {
        return;
    }

    champActif = Champ::Aucun;

    if (structure == Structure::Arbre) {
        controleur.definirStructure(creerArbreDemo());
        operation = "Arbre de démonstration";
        definirMessage("Entrez une valeur puis choisissez une opération.");
    } else {
        controleur.definirStructure(creerGrapheDemo());
        operation = "Graphe de démonstration";
        definirMessage("Sommets disponibles : 1 = A, 2 = B, 3 = C, 4 = D, 5 = E.");
    }

    structureActive = structure;
}

void Application::afficherParcours(const std::vector<int>& valeurs) {
    auto& moteur = controleur.obtenirMoteurAnimation();
    controleur.arreterAnimation();
    moteur.chargerEtapes({});

    if (valeurs.empty()) {
        definirMessage("L'arbre est vide.");
        return;
    }

    std::vector<EtapeAnimation> etapes;
    etapes.reserve(valeurs.size());
    std::ostringstream ordre;

    for (std::size_t i = 0; i < valeurs.size(); ++i) {
        if (i > 0) ordre << " -> ";
        ordre << valeurs[i];

        std::ostringstream detail;
        detail << "Étape " << i + 1 << " / " << valeurs.size()
               << "\nNœud visité : " << valeurs[i]
               << "\n\nOrdre de visite :\n" << ordre.str();

        if (i + 1 == valeurs.size()) {
            detail << "\n\nParcours terminé.";
        }

        etapes.emplace_back(TypeEtape::VISITER, valeurs[i], detail.str());
    }

    std::cout << operation << " : " << ordre.str() << '\n';
    moteur.chargerEtapes(etapes);

    if (const auto* premiere = moteur.obtenirEtapeCourante()) {
        premiere->appliquer(controleur.obtenirVisualiseur());
        definirMessage(premiere->getDescription());
        controleur.demarrerAnimation();
    }
}

// =====================================================
// 4. Opérations sur l'arbre
// =====================================================

void Application::preparerModification(bool ajout, int valeur) {
    const auto* arbre = dynamic_cast<const BinarySearchTree*>(controleur.obtenirStructure());
    if (!arbre) return;
    auto& moteur = controleur.obtenirMoteurAnimation();
    controleur.arreterAnimation();
    moteur.chargerEtapes({});
    operation = std::string(ajout ? "Insertion de " : "Suppression de ") + std::to_string(valeur);
    std::vector<EtapeAnimation> etapes;
    const auto* n = arbre->getRacine();
    const auto* parent = n;
    const auto v = std::to_string(valeur);
    while (n && n->getValeur() != valeur) {
        const int x = n->getValeur();
        const bool gauche = valeur < x;
        etapes.emplace_back(TypeEtape::COMPARER, x,
            v + (gauche ? " < " : " > ") + std::to_string(x) +
            (gauche ? "\n\nContinuer à gauche." : "\n\nContinuer à droite."));
        parent = n;
        n = gauche ? n->getGauche() : n->getDroite();
    }

    if (ajout && n) {
        definirMessage(v + " existe déjà. Aucun doublon ajouté.", true);
        return;
    }
    if (!ajout && !n) {
        definirMessage(v + " est absent. Arbre inchangé.", true);
        return;
    }

    if (ajout) {
        std::string texte = "Créer la racine " + v + ".";
        if (parent) {
            texte = "Insérer " + v + (valeur < parent->getValeur()
                ? " à gauche de " : " à droite de ") + std::to_string(parent->getValeur()) + ".";
        }
        etapes.emplace_back(TypeEtape::INSERER, parent ? parent->getValeur() : valeur, texte);
    } else {
        const auto* g = n->getGauche();
        const auto* d = n->getDroite();
        if (g && d) {
            etapes.emplace_back(TypeEtape::SUPPRIMER, valeur,
                "Deux enfants. Chercher le minimum du sous-arbre droit.");
            const auto* suivant = d;
            while (suivant->getGauche()) {
                etapes.emplace_back(TypeEtape::COMPARER, suivant->getValeur(),
                    "Continuer à gauche pour trouver le minimum.");
                suivant = suivant->getGauche();
            }
            etapes.emplace_back(TypeEtape::VISITER, suivant->getValeur(),
                "Successeur : " + std::to_string(suivant->getValeur()) + ". Il remplacera " + v + ".");
            etapes.emplace_back(TypeEtape::SUPPRIMER, valeur, "Remplacer " + v + " par son successeur.");
        } else if (g || d) {
            etapes.emplace_back(TypeEtape::SUPPRIMER, valeur,
                "Un seul enfant. Relier " + std::to_string((g ? g : d)->getValeur()) +
                " à la place de " + v + ".");
        } else {
            etapes.emplace_back(TypeEtape::SUPPRIMER, valeur, "Feuille trouvée. Retirer " + v + ".");
        }
    }
    valeurAttendue = valeur;
    insertionAttendue = ajout;
    moteur.chargerEtapes(etapes);
    modificationEnCours = true;
    etapes.front().appliquer(controleur.obtenirVisualiseur());
    controleur.demarrerAnimation();
    afficherDescriptionEtape();
}

void Application::finaliserModification() {
    auto& moteur = controleur.obtenirMoteurAnimation();
    if (!modificationEnCours || !moteur.estTermine()) return;
    modificationEnCours = false;
    totalTermine = moteur.getNombreEtapes();
    const bool ok = insertionAttendue
        ? controleur.insererDansArbre(valeurAttendue)
        : controleur.supprimerDansArbre(valeurAttendue);
    if (!ok) {
        totalTermine = 0;
        definirMessage("Modification refusée.", true);
        return;
    }
    if (insertionAttendue) {
        controleur.obtenirVisualiseur().definirElementActif(valeurAttendue, TypeEtape::INSERER);
        haloRestant = 1.4f;
    }
    definirMessage(std::to_string(valeurAttendue) +
        (insertionAttendue ? " ajouté." : " supprimé.") +
        "\n\nNombre de nœuds : " + std::to_string(controleur.obtenirStructure()->getTaille()));
}

void Application::executerActionArbre(Action action) {
    // Un parcours peut être demandé même si le champ est vide.
    if (action == Action::ParcoursInfixe ||
        action == Action::ParcoursPrefixe ||
        action == Action::ParcoursPostfixe) {
        controleur.arreterAnimation();

        if (action == Action::ParcoursInfixe) {
            operation = "Parcours infixe";
            afficherParcours(controleur.obtenirParcoursInfixe());
        } else if (action == Action::ParcoursPrefixe) {
            operation = "Parcours préfixe";
            afficherParcours(controleur.obtenirParcoursPrefixe());
        } else {
            operation = "Parcours postfixe";
            afficherParcours(controleur.obtenirParcoursPostfixe());
        }

        return;
    }

    controleur.arreterAnimation();
    controleur.obtenirMoteurAnimation().chargerEtapes({});
    int valeur = 0;

    if (!lireEntier(valeurArbre, valeur)) {
        definirMessage("Entrez un entier valide dans le champ Valeur.", true);
        return;
    }

    if (action == Action::InsererValeur || action == Action::SupprimerValeur) {
        preparerModification(action == Action::InsererValeur, valeur);
        return;
    }

    if (action == Action::RechercherValeur) {
        operation = "Recherche de " + std::to_string(valeur);

        if (controleur.rechercherDansArbre(valeur)) {
            controleur.demarrerAnimation();
            afficherDescriptionEtape();
        }
    }
}

// =====================================================
// 5. Opérations sur le graphe
// =====================================================

void Application::rechercherSommet() {
    const auto* graphe = dynamic_cast<const Graph*>(controleur.obtenirStructure());
    if (!graphe) {
        return;
    }

    operation = "Recherche de sommet";
    controleur.arreterAnimation();
    controleur.obtenirMoteurAnimation().chargerEtapes({});

    const auto debut = rechercheSommet.find_first_not_of(' ');
    if (debut == std::string::npos) {
        definirMessage("Saisissez un ID ou le nom exact d’un sommet.", true);
        return;
    }

    const auto fin = rechercheSommet.find_last_not_of(' ');
    const auto requete = rechercheSommet.substr(debut, fin - debut + 1);
    const Sommet* resultat = nullptr;
    int id = 0;

    if (lireEntier(requete, id)) {
        resultat = graphe->rechercherSommet(id);
    }
    if (!resultat) {
        for (const auto& sommet : graphe->getSommets()) {
            if (sommet->getNom() != requete) {
                continue;
            }
            if (resultat) {
                definirMessage("Plusieurs sommets portent ce nom. Utilisez leur ID.", true);
                return;
            }
            resultat = sommet.get();
        }
    }
    if (!resultat) {
        definirMessage("Aucun sommet trouvé pour « " + requete + " ».", true);
        return;
    }

    controleur.obtenirVisualiseur().definirElementActif(resultat->getId(), TypeEtape::VISITER);
    definirMessage("Sommet « " + resultat->getNom() + " » trouvé, ID " +
                   std::to_string(resultat->getId()) + ".");
}

void Application::executerActionGraphe(Action action) {
    if (action == Action::LancerBFS ||
        action == Action::LancerDFS ||
        action == Action::LancerDijkstra) {
        std::string nom;

        if (action == Action::LancerBFS) {
            nom = "BFS";
        } else if (action == Action::LancerDFS) {
            nom = "DFS";
        } else {
            nom = "Dijkstra";
        }

        operation = nom;

        try {
            controleur.executerAlgorithme(nom);

            if (controleur.obtenirMoteurAnimation().getNombreEtapes() == 0) {
                definirMessage("Aucune étape. Vérifiez que le graphe contient un sommet.");
                return;
            }

            controleur.demarrerAnimation();
            afficherDescriptionEtape();
        } catch (const std::exception& erreur) {
            definirMessage(erreur.what(), true);
        }

        return;
    }

    if (action == Action::AjouterSommet ||
        action == Action::SupprimerSommet) {
        int id = 0;

        if (!lireEntier(idSommet, id)) {
            definirMessage("Entrez un ID entier pour le sommet.", true);
            return;
        }

        if (action == Action::AjouterSommet) {
            operation = "Ajout du sommet " + std::to_string(id);

            if (nomSommet.find_first_not_of(' ') == std::string::npos) {
                definirMessage("Entrez le nom du sommet.", true);
                return;
            }

            if (controleur.ajouterSommet(id, nomSommet)) {
                definirMessage("Sommet " + nomSommet + " ajouté.");
            } else {
                definirMessage("Ajout refusé. Vérifiez que cet ID est disponible.", true);
            }
        } else {
            operation = "Suppression du sommet " + std::to_string(id);

            if (controleur.supprimerSommet(id)) {
                definirMessage("Sommet et arêtes associées supprimés.");
            } else {
                definirMessage("Aucun sommet avec cet ID.", true);
            }
        }

        return;
    }

    int source = 0;
    int destination = 0;

    if (!lireEntier(sourceArete, source) ||
        !lireEntier(destinationArete, destination)) {
        definirMessage("Entrez les deux ID entiers : source et destination.", true);
        return;
    }

    const std::string trajet =
        std::to_string(source) + " → " + std::to_string(destination);

    if (action == Action::AjouterArete) {
        operation = "Ajout de l’arête " + trajet;
        float poids = 0.f;

        if (!lirePoids(poidsArete, poids)) {
            definirMessage("Le poids doit être un nombre positif ou nul.", true);
            return;
        }

        if (controleur.ajouterArete(source, destination, poids)) {
            definirMessage("Arête ajoutée avec le poids " + poidsArete + ".");
        } else {
            definirMessage("Ajout refusé. Vérifiez les deux sommets et les arêtes existantes.", true);
        }
    } else if (action == Action::SupprimerArete) {
        operation = "Suppression de l’arête " + trajet;

        if (controleur.supprimerArete(source, destination)) {
            definirMessage("Arête supprimée.");
        } else {
            definirMessage("Cette arête orientée est absente du graphe.", true);
        }
    }
}

// =====================================================
// 6. Actions communes et lecture
// =====================================================

void Application::executerAction(Action action) {
    dernierClic = action;
    tempsClic = 0.16f;

    auto& moteur = controleur.obtenirMoteurAnimation();

    const bool lecture = action == Action::Lire || action == Action::Pause ||
                         action == Action::EtapeSuivante || action == Action::Arreter;
    if (modificationEnCours && action == Action::Arreter) {
        modificationEnCours = false;
        controleur.arreterAnimation();
        moteur.chargerEtapes({});
        definirMessage("Opération annulée. Arbre inchangé.");
        return;
    }
    if (modificationEnCours && !lecture) {
        definirMessage("Opération en cours. Cliquez sur Arrêter pour annuler.", true);
        return;
    }
    if (!lecture) {
        totalTermine = 0;
        if (haloRestant > 0.f) {
            haloRestant = 0.f;
            controleur.obtenirVisualiseur().reinitialiserSurlignage();
        }
    }
    if (totalTermine && lecture) return;

    switch (action) {
        case Action::AfficherGraphe:
            changerStructure(Structure::Graphe);
            break;

        case Action::AfficherArbre:
            changerStructure(Structure::Arbre);
            break;

        case Action::InsererValeur:
        case Action::SupprimerValeur:
        case Action::RechercherValeur:
        case Action::ParcoursInfixe:
        case Action::ParcoursPrefixe:
        case Action::ParcoursPostfixe:
            executerActionArbre(action);
            break;

        case Action::RechercherSommet:
            rechercherSommet();
            break;

        case Action::AjouterSommet:
        case Action::SupprimerSommet:
        case Action::AjouterArete:
        case Action::SupprimerArete:
        case Action::LancerBFS:
        case Action::LancerDFS:
        case Action::LancerDijkstra:
            executerActionGraphe(action);
            break;

        case Action::Lire:
            if (moteur.obtenirEtapeCourante()) {
                controleur.demarrerAnimation();
                afficherDescriptionEtape();
            } else {
                definirMessage("Lancez une recherche ou un algorithme pour commencer.");
            }
            break;

        case Action::Pause:
            if (moteur.estEnCours()) {
                controleur.mettreEnPause();
                afficherDescriptionEtape();
            }
            break;

        case Action::EtapeSuivante:
            if (moteur.obtenirEtapeCourante()) {
                // Réactive aussi la première étape après un arrêt.
                controleur.demarrerAnimation();
                controleur.mettreEnPause();
                controleur.etapeSuivante();
                finaliserModification();
                afficherDescriptionEtape();
            }
            break;

        case Action::Arreter:
            if (moteur.getNombreEtapes() > 0) {
                controleur.arreterAnimation();
                definirMessage("Lecture arrêtée. Cliquez sur Lire pour reprendre au début.");
            }
            break;
    }
}

// =====================================================
// 7. Souris, clavier et saisie
// =====================================================

void Application::traiterClic(sf::Vector2f position) {
    for (const auto& champ : obtenirChamps()) {
        if (champ.zone.contains(position)) {
            champActif = champ.champ;
            tempsCurseur = 0.f;
            return;
        }
    }

    champActif = Champ::Aucun;

    for (const auto& bouton : obtenirBoutons()) {
        if (bouton.actif && bouton.zone.contains(position)) {
            executerAction(bouton.action);
            return;
        }
    }
}

void Application::traiterTexte(char32_t caractere) {
    if (champActif == Champ::Aucun) {
        return;
    }

    std::string& saisie = obtenirTexteChamp(champActif);
    sf::String contenu = versSFML(saisie);

    if (caractere == U'\b') {
        if (!contenu.isEmpty()) {
            contenu.erase(contenu.getSize() - 1, 1);
        }
    } else {
        // Entrée, Tabulation et autres touches de contrôle.
        if (caractere < U' ' || caractere == 127) {
            return;
        }

        if (champActif == Champ::NomSommet || champActif == Champ::RechercheSommet) {
            if (contenu.getSize() >= 24) {
                return;
            }
        } else {
            const bool chiffre = caractere >= U'0' && caractere <= U'9';
            const bool signe = caractere == U'-' && contenu.isEmpty();
            const bool decimal = champActif == Champ::PoidsArete &&
                                 (caractere == U'.' || caractere == U',');

            if ((!chiffre && !signe && !decimal) || contenu.getSize() >= 24) {
                return;
            }
        }

        contenu += sf::String(caractere);
    }

    saisie = versUTF8(contenu);
    tempsCurseur = 0.f;
}

void Application::traiterTouche(sf::Keyboard::Key touche) {
    using Touche = sf::Keyboard::Key;

    if (touche == Touche::Escape) {
        fenetre.close();
        return;
    }

    if (structureActive == Structure::Arbre &&
        (touche == Touche::F1 || touche == Touche::F2)) {
        valeurArbre = touche == Touche::F1 ? "40" : "45";
        champActif = Champ::Aucun;
        executerAction(Action::RechercherValeur);
        return;
    }

    if (touche == Touche::Tab) {
        const auto champs = obtenirChamps();
        std::size_t prochain = 0;

        for (std::size_t i = 0; i < champs.size(); ++i) {
            if (champs[i].champ == champActif) {
                prochain = (i + 1) % champs.size();
                break;
            }
        }

        champActif = champs[prochain].champ;
        tempsCurseur = 0.f;
        return;
    }

    if (champActif != Champ::Aucun) {
        if (touche == Touche::Enter) {
            if (champActif == Champ::ValeurArbre) {
                executerAction(Action::RechercherValeur);
            } else if (champActif == Champ::RechercheSommet) {
                executerAction(Action::RechercherSommet);
            } else if (champActif == Champ::IdSommet ||
                       champActif == Champ::NomSommet) {
                executerAction(Action::AjouterSommet);
            } else {
                executerAction(Action::AjouterArete);
            }
        }

        // Permet de taper P, R ou des espaces dans le nom d'un sommet.
        return;
    }

    switch (touche) {
        case Touche::Space: executerAction(Action::Lire); break;
        case Touche::P:     executerAction(Action::Pause); break;
        case Touche::Right: executerAction(Action::EtapeSuivante); break;
        case Touche::R:     executerAction(Action::Arreter); break;
        default: break;
    }
}

void Application::traiterEvenements() {
    while (auto evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
            return;
        }

        if (const auto* taille = evenement->getIf<sf::Event::Resized>()) {
            adapterVue(taille->size);
        }

        if (evenement->is<sf::Event::FocusLost>()) {
            champActif = Champ::Aucun;
        }

        if (const auto* clic =
                evenement->getIf<sf::Event::MouseButtonPressed>()) {
            if (clic->button == sf::Mouse::Button::Left) {
                traiterClic(fenetre.mapPixelToCoords(clic->position, vueInterface));
            }
        }

        if (const auto* texte = evenement->getIf<sf::Event::TextEntered>()) {
            traiterTexte(texte->unicode);
        }

        if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            traiterTouche(touche->code);

            if (!fenetre.isOpen()) {
                return;
            }
        }
    }
}

// =====================================================
// 8. Mise à jour de l'animation
// =====================================================

void Application::actualiser(float deltaTemps) {
    tempsClic = std::max(0.f, tempsClic - deltaTemps);
    tempsCurseur = std::fmod(tempsCurseur + deltaTemps, 1.f);

    auto& moteur = controleur.obtenirMoteurAnimation();
    const auto ancienIndex = moteur.getIndexEtapeCourante();

    if (haloRestant > 0.f) {
        haloRestant -= deltaTemps;
        if (haloRestant <= 0.f) controleur.obtenirVisualiseur().reinitialiserSurlignage();
    }
    controleur.actualiser(deltaTemps);
    finaliserModification();

    if (ancienIndex != moteur.getIndexEtapeCourante()) {
        afficherDescriptionEtape();
    }
}

// =====================================================
// 9. Dessin de l'arbre ou du graphe
// =====================================================

void Application::dessinerStructure() {
    const auto taille = vueInterface.getSize();
    const auto zone = scene(taille);
    arrondi(fenetre, zone, 14.f, sf::Color(9, 24, 43), BORD);

    sf::VertexArray grille(sf::PrimitiveType::Points);
    for (float y = 20.f; y < zone.size.y - 12.f; y += 20.f) {
        for (float x = 20.f; x < zone.size.x - 12.f; x += 20.f) {
            grille.append({zone.position + sf::Vector2f{x, y}, sf::Color(35, 61, 86)});
        }
    }
    fenetre.draw(grille);

    sf::View vueScene(sf::FloatRect({0.f, 0.f}, zone.size));
    vueScene.setViewport(sf::FloatRect(
        {zone.position.x / taille.x, zone.position.y / taille.y},
        {zone.size.x / taille.x, zone.size.y / taille.y}
    ));
    fenetre.setView(vueScene);
    controleur.dessinerDansVue(fenetre);
    fenetre.setView(vueInterface);
}

// =====================================================
// 10. Dessin des boutons et des champs
// =====================================================

void Application::dessinerBoutons() {
    const auto souris =
        fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre), vueInterface);

    for (const auto& bouton : obtenirBoutons()) {
        const bool selection =
            (bouton.action == Action::AfficherArbre &&
             structureActive == Structure::Arbre) ||
            (bouton.action == Action::AfficherGraphe &&
             structureActive == Structure::Graphe);

        const bool survol = bouton.zone.contains(souris);
        const bool pression = tempsClic > 0.f && dernierClic == bouton.action;

        sf::Color couleurFond = SURFACE;
        sf::Color couleurTexte = ENCRE;

        const auto a = bouton.action;
        sf::Color bord = BORD;
        const bool ajout = a == Action::InsererValeur || a == Action::AjouterSommet ||
                           a == Action::AjouterArete || a == Action::Lire;
        const bool retrait = a == Action::SupprimerValeur || a == Action::SupprimerSommet ||
                             a == Action::SupprimerArete || a == Action::Arreter;
        if (selection || a == Action::RechercherValeur || a == Action::RechercherSommet) {
            couleurFond = sf::Color(14, 91, 183);
            bord = sf::Color(66, 157, 246);
        } else if (ajout) {
            couleurFond = sf::Color(12, 69, 72);
            couleurTexte = sf::Color(150, 255, 222);
            bord = sf::Color(40, 150, 139);
        } else if (retrait) {
            couleurFond = sf::Color(69, 35, 44);
            couleurTexte = sf::Color(255, 205, 197);
            bord = sf::Color(177, 84, 83);
        }
        if (pression || survol) {
            couleurFond = pression ? ENCRE : BLEU_DOUX;
            couleurTexte = FOND;
            bord = couleurFond;
        }
        arrondi(fenetre, bouton.zone, 8.f, couleurFond, bord);
        sf::Text label(semiGrasDisponible ? policeTitres() : police, versSFML(bouton.libelle), 17);
        if (!semiGrasDisponible) label.setStyle(sf::Text::Bold);
        label.setFillColor(couleurTexte);
        while (label.getCharacterSize() > 12 &&
               label.getLocalBounds().size.x > bouton.zone.size.x - 12.f) {
            label.setCharacterSize(label.getCharacterSize() - 1);
        }
        const auto limites = label.getLocalBounds();
        label.setOrigin(limites.position + limites.size / 2.f);
        label.setPosition(bouton.zone.position + bouton.zone.size / 2.f);
        fenetre.draw(label);
    }
}

void Application::dessinerChamps() {
    for (const auto& champ : obtenirChamps()) {
        const bool actif = champActif == champ.champ;
        const auto p = champ.zone.position;
        const auto taille = champ.zone.size;

        ecrire(fenetre, police, champ.libelle, p.x, p.y - 24.f, 16, SECONDAIRE);

        arrondi(fenetre, champ.zone, 7.f, FOND, actif ? BLEU_DOUX : BORD);

        const sf::String visible = finVisible(
            police,
            versSFML(obtenirTexteChamp(champ.champ)),
            taille.x - 22.f
        );

        sf::Text contenu(police, visible, 17);
        contenu.setFillColor(ENCRE);
        contenu.setPosition({p.x + 8.f, p.y + 7.f});
        fenetre.draw(contenu);

        if (actif && tempsCurseur < 0.55f) {
            const float x = contenu.findCharacterPos(visible.getSize()).x;
            rectangle(fenetre, {{x + 2.f, p.y + 9.f}, {2.f, 19.f}}, BLEU);
        }
    }
}

// =====================================================
// 11. Résultat et progression
// =====================================================

void Application::dessinerLecture() {
    const auto taille = vueInterface.getSize();
    const auto zone = scene(taille);
    const float x = taille.x - MARGE - INSPECTEUR;
    constexpr float marge = 18.f;
    const float texteX = x + marge;
    const float largeur = INSPECTEUR - 2.f * marge;
    arrondi(fenetre, {{x, SCENE_Y}, {INSPECTEUR, zone.size.y}}, 14.f, PANNEAU, BORD);

    auto& moteur = controleur.obtenirMoteurAnimation();
    const auto total = totalTermine ? totalTermine : moteur.getNombreEtapes();
    const auto index = totalTermine ? totalTermine : moteur.getIndexEtapeCourante();
    const auto numero = index < total ? index + 1 : total;

    std::string etat = "Prêt";
    sf::Color fondEtat(33, 65, 90);
    sf::Color texteEtat = BLEU;
    if (moteur.estEnCours()) {
        etat = "En lecture";
        fondEtat = sf::Color(29, 66, 57);
        texteEtat = sf::Color(137, 237, 173);
    } else if (total && index >= total) {
        etat = "Terminé";
        fondEtat = sf::Color(29, 66, 57);
        texteEtat = sf::Color(137, 237, 173);
    } else if (total) {
        etat = "En attente";
        fondEtat = sf::Color(38, 58, 90);
        texteEtat = BLEU_DOUX;
    }

    ecrire(fenetre, police, "Exécution", texteX, SCENE_Y + 11.f, 28, ENCRE, true);
    const float largeurEtat = mesurer(police, versSFML(etat), 14) + 22.f;
    arrondi(fenetre, {{texteX, SCENE_Y + 58.f}, {largeurEtat, 24.f}},
            8.f, fondEtat, fondEtat);
    ecrire(fenetre, police, etat, texteX + 10.f, SCENE_Y + 61.f, 14, texteEtat, true);

    sf::String titre = versSFML(operation);
    while (!titre.isEmpty() && mesurer(police, titre + sf::String(U'…'), 17) > largeur) {
        titre.erase(titre.getSize() - 1, 1);
    }
    if (titre.getSize() < versSFML(operation).getSize()) {
        titre += sf::String(U'…');
    }
    ecrire(fenetre, police, versUTF8(titre), texteX, SCENE_Y + 102.f, 17, ENCRE, true);

    const std::string compteur = std::to_string(numero) + " / " + std::to_string(total);
    ecrire(fenetre, police, "Progression", texteX, SCENE_Y + 145.f, 14, SECONDAIRE);
    ecrire(fenetre, police, compteur,
           texteX + largeur - mesurer(police, versSFML(compteur), 13),
           SCENE_Y + 143.f, 13, ENCRE);
    rectangle(fenetre, {{texteX, SCENE_Y + 173.f}, {largeur, 5.f}}, SURFACE);
    if (total) {
        const float fraction = static_cast<float>(numero) / static_cast<float>(total);
        rectangle(fenetre, {{texteX, SCENE_Y + 173.f}, {largeur * fraction, 5.f}}, BLEU_DOUX);
    }

    const float carteY = SCENE_Y + 201.f;
    const float carteH = zone.size.y - 219.f;
    arrondi(fenetre, {{texteX, carteY}, {largeur, carteH}}, 10.f, SURFACE, BORD);
    ecrire(fenetre, police, "Détail", texteX + 12.f, carteY + 11.f, 17, BLEU_DOUX, true);

    // Construit des lignes bornées, y compris pour un nom de sommet long.
    sf::String ligne;
    std::vector<sf::String> lignes;
    for (const auto caractere : versSFML(message)) {
        if (caractere == U'\n' ||
            (!ligne.isEmpty() && mesurer(police, ligne + sf::String(caractere), 17) > largeur - 24.f)) {
            auto coupe = ligne.getSize();
            if (caractere != U'\n') {
                while (coupe > 0 && ligne[coupe - 1] != U' ') {
                    --coupe;
                }
                if (!coupe) {
                    coupe = ligne.getSize();
                }
            }
            lignes.push_back(ligne.substring(0, coupe));
            ligne = ligne.substring(coupe);
        }
        if (caractere != U'\n') {
            ligne += sf::String(caractere);
        }
    }
    if (!ligne.isEmpty()) {
        lignes.push_back(ligne);
    }

    const auto capacite = static_cast<std::size_t>((carteH - 50.f) / 25.f);
    const auto nombre = std::min(capacite, lignes.size());
    for (std::size_t i = 0; i < nombre; ++i) {
        auto contenu = lignes[i];
        if (i + 1 == nombre && lignes.size() > nombre) {
            while (!contenu.isEmpty() &&
                   mesurer(police, contenu + sf::String(U'…'), 17) > largeur - 24.f) {
                contenu.erase(contenu.getSize() - 1, 1);
            }
            contenu += sf::String(U'…');
        }
        ecrire(fenetre, police, versUTF8(contenu), texteX + 12.f, carteY + 40.f + 25.f * i,
               17, messageErreur ? ERREUR : ENCRE);
    }
}

// =====================================================
// 12. Dessin de la fenêtre
// =====================================================

void Application::dessiner() {
    fenetre.clear(FOND);
    fenetre.setView(vueInterface);

    const auto taille = vueInterface.getSize();
    rectangle(fenetre, {{0.f, 0.f}, {taille.x, 72.f}}, PANNEAU);
    rectangle(fenetre, {{0.f, 71.f}, {taille.x, 1.f}}, BORD);
    dessinerLogo(fenetre);
    const float onglet = structureActive == Structure::Arbre ? 370.f : 260.f;
    rectangle(fenetre, {{onglet + 10.f, 68.f}, {80.f, 3.f}}, BLEU_DOUX);
    const auto* modele = controleur.obtenirStructure();
    if (modele) {
        std::string info = std::to_string(modele->getTaille());
        if (const auto* g = dynamic_cast<const Graph*>(modele)) {
            info += " sommets   /   " + std::to_string(g->getNombreAretes()) + " arêtes";
        } else {
            info += modele->getTaille() == 1 ? " nœud" : " nœuds";
        }
        const float largeurInfo = mesurer(police, versSFML(info), 17);
        ecrire(fenetre, police, info, taille.x - 34.f - largeurInfo, 23.f, 17, SECONDAIRE);
    }
    ecrire(fenetre, police, "DataVizUIT", 60.f, 15.f, 29, ENCRE, true);

    arrondi(fenetre, {{MARGE, 88.f}, {302.f, taille.y - 106.f}}, 14.f, PANNEAU, BORD);

    if (structureActive == Structure::Arbre) {
        ecrire(fenetre, police, "Arbre binaire de recherche", SCENE_X, 77, 33, ENCRE, true);
        ecrire(fenetre, police, "Modifier l’arbre", 24, 116, 20, BLEU_DOUX, true);
        ecrire(fenetre, police, "Parcours", 24, 338, 20, BLEU_DOUX, true);
        arrondi(fenetre, {{30.f, 542.f}, {276.f, 192.f}}, 12.f, FOND, BORD);
        ecrire(fenetre, police, "Légende", 46, 555, 18, ENCRE, true);
        auto repere = [&](float y, sf::Color couleur, const std::string& libelle) {
            sf::CircleShape point(6.f, 32);
            point.setPosition({47.f, y + 5.f});
            point.setFillColor(couleur);
            fenetre.draw(point);
            ecrire(fenetre, police, libelle, 73, y, 16, ENCRE);
        };
        repere(590, sf::Color(255,181,80), "Comparaison");
        repere(623, BLEU, "Visite ou insertion");
        repere(656, sf::Color(255,127,111), "Suppression");
        repere(689, BLEU_DOUX, "Nœud au repos");
    } else {
        ecrire(fenetre, police, "Graphe orienté pondéré", SCENE_X, 77, 33, ENCRE, true);
        ecrire(fenetre, police, "Sommets", 24, 112, 20, BLEU_DOUX, true);
        ecrire(fenetre, police, "Arêtes", 24, 288, 20, BLEU_DOUX, true);
        ecrire(fenetre, police, "Algorithmes", 24, 465, 20, BLEU_DOUX, true);
        ecrire(fenetre, police, "Recherche", 24, 576, 20, BLEU_DOUX, true);
    }

    dessinerStructure();
    dessinerLecture();
    rectangle(fenetre, {{SCENE_X, taille.y - 70.f},
                       {taille.x - SCENE_X - MARGE, 1.f}}, BORD);
    dessinerChamps();
    dessinerBoutons();

    fenetre.display();
}

void Application::executer() {
    if (!initialiser()) {
        return;
    }

    (void)horloge.restart();

    while (fenetre.isOpen()) {
        traiterEvenements();

        if (!fenetre.isOpen()) {
            break;
        }

        const float deltaTemps = horloge.restart().asSeconds();

        actualiser(deltaTemps);
        dessiner();
    }
}
