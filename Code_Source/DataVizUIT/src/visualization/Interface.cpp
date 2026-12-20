#include "dataviz/visualization/Interface.h"

#include "dataviz/application/Controleur.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float MARGE_PANNEAU = 18.f;
    constexpr float LARGEUR_CONTENU = Interface::LARGEUR_PANNEAU - 2.f * MARGE_PANNEAU;
    constexpr float HAUTEUR_BOUTON = 36.f;
    constexpr float HAUTEUR_CHAMP = 32.f;
    constexpr float ESPACE = 8.f;

    const char* cleOnglet(TypeStructure type)
    {
        switch (type)
        {
            case TypeStructure::Array:            return "onglet.array";
            case TypeStructure::LinkedList:       return "onglet.liste";
            case TypeStructure::Stack:            return "onglet.pile";
            case TypeStructure::Queue:            return "onglet.file";
            case TypeStructure::BinarySearchTree: return "onglet.arbre";
            case TypeStructure::Graph:            return "onglet.graphe";
        }
        return "";
    }
}

Interface::Interface(const sf::Font& police, Traduction& traduction, Controleur& controleur)
    : police(police), traduction(traduction), controleur(controleur)
{
    const TypeStructure types[] = {
        TypeStructure::Array, TypeStructure::LinkedList, TypeStructure::Stack,
        TypeStructure::Queue, TypeStructure::BinarySearchTree, TypeStructure::Graph,
    };

    for (TypeStructure type : types)
    {
        auto bouton = std::make_unique<Bouton>(police, traduction, cleOnglet(type),
            [this, type]()
            {
                this->controleur.selectionnerStructure(type);
            },
            StyleBouton::Onglet);

        onglets.emplace_back(type, std::move(bouton));
    }

    boutonLangue = std::make_unique<Bouton>(police, traduction, "langue.bouton",
        [this]()
        {
            this->traduction.basculer();
            demanderReconstruction();
        });
    boutonLangue->setTailleTexte(13);
}

// ==========================================
// LAYOUT
// ==========================================

void Interface::disposer(sf::Vector2f tailleFenetre)
{
    taille = tailleFenetre;
    disposerBarreHaut();
}

void Interface::disposerBarreHaut()
{
    float x = 236.f;

    for (auto& [type, onglet] : onglets)
    {
        const float largeur = std::max(76.f, onglet->largeurIdeale());
        onglet->setRect({{x, 10.f}, {largeur, HAUTEUR_BARRE - 20.f}});
        x += largeur + 6.f;
    }

    const float largeurLangue = boutonLangue->largeurIdeale();
    boutonLangue->setRect({{taille.x - largeurLangue - 16.f, 12.f}, {largeurLangue, HAUTEUR_BARRE - 24.f}});
}

sf::FloatRect Interface::getZoneCanvas() const
{
    return {{LARGEUR_PANNEAU, HAUTEUR_BARRE},
            {std::max(0.f, taille.x - LARGEUR_PANNEAU),
             std::max(0.f, taille.y - HAUTEUR_BARRE - HAUTEUR_STATUT)}};
}

// ==========================================
// PANEL BUILDERS
// ==========================================

void Interface::ajouterTitre(const std::string& cle)
{
    auto titre = std::make_unique<Etiquette>(police, traduction, cle, 21, Theme::texte);
    titre->setPosition({MARGE_PANNEAU, curseurY});
    widgetsPanneau.push_back(std::move(titre));
    curseurY += 32.f;
}

void Interface::ajouterTexte(const std::string& cle, unsigned int tailleTexte, sf::Color couleur)
{
    auto texte = std::make_unique<Etiquette>(police, traduction, cle, tailleTexte, couleur);
    texte->setPosition({MARGE_PANNEAU, curseurY});
    texte->setLargeurMax(LARGEUR_CONTENU);
    curseurY += texte->hauteur() + 6.f;
    widgetsPanneau.push_back(std::move(texte));
}

void Interface::ajouterSection(const std::string& cle)
{
    curseurY += 12.f;
    auto section = std::make_unique<Etiquette>(police, traduction, cle, 13, Theme::accent);
    section->setPosition({MARGE_PANNEAU, curseurY});
    widgetsPanneau.push_back(std::move(section));
    curseurY += 24.f;
}

std::vector<ChampTexte*> Interface::ajouterChamps(
    const std::vector<std::pair<std::string, std::string>>& definitions)
{
    std::vector<ChampTexte*> crees;
    const float n = static_cast<float>(definitions.size());
    const float largeur = (LARGEUR_CONTENU - (n - 1.f) * 10.f) / n;
    float x = MARGE_PANNEAU;

    for (const auto& [libelle, exemple] : definitions)
    {
        auto champ = std::make_unique<ChampTexte>(police, traduction, libelle, exemple);
        champ->setRect({{x, curseurY + ChampTexte::HAUTEUR_LIBELLE}, {largeur, HAUTEUR_CHAMP}});

        crees.push_back(champ.get());
        champs.push_back(champ.get());
        widgetsPanneau.push_back(std::move(champ));

        x += largeur + 10.f;
    }

    curseurY += ChampTexte::HAUTEUR_LIBELLE + HAUTEUR_CHAMP + 12.f;
    return crees;
}

void Interface::ajouterBoutons(const std::vector<ActionBouton>& actions, bool premierPrincipal)
{
    const float n = static_cast<float>(actions.size());
    const float largeur = (LARGEUR_CONTENU - (n - 1.f) * ESPACE) / n;
    float x = MARGE_PANNEAU;

    for (std::size_t i = 0; i < actions.size(); i++)
    {
        const StyleBouton style = (premierPrincipal && i == 0) ? StyleBouton::Primaire : StyleBouton::Normal;
        auto bouton = std::make_unique<Bouton>(police, traduction, actions[i].first, actions[i].second, style);
        bouton->setRect({{x, curseurY}, {largeur, HAUTEUR_BOUTON}});
        widgetsPanneau.push_back(std::move(bouton));
        x += largeur + ESPACE;
    }

    curseurY += HAUTEUR_BOUTON + ESPACE;
}

std::optional<int> Interface::lireRequis(ChampTexte* champ)
{
    std::optional<int> valeur = champ->getValeur();

    if (!valeur)
        controleur.champManquant(champ->getCleLibelle());

    return valeur;
}

void Interface::ajouterOutils(bool avecCercle)
{
    ajouterSection("section.outils");

    std::vector<ActionBouton> outils;

    if (avecCercle)
        outils.push_back({"bouton.cercle", [this]() { controleur.grapheDisposerEnCercle(); }});

    outils.push_back({"bouton.aleatoire", [this]() { controleur.remplirAleatoirement(); }});
    outils.push_back({"bouton.vider", [this]() { controleur.vider(); }});

    ajouterBoutons(outils);
}

void Interface::construirePanneau()
{
    // Keep what the user typed when the panel is rebuilt for a language switch.
    std::vector<std::string> anciensContenus;
    for (const ChampTexte* champ : champs)
        anciensContenus.push_back(champ->getContenu());

    const bool memeStructure = typePanneau == controleur.getTypeActif();
    typePanneau = controleur.getTypeActif();

    widgetsPanneau.clear();
    champs.clear();
    curseurY = HAUTEUR_BARRE + 20.f;

    switch (controleur.getTypeActif())
    {
        case TypeStructure::Array:            construireArray(); break;
        case TypeStructure::LinkedList:       construireListe(); break;
        case TypeStructure::Stack:            construirePile(); break;
        case TypeStructure::Queue:            construireFile(); break;
        case TypeStructure::BinarySearchTree: construireArbre(); break;
        case TypeStructure::Graph:            construireGraphe(); break;
    }

    if (memeStructure && anciensContenus.size() == champs.size())
    {
        for (std::size_t i = 0; i < champs.size(); i++)
            champs[i]->setContenu(anciensContenus[i]);
    }

    for (auto& [type, onglet] : onglets)
        onglet->setSelectionne(type == controleur.getTypeActif());

    disposerBarreHaut();
    reconstructionDemandee = false;
}

void Interface::demanderReconstruction()
{
    reconstructionDemandee = true;
}

void Interface::construireArray()
{
    ajouterTitre("onglet.array");
    ajouterTexte("desc.array", 13, Theme::texteSecondaire);
    ajouterSection("section.operations");

    auto c = ajouterChamps({{"champ.valeur", "exemple.valeur"}, {"champ.indice", "exemple.fin"}});
    ChampTexte* valeur = c[0];
    ChampTexte* indice = c[1];

    auto inserer = [this, valeur, indice]()
    {
        if (auto v = lireRequis(valeur))
        {
            if (controleur.arrayInserer(indice->getValeur(), *v))
                valeur->effacer();
        }
    };

    valeur->setActionEntree(inserer);
    indice->setActionEntree(inserer);

    ajouterBoutons({
        {"bouton.inserer", inserer},
        {"bouton.supprimer", [this, indice]() { if (auto i = lireRequis(indice)) controleur.arraySupprimer(*i); }},
    }, true);
    ajouterBoutons({
        {"bouton.rechercher", [this, valeur]() { if (auto v = lireRequis(valeur)) controleur.arrayRechercher(*v); }},
        {"bouton.lire", [this, indice]() { if (auto i = lireRequis(indice)) controleur.arrayLire(*i); }},
    });

    ajouterOutils();
}

void Interface::construireListe()
{
    ajouterTitre("onglet.liste");
    ajouterTexte("desc.liste", 13, Theme::texteSecondaire);
    ajouterSection("section.operations");

    auto c = ajouterChamps({{"champ.valeur", "exemple.valeur"}, {"champ.position", "exemple.zero"}});
    ChampTexte* valeur = c[0];
    ChampTexte* position = c[1];

    auto insererQueue = [this, valeur]()
    {
        if (auto v = lireRequis(valeur))
        {
            if (controleur.listeInsererQueue(*v))
                valeur->effacer();
        }
    };

    valeur->setActionEntree(insererQueue);

    ajouterBoutons({
        {"bouton.insererQueue", insererQueue},
        {"bouton.insererTete", [this, valeur]()
            {
                if (auto v = lireRequis(valeur))
                {
                    if (controleur.listeInsererTete(*v))
                        valeur->effacer();
                }
            }},
    }, true);
    ajouterBoutons({
        {"bouton.supprimer", [this, position]() { if (auto p = lireRequis(position)) controleur.listeSupprimer(*p); }},
        {"bouton.rechercher", [this, valeur]() { if (auto v = lireRequis(valeur)) controleur.listeRechercher(*v); }},
    });

    ajouterOutils();
}

void Interface::construirePile()
{
    ajouterTitre("onglet.pile");
    ajouterTexte("desc.pile", 13, Theme::texteSecondaire);
    ajouterSection("section.operations");

    ChampTexte* valeur = ajouterChamps({{"champ.valeur", "exemple.valeur"}})[0];

    auto empiler = [this, valeur]()
    {
        if (auto v = lireRequis(valeur))
        {
            if (controleur.pileEmpiler(*v))
                valeur->effacer();
        }
    };

    valeur->setActionEntree(empiler);

    ajouterBoutons({
        {"bouton.empiler", empiler},
        {"bouton.depiler", [this]() { controleur.pileDepiler(); }},
    }, true);
    ajouterBoutons({
        {"bouton.sommetPile", [this]() { controleur.pileSommet(); }},
    });

    ajouterOutils();
}

void Interface::construireFile()
{
    ajouterTitre("onglet.file");
    ajouterTexte("desc.file", 13, Theme::texteSecondaire);
    ajouterSection("section.operations");

    ChampTexte* valeur = ajouterChamps({{"champ.valeur", "exemple.valeur"}})[0];

    auto enfiler = [this, valeur]()
    {
        if (auto v = lireRequis(valeur))
        {
            if (controleur.fileEnfiler(*v))
                valeur->effacer();
        }
    };

    valeur->setActionEntree(enfiler);

    ajouterBoutons({
        {"bouton.enfiler", enfiler},
        {"bouton.defiler", [this]() { controleur.fileDefiler(); }},
    }, true);
    ajouterBoutons({
        {"bouton.premier", [this]() { controleur.filePremier(); }},
    });

    ajouterOutils();
}

void Interface::construireArbre()
{
    ajouterTitre("onglet.arbre");
    ajouterTexte("desc.arbre", 13, Theme::texteSecondaire);
    ajouterSection("section.operations");

    ChampTexte* valeur = ajouterChamps({{"champ.valeur", "exemple.valeur"}})[0];

    auto inserer = [this, valeur]()
    {
        if (auto v = lireRequis(valeur))
        {
            if (controleur.arbreInserer(*v))
                valeur->effacer();
        }
    };

    valeur->setActionEntree(inserer);

    ajouterBoutons({
        {"bouton.inserer", inserer},
        {"bouton.supprimer", [this, valeur]() { if (auto v = lireRequis(valeur)) controleur.arbreSupprimer(*v); }},
    }, true);
    ajouterBoutons({
        {"bouton.rechercher", [this, valeur]() { if (auto v = lireRequis(valeur)) controleur.arbreRechercher(*v); }},
        {"bouton.infixe", [this]() { controleur.arbreParcoursInfixe(); }},
    });

    ajouterOutils();
}

void Interface::construireGraphe()
{
    ajouterTitre("onglet.graphe");
    ajouterTexte("desc.graphe", 13, Theme::texteSecondaire);

    ajouterSection("section.sommets");
    ChampTexte* sommet = ajouterChamps({{"champ.sommet", "exemple.valeur"}})[0];

    auto ajouterSommet = [this, sommet]()
    {
        if (auto id = lireRequis(sommet))
        {
            if (controleur.grapheAjouterSommet(*id))
                sommet->effacer();
        }
    };

    sommet->setActionEntree(ajouterSommet);

    ajouterBoutons({
        {"bouton.ajouter", ajouterSommet},
        {"bouton.supprimer", [this, sommet]() { if (auto id = lireRequis(sommet)) controleur.grapheSupprimerSommet(*id); }},
    }, true);

    ajouterSection("section.aretes");
    auto c = ajouterChamps({
        {"champ.source", "exemple.zero"},
        {"champ.destination", "exemple.zero"},
        {"champ.poids", "exemple.un"},
    });
    ChampTexte* source = c[0];
    ChampTexte* destination = c[1];
    ChampTexte* poids = c[2];

    auto ajouterArete = [this, source, destination, poids]()
    {
        auto s = lireRequis(source);
        if (!s)
            return;

        auto d = lireRequis(destination);
        if (!d)
            return;

        controleur.grapheAjouterArete(*s, *d, poids->getValeur().value_or(1));
    };

    source->setActionEntree(ajouterArete);
    destination->setActionEntree(ajouterArete);
    poids->setActionEntree(ajouterArete);

    ajouterBoutons({
        {"bouton.ajouter", ajouterArete},
        {"bouton.supprimer", [this, source, destination]()
            {
                auto s = lireRequis(source);
                if (!s)
                    return;

                if (auto d = lireRequis(destination))
                    controleur.grapheSupprimerArete(*s, *d);
            }},
    }, true);

    ajouterSection("section.algorithmes");
    ajouterTexte("aide.depart", 12, Theme::texteDesactive);
    ajouterBoutons({
        {"bouton.bfs", [this, source]() { if (auto s = lireRequis(source)) controleur.grapheBFS(*s); }},
        {"bouton.dfs", [this, source]() { if (auto s = lireRequis(source)) controleur.grapheDFS(*s); }},
        {"bouton.dijkstra", [this, source]() { if (auto s = lireRequis(source)) controleur.grapheDijkstra(*s); }},
    });

    ajouterOutils(true);
}

// ==========================================
// EVENTS
// ==========================================

void Interface::focusSuivant()
{
    if (champs.empty())
        return;

    auto it = std::find_if(champs.begin(), champs.end(), [](const ChampTexte* c) { return c->aFocus(); });
    std::size_t suivant = 0;

    if (it != champs.end())
    {
        suivant = (static_cast<std::size_t>(it - champs.begin()) + 1) % champs.size();
        (*it)->setFocus(false);
    }

    champs[suivant]->setFocus(true);
}

void Interface::gererEvenement(const sf::Event& evenement)
{
    if (const auto* touche = evenement.getIf<sf::Event::KeyPressed>())
    {
        if (touche->code == sf::Keyboard::Key::Tab)
        {
            focusSuivant();
            return;
        }
    }

    for (auto& [type, onglet] : onglets)
        onglet->gererEvenement(evenement);

    boutonLangue->gererEvenement(evenement);

    for (auto& widget : widgetsPanneau)
        widget->gererEvenement(evenement);

    if (reconstructionDemandee)
        construirePanneau();
}

// ==========================================
// DRAWING
// ==========================================

void Interface::dessiner(sf::RenderTarget& cible) const
{
    dessinerBarreHaut(cible);
    dessinerPanneau(cible);
    dessinerStatut(cible);
}

void Interface::dessinerBarreHaut(sf::RenderTarget& cible) const
{
    sf::RectangleShape fond({taille.x, HAUTEUR_BARRE});
    fond.setFillColor(Theme::barreHaut);
    cible.draw(fond);

    sf::RectangleShape bordure({taille.x, 1.f});
    bordure.setPosition({0.f, HAUTEUR_BARRE - 1.f});
    bordure.setFillColor(Theme::separateur);
    cible.draw(bordure);

    sf::Text titre(police, "DataViz", 22);
    titre.setFillColor(Theme::texte);
    titre.setPosition({MARGE_PANNEAU, 6.f});
    cible.draw(titre);

    sf::Text suffixe(police, "UIT", 22);
    suffixe.setFillColor(Theme::accent);
    suffixe.setPosition({MARGE_PANNEAU + titre.getLocalBounds().size.x + 2.f, 6.f});
    cible.draw(suffixe);

    sf::Text sousTitre(police, traduction.texte("app.sousTitre"), 11);
    sousTitre.setFillColor(Theme::texteSecondaire);
    sousTitre.setPosition({MARGE_PANNEAU, 34.f});
    cible.draw(sousTitre);

    for (const auto& [type, onglet] : onglets)
        onglet->dessiner(cible);

    boutonLangue->dessiner(cible);
}

void Interface::dessinerPanneau(sf::RenderTarget& cible) const
{
    const float hauteur = taille.y - HAUTEUR_BARRE - HAUTEUR_STATUT;

    sf::RectangleShape fond({LARGEUR_PANNEAU, hauteur});
    fond.setPosition({0.f, HAUTEUR_BARRE});
    fond.setFillColor(Theme::panneau);
    cible.draw(fond);

    sf::RectangleShape bordure({1.f, hauteur});
    bordure.setPosition({LARGEUR_PANNEAU - 1.f, HAUTEUR_BARRE});
    bordure.setFillColor(Theme::separateur);
    cible.draw(bordure);

    for (const auto& widget : widgetsPanneau)
        widget->dessiner(cible);

    const sf::String aide = Etiquette::couperLignes(police, traduction.texte("aide.entree"), 12, LARGEUR_CONTENU);
    sf::Text texteAide(police, aide, 12);
    texteAide.setFillColor(Theme::texteDesactive);
    const float hauteurAide = texteAide.getLocalBounds().position.y + texteAide.getLocalBounds().size.y;
    texteAide.setPosition({MARGE_PANNEAU, taille.y - HAUTEUR_STATUT - hauteurAide - 14.f});
    cible.draw(texteAide);
}

void Interface::dessinerStatut(sf::RenderTarget& cible) const
{
    const float y = taille.y - HAUTEUR_STATUT;

    sf::RectangleShape fond({taille.x, HAUTEUR_STATUT});
    fond.setPosition({0.f, y});
    fond.setFillColor(Theme::barreHaut);
    cible.draw(fond);

    sf::RectangleShape bordure({taille.x, 1.f});
    bordure.setPosition({0.f, y});
    bordure.setFillColor(Theme::separateur);
    cible.draw(bordure);

    const Message& message = controleur.getMessage();

    sf::Color couleur = Theme::info;
    if (message.type == TypeMessage::Succes)
        couleur = Theme::succes;
    else if (message.type == TypeMessage::Erreur)
        couleur = Theme::erreur;

    sf::CircleShape pastille(5.f);
    pastille.setOrigin({5.f, 5.f});
    pastille.setPosition({MARGE_PANNEAU + 5.f, y + HAUTEUR_STATUT / 2.f});
    pastille.setFillColor(couleur);
    cible.draw(pastille);

    sf::Text texte(police, traduction.formater(message.cle, message.arguments), 14);
    texte.setFillColor(message.type == TypeMessage::Info ? Theme::texte : couleur);
    const sf::FloatRect bornes = sf::Text(police, "Ag", 14).getLocalBounds();
    texte.setPosition({MARGE_PANNEAU + 20.f,
                       std::round(y + HAUTEUR_STATUT / 2.f - bornes.position.y - bornes.size.y / 2.f)});
    cible.draw(texte);
}
