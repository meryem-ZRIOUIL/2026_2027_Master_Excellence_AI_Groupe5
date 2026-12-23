#include "dataviz/visualization/Interface.h"

#include "dataviz/application/Controleur.h"
#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace
{
    constexpr float MARGE_PANNEAU = 18.f;
    constexpr float LARGEUR_CONTENU = Interface::LARGEUR_PANNEAU - 2.f * MARGE_PANNEAU;
    constexpr float HAUTEUR_BOUTON = 34.f;
    constexpr float HAUTEUR_BOUTON_ALGO = 30.f;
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

    // Section heading: small neon label followed by a thin line.
    class EnteteSection : public Widget
    {
    private:
        const Polices& polices;
        const Traduction& traduction;
        std::string cle;
        sf::Vector2f position;
        float largeur;

    public:
        EnteteSection(const Polices& polices, const Traduction& traduction, std::string cle,
                      sf::Vector2f position, float largeur)
            : polices(polices), traduction(traduction), cle(std::move(cle)), position(position), largeur(largeur)
        {
        }

        void gererEvenement(const sf::Event&) override {}

        void dessiner(sf::RenderTarget& cible) const override
        {
            sf::Text texte(polices.titre, traduction.texte(cle), 11);
            texte.setFillColor(Theme::titreSection);
            texte.setLetterSpacing(Theme::estClair() ? 1.3f : 1.8f);
            texte.setPosition({position.x, position.y});
            cible.draw(texte);

            const float fin = position.x + texte.getLocalBounds().size.x + 10.f;
            Dessin::ligne(cible, {fin, position.y + 8.f}, {position.x + largeur, position.y + 8.f}, 1.f,
                          Theme::estClair() ? Theme::separateur : Dessin::avecAlpha(Theme::cyan, 0.3f));
        }
    };
}

Interface::Interface(const Polices& polices, Traduction& traduction, Controleur& controleur)
    : polices(polices), traduction(traduction), controleur(controleur),
      menu(polices, traduction), dialogue(polices, traduction)
{
    const TypeStructure types[] = {
        TypeStructure::Array, TypeStructure::LinkedList, TypeStructure::Stack,
        TypeStructure::Queue, TypeStructure::BinarySearchTree, TypeStructure::Graph,
    };

    for (TypeStructure type : types)
    {
        auto bouton = std::make_unique<Bouton>(polices.texte, traduction, cleOnglet(type),
            [this, type]() { this->controleur.selectionnerStructure(type); }, StyleBouton::Onglet);

        onglets.emplace_back(type, std::move(bouton));
    }

    boutonLangue = std::make_unique<Bouton>(polices.texte, traduction, "langue.bouton",
        [this]()
        {
            this->traduction.basculer();
            demanderReconstruction();
        });
    boutonLangue->setTailleTexte(13);

    boutonTheme = std::make_unique<Bouton>(polices.texte, traduction, "theme.versClair", []() { Theme::basculer(); });
    boutonTheme->setTailleTexte(13);

    boutonAccueil = std::make_unique<BoutonIcone>(Icone::Accueil, [this]() { this->controleur.retourAccueil(); });

    boutonPrecedent = std::make_unique<BoutonIcone>(Icone::Precedent, [this]() { this->controleur.etapePrecedente(); });
    boutonLecture = std::make_unique<BoutonIcone>(Icone::Lecture, [this]() { this->controleur.basculerLecture(); }, true);
    boutonSuivant = std::make_unique<BoutonIcone>(Icone::Suivant, [this]() { this->controleur.etapeSuivante(); });
    boutonFin = std::make_unique<BoutonIcone>(Icone::Fin, [this]() { this->controleur.terminerAnimation(); });

    glissiereVitesse = std::make_unique<Glissiere>();
    glissiereVitesse->setSurChangement([this](float valeur)
    {
        const float minimum = MoteurAnimation::VITESSE_MIN;
        const float maximum = MoteurAnimation::VITESSE_MAX;
        this->controleur.reglerVitesse(minimum * std::pow(maximum / minimum, valeur));
    });

    panneauLecon = std::make_unique<PanneauLecon>(polices, traduction, PanneauLecon::Actions{
        [this]() { this->controleur.fermerLecon(); },
        [this]() { this->controleur.basculerDetail(); },
        [this]() { this->controleur.basculerPrediction(); },
        [this]() { this->controleur.passerQuestion(); },
        [this](bool reponse) { this->controleur.repondreCondition(reponse); },
        [this](int ligne) { this->controleur.repondreLigne(ligne); },
        [this]() { this->controleur.repondreCible(std::nullopt); },
    });

    const float vitesse = controleur.getMoteur().getVitesse();
    glissiereVitesse->setValeur(std::log(vitesse / MoteurAnimation::VITESSE_MIN) /
                                std::log(MoteurAnimation::VITESSE_MAX / MoteurAnimation::VITESSE_MIN));
}

// ==========================================
// LAYOUT
// ==========================================

void Interface::disposer(sf::Vector2f tailleFenetre)
{
    taille = tailleFenetre;
    disposerBarreHaut();
    disposerLecture();

    const sf::FloatRect canvas = getZoneCanvas();
    panneauLecon->setModes(controleur.estEnDetailOperations(), controleur.estEnPrediction());
    panneauLecon->disposer({{0.f, HAUTEUR_BARRE}, {PanneauLecon::LARGEUR, taille.y - HAUTEUR_BARRE - HAUTEUR_STATUT}},
                           {{canvas.position.x, canvas.position.y + canvas.size.y},
                            {canvas.size.x, PanneauLecon::HAUTEUR_EXPLICATION}});
    dialogue.setTailleFenetre(tailleFenetre);
}

void Interface::disposerBarreHaut()
{
    boutonAccueil->setRect({{16.f, 13.f}, {34.f, 34.f}});

    float x = 306.f;

    for (auto& [type, onglet] : onglets)
    {
        const float largeur = std::max(80.f, onglet->largeurIdeale());
        onglet->setRect({{x, 10.f}, {largeur, HAUTEUR_BARRE - 20.f}});
        x += largeur + 4.f;
    }

    const float largeurLangue = boutonLangue->largeurIdeale();
    boutonLangue->setRect({{taille.x - largeurLangue - 16.f, 15.f}, {largeurLangue, HAUTEUR_BARRE - 30.f}});

    boutonTheme->setCle(Theme::estClair() ? "theme.versSombre" : "theme.versClair");
    const float largeurTheme = boutonTheme->largeurIdeale();
    boutonTheme->setRect({{taille.x - largeurLangue - largeurTheme - 24.f, 15.f}, {largeurTheme, HAUTEUR_BARRE - 30.f}});
}

void Interface::disposerLecture()
{
    const sf::FloatRect canvas = getZoneCanvas();
    const float y = hautLecture();
    const float centreY = y + HAUTEUR_LECTURE / 2.f;
    float x = canvas.position.x + 22.f;

    boutonPrecedent->setRect({{x, centreY - 17.f}, {34.f, 34.f}});
    x += 34.f + 8.f;
    boutonLecture->setRect({{x, centreY - 22.f}, {44.f, 44.f}});
    x += 44.f + 8.f;
    boutonSuivant->setRect({{x, centreY - 17.f}, {34.f, 34.f}});
    x += 34.f + 8.f;
    boutonFin->setRect({{x, centreY - 17.f}, {34.f, 34.f}});
    x += 34.f + 34.f;

    glissiereVitesse->setRect({{x, centreY + 4.f}, {130.f, 12.f}});
    x += 130.f + 62.f;

    const float finProgression = canvas.position.x + canvas.size.x - 90.f;
    rectProgression = sf::FloatRect({x, centreY - 9.f}, {std::max(40.f, finProgression - x), 18.f});
}

float Interface::hautLecture() const
{
    return taille.y - HAUTEUR_STATUT - HAUTEUR_LECTURE;
}

void Interface::nouvelleLecon()
{
    for (ChampTexte* champ : champs)
        champ->setFocus(false);

    panneauLecon->recommencer();
}

sf::FloatRect Interface::getZoneCanvas() const
{
    if (!controleur.getLecon())
        return getZoneCanvasLibre();

    return {{PanneauLecon::LARGEUR, HAUTEUR_BARRE},
            {std::max(0.f, taille.x - PanneauLecon::LARGEUR),
             std::max(0.f, hautLecture() - HAUTEUR_BARRE - PanneauLecon::HAUTEUR_EXPLICATION)}};
}

sf::FloatRect Interface::getZoneCanvasLibre() const
{
    return {{LARGEUR_PANNEAU, HAUTEUR_BARRE},
            {std::max(0.f, taille.x - LARGEUR_PANNEAU),
             std::max(0.f, taille.y - HAUTEUR_BARRE - HAUTEUR_LECTURE - HAUTEUR_STATUT)}};
}

sf::Vector2f Interface::getTaille() const
{
    return taille;
}

// ==========================================
// PANEL BUILDERS
// ==========================================

void Interface::ajouterTitre(const std::string& cle)
{
    auto titre = std::make_unique<Etiquette>(polices.titre, traduction, cle, 18, Theme::texte);
    titre->setPosition({MARGE_PANNEAU, curseurY});
    widgetsPanneau.push_back(std::move(titre));
    curseurY += 32.f;
}

void Interface::ajouterTexte(const std::string& cle, unsigned int tailleTexte, sf::Color couleur)
{
    auto texte = std::make_unique<Etiquette>(polices.texte, traduction, cle, tailleTexte, couleur);
    texte->setPosition({MARGE_PANNEAU, curseurY});
    texte->setLargeurMax(LARGEUR_CONTENU);
    curseurY += texte->hauteur() + 6.f;
    widgetsPanneau.push_back(std::move(texte));
}

void Interface::ajouterSection(const std::string& cle)
{
    curseurY += 8.f;
    widgetsPanneau.push_back(std::make_unique<EnteteSection>(polices, traduction, cle,
                                                             sf::Vector2f(MARGE_PANNEAU, curseurY), LARGEUR_CONTENU));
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
        auto champ = std::make_unique<ChampTexte>(polices.texte, traduction, libelle, exemple);
        champ->setRect({{x, curseurY + ChampTexte::HAUTEUR_LIBELLE}, {largeur, HAUTEUR_CHAMP}});

        crees.push_back(champ.get());
        champs.push_back(champ.get());
        widgetsPanneau.push_back(std::move(champ));

        x += largeur + 10.f;
    }

    curseurY += ChampTexte::HAUTEUR_LIBELLE + HAUTEUR_CHAMP + 10.f;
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
        auto bouton = std::make_unique<Bouton>(polices.texte, traduction, actions[i].first, actions[i].second, style);
        bouton->setRect({{x, curseurY}, {largeur, HAUTEUR_BOUTON}});
        bouton->setTailleTexte(13);
        widgetsPanneau.push_back(std::move(bouton));
        x += largeur + ESPACE;
    }

    curseurY += HAUTEUR_BOUTON + ESPACE;
}

void Interface::ajouterAlgorithmes(const std::vector<std::pair<std::string, std::function<void()>>>& algorithmes)
{
    constexpr int colonnes = 2;
    const float largeur = (LARGEUR_CONTENU - ESPACE) / colonnes;

    for (std::size_t i = 0; i < algorithmes.size(); i++)
    {
        const int colonne = static_cast<int>(i) % colonnes;
        auto bouton = std::make_unique<Bouton>(polices.texte, traduction, algorithmes[i].first,
                                               algorithmes[i].second, StyleBouton::Discret);
        bouton->setRect({{MARGE_PANNEAU + colonne * (largeur + ESPACE), curseurY}, {largeur, HAUTEUR_BOUTON_ALGO}});
        bouton->setTailleTexte(12);
        widgetsPanneau.push_back(std::move(bouton));

        if (colonne == colonnes - 1 || i + 1 == algorithmes.size())
            curseurY += HAUTEUR_BOUTON_ALGO + 6.f;
    }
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

    ajouterSection("section.mode");
    ajouterAlgorithmes({
        {controleur.estEnApprentissage() ? "mode.apprentissage" : "mode.libre",
         [this]() { controleur.basculerApprentissage(); demanderReconstruction(); }},
        {controleur.estEnPrediction() ? "lecon.prediction.oui" : "lecon.prediction.non",
         [this]() { controleur.basculerPrediction(); demanderReconstruction(); }},
    });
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
    curseurY = HAUTEUR_BARRE + 18.f;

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
    ajouterTexte("desc.array", 12, Theme::texteSecondaire);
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

    ajouterSection("section.tris");
    auto lancer = [this](IdAlgorithme id) { return [this, id]() { controleur.lancerAlgorithme(id, std::nullopt); }; };
    ajouterAlgorithmes({
        {"algo.bulles", lancer(IdAlgorithme::TriBulles)},
        {"algo.selection", lancer(IdAlgorithme::TriSelection)},
        {"algo.insertion", lancer(IdAlgorithme::TriInsertion)},
        {"algo.fusion", lancer(IdAlgorithme::TriFusion)},
        {"algo.rapide", lancer(IdAlgorithme::TriRapide)},
    });

    ajouterSection("section.recherches");
    ajouterAlgorithmes({
        {"algo.lineaire", [this, valeur]() { if (auto v = lireRequis(valeur)) controleur.lancerAlgorithme(IdAlgorithme::RechercheLineaire, *v); }},
        {"algo.dichotomique", [this, valeur]() { if (auto v = lireRequis(valeur)) controleur.lancerAlgorithme(IdAlgorithme::RechercheDichotomique, *v); }},
    });

    ajouterOutils();
}

void Interface::construireListe()
{
    ajouterTitre("onglet.liste");
    ajouterTexte("desc.liste", 12, Theme::texteSecondaire);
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
        {"bouton.insererPosition", [this, valeur, position]()
            {
                auto v = lireRequis(valeur);
                if (!v)
                    return;

                if (auto p = lireRequis(position))
                {
                    if (controleur.listeInsererPosition(*p, *v))
                        valeur->effacer();
                }
            }},
        {"bouton.supprimer", [this, position]() { if (auto p = lireRequis(position)) controleur.listeSupprimer(*p); }},
    });
    ajouterBoutons({
        {"bouton.rechercher", [this, valeur]() { if (auto v = lireRequis(valeur)) controleur.listeRechercher(*v); }},
    });

    ajouterSection("section.algorithmes");
    ajouterAlgorithmes({
        {"algo.milieu", [this]() { controleur.lancerAlgorithme(IdAlgorithme::ListeMilieu, std::nullopt); }},
        {"algo.inverser", [this]() { controleur.lancerAlgorithme(IdAlgorithme::ListeInverser, std::nullopt); }},
    });

    ajouterOutils();
}

void Interface::construirePile()
{
    ajouterTitre("onglet.pile");
    ajouterTexte("desc.pile", 12, Theme::texteSecondaire);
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
    ajouterTexte("desc.file", 12, Theme::texteSecondaire);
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
    ajouterTexte("desc.arbre", 12, Theme::texteSecondaire);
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
    });

    ajouterSection("section.parcours");
    auto lancer = [this](IdAlgorithme id) { return [this, id]() { controleur.lancerAlgorithme(id, std::nullopt); }; };
    ajouterAlgorithmes({
        {"algo.prefixe", lancer(IdAlgorithme::ArbrePrefixe)},
        {"algo.infixe", lancer(IdAlgorithme::ArbreInfixe)},
        {"algo.suffixe", lancer(IdAlgorithme::ArbreSuffixe)},
        {"algo.largeur", lancer(IdAlgorithme::ArbreLargeur)},
        {"algo.minimum", lancer(IdAlgorithme::ArbreMinimum)},
        {"algo.maximum", lancer(IdAlgorithme::ArbreMaximum)},
        {"algo.hauteur", lancer(IdAlgorithme::ArbreHauteur)},
    });

    ajouterOutils();
}

void Interface::construireGraphe()
{
    ajouterTitre("onglet.graphe");
    ajouterTexte("desc.graphe", 12, Theme::texteSecondaire);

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
    auto depuis = [this, source](IdAlgorithme id)
    {
        return [this, source, id]() { controleur.lancerAlgorithme(id, source->getValeur()); };
    };
    ajouterAlgorithmes({
        {"algo.bfs", depuis(IdAlgorithme::GrapheBFS)},
        {"algo.dfs", depuis(IdAlgorithme::GrapheDFS)},
        {"algo.dijkstra", depuis(IdAlgorithme::GrapheDijkstra)},
        {"algo.topologique", [this]() { controleur.lancerAlgorithme(IdAlgorithme::GrapheTopologique, std::nullopt); }},
    });

    ajouterOutils(true);
}

// ==========================================
// POPUPS
// ==========================================

void Interface::ouvrirMenu(sf::Vector2f position, std::vector<ItemMenu> items)
{
    menu.ouvrir(position, std::move(items), taille);
}

void Interface::ouvrirDialogue(std::string cleTitre, std::vector<std::string> argumentsTitre,
                               const std::vector<ChampDialogue>& champsDialogue,
                               std::function<void(const std::vector<int>&)> surValidation)
{
    menu.fermer();
    dialogue.ouvrir(std::move(cleTitre), std::move(argumentsTitre), champsDialogue, std::move(surValidation));
}

bool Interface::popupOuvert() const
{
    return menu.estOuvert() || dialogue.estOuvert();
}

bool Interface::champActif() const
{
    return !controleur.getLecon() && std::any_of(champs.begin(), champs.end(), [](const ChampTexte* c) { return c->aFocus(); });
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

bool Interface::gererEvenement(const sf::Event& evenement)
{
    if (dialogue.estOuvert())
    {
        dialogue.gererEvenement(evenement);
        return true;
    }

    if (menu.gererEvenement(evenement))
        return true;

    if (const auto* touche = evenement.getIf<sf::Event::KeyPressed>(); touche && !controleur.getLecon())
    {
        if (touche->code == sf::Keyboard::Key::Tab)
        {
            focusSuivant();
            return false;
        }
    }

    for (auto& [type, onglet] : onglets)
        onglet->gererEvenement(evenement);

    boutonLangue->gererEvenement(evenement);
    boutonTheme->gererEvenement(evenement);
    boutonAccueil->gererEvenement(evenement);

    boutonPrecedent->gererEvenement(evenement);
    boutonLecture->gererEvenement(evenement);
    boutonSuivant->gererEvenement(evenement);
    boutonFin->gererEvenement(evenement);
    glissiereVitesse->gererEvenement(evenement);

    if (controleur.getLecon())
    {
        panneauLecon->gererEvenement(evenement, *controleur.getLecon());
    }
    else
    {
        for (auto& widget : widgetsPanneau)
            widget->gererEvenement(evenement);
    }

    if (reconstructionDemandee)
    {
        construirePanneau();
        disposerLecture();
    }

    return false;
}

void Interface::mettreAJour(float dt)
{
    temps += dt;

    // The structure can change from outside an event (coming from the home page).
    if (reconstructionDemandee)
    {
        construirePanneau();
        disposerLecture();
    }

    if (controleur.getLecon())
        panneauLecon->mettreAJour(*controleur.getLecon());

    menu.mettreAJour(dt);
    dialogue.mettreAJour(dt);

    const MoteurAnimation& moteur = controleur.getMoteur();
    const bool aDesEtapes = moteur.aDesEtapes();

    boutonPrecedent->setActif(aDesEtapes);
    boutonSuivant->setActif(aDesEtapes);
    boutonFin->setActif(aDesEtapes && moteur.estEnCours());
    boutonLecture->setActif(aDesEtapes);

    if (moteur.estEnCours() && !moteur.estEnPause())
        boutonLecture->setIcone(Icone::Pause);
    else if (moteur.estEnCours())
        boutonLecture->setIcone(Icone::Lecture);
    else
        boutonLecture->setIcone(aDesEtapes ? Icone::Rejouer : Icone::Lecture);
}

// ==========================================
// DRAWING
// ==========================================

void Interface::dessiner(sf::RenderTarget& cible) const
{
    dessinerBarreHaut(cible);

    if (controleur.getLecon())
        panneauLecon->dessiner(cible, *controleur.getLecon());
    else
        dessinerPanneau(cible);

    dessinerLecture(cible);
    dessinerStatut(cible);
}

void Interface::dessinerPopups(sf::RenderTarget& cible) const
{
    menu.dessiner(cible);
    dialogue.dessiner(cible);
}

void Interface::dessinerBarreHaut(sf::RenderTarget& cible) const
{
    Dessin::degradeVertical(cible, {{0.f, 0.f}, {taille.x, HAUTEUR_BARRE}}, Theme::barreHaut, Theme::barreBas);

    // Animated neon line under the bar
    const float pulse = 0.5f + 0.5f * std::sin(temps * 1.6f);
    Dessin::ligne(cible, {0.f, HAUTEUR_BARRE - 1.f}, {taille.x, HAUTEUR_BARRE - 1.f}, 1.f, Theme::separateur);
    const float x = std::fmod(temps * 220.f, taille.x + 300.f) - 150.f;
    if (!Theme::estClair())
        Dessin::ligne(cible, {std::max(0.f, x - 120.f), HAUTEUR_BARRE - 1.f}, {std::min(taille.x, x + 120.f), HAUTEUR_BARRE - 1.f},
                  2.f, Dessin::avecAlpha(Theme::cyan, 0.35f + 0.4f * pulse));

    boutonAccueil->dessiner(cible);

    const bool clair = Theme::estClair();
    sf::Text logo(polices.titre, clair ? "DataViz" : "DATAVIZ", 19);
    logo.setFillColor(Theme::texte);
    logo.setLetterSpacing(clair ? 1.f : 1.5f);
    logo.setPosition({60.f, 11.f});
    cible.draw(logo);

    sf::Text suffixe(polices.titre, "UIT", 19);
    suffixe.setFillColor(clair ? Theme::texte : Theme::cyan);
    suffixe.setLetterSpacing(clair ? 1.f : 1.5f);
    suffixe.setPosition({60.f + logo.getLocalBounds().size.x + (clair ? 2.f : 6.f), 11.f});
    cible.draw(suffixe);

    Dessin::texteGauche(cible, polices.texte, traduction.texte("app.sousTitre"), 10,
                        {61.f, 44.f}, Theme::texteSecondaire);

    for (const auto& [type, onglet] : onglets)
        onglet->dessiner(cible);

    boutonLangue->dessiner(cible);
    boutonTheme->dessiner(cible);
}

void Interface::dessinerPanneau(sf::RenderTarget& cible) const
{
    const float hauteur = taille.y - HAUTEUR_BARRE - HAUTEUR_STATUT;

    Dessin::degradeVertical(cible, {{0.f, HAUTEUR_BARRE}, {LARGEUR_PANNEAU, hauteur}}, Theme::panneau, Theme::barreBas);
    Dessin::ligne(cible, {LARGEUR_PANNEAU - 1.f, HAUTEUR_BARRE}, {LARGEUR_PANNEAU - 1.f, HAUTEUR_BARRE + hauteur}, 1.f,
                  Theme::separateur);

    for (const auto& widget : widgetsPanneau)
        widget->dessiner(cible);
}

void Interface::dessinerLecture(sf::RenderTarget& cible) const
{
    const sf::FloatRect canvas = getZoneCanvas();
    const float y = hautLecture();

    Dessin::degradeVertical(cible, {{canvas.position.x, y}, {canvas.size.x, HAUTEUR_LECTURE}}, Theme::barreHaut, Theme::barreBas);
    Dessin::ligne(cible, {canvas.position.x, y}, {canvas.position.x + canvas.size.x, y}, 1.f, Theme::separateur);

    const MoteurAnimation& moteur = controleur.getMoteur();

    boutonPrecedent->dessiner(cible);
    boutonLecture->dessiner(cible);
    boutonSuivant->dessiner(cible);
    boutonFin->dessiner(cible);

    const float centreY = y + HAUTEUR_LECTURE / 2.f;
    const float xLabel = canvas.position.x + 22.f + 34.f * 3.f + 44.f + 8.f * 4.f + 34.f;

    Dessin::texteGauche(cible, polices.texte, traduction.texte("lecture.vitesse"), 10, {xLabel, centreY - 12.f},
                        Theme::texteSecondaire);
    glissiereVitesse->dessiner(cible);

    char tampon[24];
    std::snprintf(tampon, sizeof(tampon), "x%.2g", moteur.getVitesse());
    Dessin::texteGauche(cible, polices.texte, tampon, 13, {xLabel + 130.f + 14.f, centreY + 4.f}, Theme::cyan);

    // Progress bar
    Dessin::rectArrondi(cible, rectProgression, 5.f, Theme::champ, Theme::bordure, 1.f);

    if (moteur.aDesEtapes())
    {
        const float progression = moteur.estEnCours() || moteur.getCourante() >= 0 ? moteur.progressionTotale() : 0.f;
        const float largeurRemplie = std::max(10.f, rectProgression.size.x * progression);

        Dessin::lueurRect(cible, {rectProgression.position, {largeurRemplie, rectProgression.size.y}}, 5.f,
                          Theme::cyan, 0.5f, 6.f);
        Dessin::rectDegrade(cible, {rectProgression.position, {largeurRemplie, rectProgression.size.y}}, 5.f,
                            Theme::cyan, Theme::estClair() ? Theme::cyan : Theme::violet);

        char compteur[32];
        std::snprintf(compteur, sizeof(compteur), "%d / %d", std::max(0, moteur.getCourante() + 1), moteur.getTotal());
        Dessin::texteGauche(cible, polices.texte, compteur, 12,
                            {rectProgression.position.x + rectProgression.size.x + 14.f, centreY}, Theme::texte);
    }
    else
    {
        Dessin::texteCentre(cible, polices.texte, traduction.texte("lecture.aucune"), 11,
                            {rectProgression.position.x + rectProgression.size.x / 2.f, centreY - 1.f}, Theme::texteDesactive);
    }
}

void Interface::dessinerStatut(sf::RenderTarget& cible) const
{
    const float y = taille.y - HAUTEUR_STATUT;

    Dessin::degradeVertical(cible, {{0.f, y}, {taille.x, HAUTEUR_STATUT}}, Theme::barreHaut, Theme::barreBas);
    Dessin::ligne(cible, {0.f, y}, {taille.x, y}, 1.f, Theme::separateur);

    // During a lesson the explanation has its own place: the status bar only
    // reminds how to move.
    const bool leconEnCours = controleur.getLecon() && controleur.getMoteur().estEnCours();
    const Message message = leconEnCours ? Message{"lecon.aide", {}, TypeMessage::Info} : controleur.getMessage();

    sf::Color couleur = Theme::info;
    if (message.type == TypeMessage::Succes)
        couleur = Theme::succes;
    else if (message.type == TypeMessage::Erreur)
        couleur = Theme::erreur;

    const float centreY = y + HAUTEUR_STATUT / 2.f;
    Dessin::lueurCercle(cible, {MARGE_PANNEAU + 5.f, centreY}, 5.f, couleur, 0.9f, 8.f);
    Dessin::cercle(cible, {MARGE_PANNEAU + 5.f, centreY}, 5.f, couleur);

    const sf::String texte = traduction.formater(message);
    Dessin::texteGauche(cible, polices.texte, texte, 14, {MARGE_PANNEAU + 20.f, centreY},
                        message.type == TypeMessage::Info ? Theme::texte : couleur);

    const std::string& cleAlgorithme = controleur.getCleAlgorithme();

    if (!cleAlgorithme.empty() && !controleur.getLecon())
    {
        const sf::String info = traduction.texte(cleAlgorithme) + Dessin::depuisUtf8("  ·  ") +
                                traduction.texte(cleAlgorithme + ".o");
        const float largeur = Dessin::largeurTexte(polices.texte, info, 13);
        Dessin::texteGauche(cible, polices.texte, info, 13, {taille.x - largeur - 18.f, centreY}, Theme::violet);
    }
}
