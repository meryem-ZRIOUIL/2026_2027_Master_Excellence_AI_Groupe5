#include "dataviz/application/Application.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"

#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/VideoMode.hpp>

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace
{
    constexpr unsigned int LARGEUR_INITIALE = 1280;
    constexpr unsigned int HAUTEUR_INITIALE = 780;
    constexpr unsigned int LARGEUR_MIN = 1200;
    constexpr unsigned int HAUTEUR_MIN = 720;

    bool ouvrirPolice(sf::Font& police, const std::vector<std::string>& chemins)
    {
        for (const std::string& chemin : chemins)
        {
            if (police.openFromFile(chemin))
                return true;
        }

        return false;
    }
}

bool Application::chargerPolices()
{
    const std::vector<std::string> texte = {
        "assets/fonts/DejaVuSans.ttf",
        "../assets/fonts/DejaVuSans.ttf",
#ifdef DATAVIZ_ASSETS_DIR
        std::string(DATAVIZ_ASSETS_DIR) + "/fonts/DejaVuSans.ttf",
#endif
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    };

    const std::vector<std::string> titre = {
        "assets/fonts/Orbitron.ttf",
        "../assets/fonts/Orbitron.ttf",
#ifdef DATAVIZ_ASSETS_DIR
        std::string(DATAVIZ_ASSETS_DIR) + "/fonts/Orbitron.ttf",
#endif
    };

    if (!ouvrirPolice(policesSombre.texte, texte))
        return false;

    // The other fonts are decorative: fall back to the body font if one is missing.
    if (!ouvrirPolice(policesSombre.titre, titre))
        policesSombre.titre = policesSombre.texte;

    auto plex = [](const std::string& fichier)
    {
        return std::vector<std::string>{
            "assets/fonts/" + fichier,
            "../assets/fonts/" + fichier,
#ifdef DATAVIZ_ASSETS_DIR
            std::string(DATAVIZ_ASSETS_DIR) + "/fonts/" + fichier,
#endif
        };
    };

    if (!ouvrirPolice(policesClair.texte, plex("IBMPlexSans-Regular.ttf")))
        policesClair.texte = policesSombre.texte;

    if (!ouvrirPolice(policesClair.titre, plex("IBMPlexSans-SemiBold.ttf")))
        policesClair.titre = policesClair.texte;

    if (!ouvrirPolice(policesSombre.code, plex("IBMPlexMono-Regular.ttf")))
        policesSombre.code = policesSombre.texte;

    policesClair.code = policesSombre.code;
    polices = policesSombre;

    return true;
}

bool Application::creerFenetre(bool redimensionnable)
{
    if (!chargerPolices())
    {
        std::cerr << "DataVizUIT: no font found. Put DejaVuSans.ttf in assets/fonts/.\n";
        return false;
    }

    sf::ContextSettings parametres;
    parametres.antiAliasingLevel = 8;

    fenetre.create(sf::VideoMode({LARGEUR_INITIALE, HAUTEUR_INITIALE}), "DataVizUIT",
                   redimensionnable ? sf::Style::Default : sf::Style::Titlebar, sf::State::Windowed, parametres);
    fenetre.setFramerateLimit(60);
    fenetre.setMinimumSize(sf::Vector2u(LARGEUR_MIN, HAUTEUR_MIN));

    construire();
    return true;
}

void Application::construire()
{
    controleur = std::make_unique<Controleur>(polices, traduction, fenetre.getSize());
    accueil = std::make_unique<PageAccueil>(polices, traduction);

    accueil->setTaille(sf::Vector2f(fenetre.getSize()));
    accueil->setSurChoix([this](TypeStructure type) { demanderEcran(Ecran::Atelier, type); });
    accueil->setSurQuitter([this]() { fermer(); });
    controleur->setSurAccueil([this]() { demanderEcran(Ecran::Accueil); });
}

// The theme buttons only change the colours. Fonts and layout follow here,
// between two frames, so no widget is modified while it handles a click.
void Application::appliquerTheme()
{
    if (themeApplique == Theme::mode())
        return;

    themeApplique = Theme::mode();
    polices = Theme::estClair() ? policesClair : policesSombre;

    controleur->appliquerTheme();
    accueil->setTaille(sf::Vector2f(fenetre.getSize()));
}

void Application::demanderEcran(Ecran cible, TypeStructure structure)
{
    if (ecranDemande)
        return;

    ecranDemande = cible;
    structureDemandee = structure;
    fonduEntrant = false;
}

void Application::traiterEvenement(const sf::Event& evenement)
{
    if (evenement.is<sf::Event::Closed>())
    {
        fermer();
        return;
    }

    if (const auto* redimension = evenement.getIf<sf::Event::Resized>())
    {
        const sf::Vector2f taille(redimension->size);
        fenetre.setView(sf::View(sf::FloatRect({0.f, 0.f}, taille)));
        controleur->redimensionner(redimension->size);
        accueil->setTaille(taille);
        return;
    }

    // Input is ignored while the screen fades.
    if (ecranDemande)
        return;

    if (ecran == Ecran::Accueil)
        accueil->gererEvenement(evenement);
    else
        controleur->gererEvenement(evenement);
}

void Application::mettreAJour(float dt)
{
    dt = std::min(dt, 0.1f);
    appliquerTheme();

    if (ecranDemande)
    {
        fondu = std::min(1.f, fondu + dt * 6.f);

        if (fondu >= 1.f)
        {
            ecran = *ecranDemande;
            ecranDemande.reset();
            fonduEntrant = true;

            if (ecran == Ecran::Atelier)
                controleur->ouvrir(structureDemandee);
            else
                accueil->reinitialiser();
        }
    }
    else if (fonduEntrant)
    {
        fondu = std::max(0.f, fondu - dt * 4.f);
    }

    if (ecran == Ecran::Accueil)
        accueil->mettreAJour(dt);
    else
        controleur->mettreAJour(dt);
}

void Application::dessiner()
{
    fenetre.clear(Theme::fond);

    if (ecran == Ecran::Accueil)
    {
        accueil->dessiner(fenetre);
    }
    else
    {
        controleur->dessiner(fenetre);
        controleur->dessinerPopups(fenetre);
    }

    if (fondu > 0.001f)
    {
        sf::RectangleShape voile(sf::Vector2f(fenetre.getSize()));
        voile.setFillColor(Dessin::avecAlpha(Theme::fond, fondu));
        fenetre.draw(voile);
    }

    fenetre.display();
}

int Application::demarrer()
{
    if (!creerFenetre())
        return 1;

    sf::Clock horloge;

    while (fenetre.isOpen())
    {
        while (const std::optional evenement = fenetre.pollEvent())
        {
            traiterEvenement(*evenement);

            if (!fenetre.isOpen())
                break;
        }

        if (!fenetre.isOpen())
            break;

        mettreAJour(horloge.restart().asSeconds());
        dessiner();
    }

    return 0;
}

void Application::fermer()
{
    fenetre.close();
}

// ==========================================
// DEVELOPER TOOL: scripted screenshots
// ==========================================

void Application::rendre(float secondes)
{
    constexpr float dt = 1.f / 60.f;

    for (float t = 0.f; t < secondes; t += dt)
    {
        while (fenetre.pollEvent())
        {
        }

        mettreAJour(dt);
        dessiner();
    }
}

void Application::photographier(const std::string& chemin)
{
    sf::Texture texture(fenetre.getSize());
    texture.update(fenetre);

    if (!texture.copyToImage().saveToFile(chemin))
        std::cerr << "could not save " << chemin << '\n';
}

int Application::capturer(const std::string& dossier)
{
    if (!creerFenetre(false))
        return 1;

    fenetre.setFramerateLimit(0);

    auto clic = [&](float x, float y, sf::Mouse::Button bouton)
    {
        const sf::Vector2i p(static_cast<int>(x), static_cast<int>(y));
        traiterEvenement(sf::Event::MouseMoved{p});
        traiterEvenement(sf::Event::MouseButtonPressed{bouton, p});
        traiterEvenement(sf::Event::MouseButtonReleased{bouton, p});
    };

    auto touche = [&](sf::Keyboard::Key code)
    {
        traiterEvenement(sf::Event::KeyPressed{code, sf::Keyboard::Scancode::Unknown, false, false, false, false});
    };

    auto ouvrirStructure = [&](TypeStructure type)
    {
        demanderEcran(Ecran::Atelier, type);
        rendre(0.8f);
    };

    auto suivant = [&](int fois)
    {
        for (int i = 0; i < fois; i++)
            touche(sf::Keyboard::Key::Right);
        rendre(0.9f);
    };

    auto photo = [&](const std::string& nom) { photographier(dossier + "/" + nom + ".png"); };
    const auto clicGauche = [&](sf::Vector2f p) { clic(p.x, p.y, sf::Mouse::Button::Left); };

    // Steps until the displayed instruction starts with `debut`.
    auto jusqua = [&](const std::string& debut)
    {
        for (int i = 0; i < 400 && controleur->getMoteur().estEnCours(); i++)
        {
            const auto& programme = controleur->getLecon()->programme;
            if (programme && programme->instruction.compare(0, debut.size(), debut) == 0)
                break;
            touche(sf::Keyboard::Key::Right);
        }
        rendre(0.9f);
    };

    for (const std::string theme : {"sombre_", "clair_"})
    {
        if (theme == "clair_")
        {
            demanderEcran(Ecran::Accueil);
            rendre(1.f);
            clicGauche({848.f, static_cast<float>(fenetre.getSize().y) - 38.f});    // theme button
            rendre(0.3f);
        }

        rendre(1.4f);
        photo(theme + "accueil");
        clicGauche({180.f, static_cast<float>(fenetre.getSize().y) - 38.f});
        rendre(0.3f);
        photo(theme + "guide");
        clicGauche({5.f, 5.f});

        // Tree: the insertion lesson, line by line
        ouvrirStructure(TypeStructure::BinarySearchTree);
        controleur->basculerApprentissage();
        controleur->vider();
        for (int v : {50, 30, 70, 20, 60, 80})
        {
            controleur->arbreInserer(v);
            controleur->terminerAnimation();
        }
        controleur->basculerApprentissage();
        rendre(0.8f);
        photo(theme + "arbre_libre");
        controleur->arbreInserer(40);
        rendre(1.f);
        photo(theme + "arbre_0_depart");
        suivant(6);
        photo(theme + "arbre_1_condition");
        jusqua("NoeudArbre* nouveau");
        photo(theme + "arbre_2_non_relie");
        jusqua("parent->droite = nouveau");
        photo(theme + "arbre_3_relie");
        jusqua("jamais");
        rendre(0.8f);
        photo(theme + "arbre_4_fin");
        controleur->arbreSupprimer(50);
        jusqua("noeud->valeur = succ");
        photo(theme + "arbre_5_suppression");
        controleur->lancerAlgorithme(IdAlgorithme::ArbreInfixe, std::nullopt);
        suivant(24);
        photo(theme + "arbre_6_pile_appels");

        // List: pointers being changed
        ouvrirStructure(TypeStructure::LinkedList);
        controleur->basculerApprentissage();
        controleur->vider();
        for (int v : {10, 20, 30, 40, 50})
        {
            controleur->listeInsererQueue(v);
            controleur->terminerAnimation();
        }
        controleur->basculerApprentissage();
        controleur->listeInsererPosition(2, 99);
        jusqua("nouveau->suivant = courant");
        photo(theme + "liste_insertion");
        controleur->lancerAlgorithme(IdAlgorithme::ListeInverser, std::nullopt);
        suivant(17);
        photo(theme + "liste_inversion");
        controleur->listeSupprimer(2);
        jusqua("precedent->suivant");
        photo(theme + "liste_suppression");
        jusqua("jamais");
        rendre(0.8f);
        photo(theme + "liste_fin");

        // Array: nested loops, recursion, long listing
        ouvrirStructure(TypeStructure::Array);
        controleur->remplirAleatoirement();
        rendre(0.6f);
        photo(theme + "tableau_panneau");
        controleur->lancerAlgorithme(IdAlgorithme::TriInsertion, std::nullopt);
        suivant(12);
        photo(theme + "tri_insertion");
        controleur->lancerAlgorithme(IdAlgorithme::TriFusion, std::nullopt);
        suivant(60);
        photo(theme + "tri_fusion");

        // Predictions, answered with the mouse
        controleur->arrayInserer(3, 77);
        controleur->fermerLecon();
        ouvrirStructure(TypeStructure::BinarySearchTree);
        controleur->basculerPrediction();
        controleur->arbreInserer(65);
        for (int i = 0; i < 40 && !controleur->getLecon()->question; i++)
            touche(sf::Keyboard::Key::Right);
        rendre(0.6f);
        photo(theme + "question_condition");
        const float yReponse = static_cast<float>(fenetre.getSize().y) - 34.f - 58.f - 31.f;
        clicGauche({555.f, yReponse});      // "True"
        rendre(0.8f);
        photo(theme + "reponse");
        for (int i = 0; i < 60; i++)
        {
            const auto& question = controleur->getLecon()->question;
            if (question && question->type == TypeQuestion::Cible && question->reponseCible)
                break;
            if (question && question->type == TypeQuestion::Condition)
                controleur->repondreCondition(question->reponseBool);
            else
                touche(sf::Keyboard::Key::Right);
        }
        rendre(0.6f);
        photo(theme + "question_cible");
        if (controleur->getLecon()->question)
            clicGauche(controleur->positionElement(*controleur->getLecon()->question->reponseCible));
        rendre(0.8f);
        photo(theme + "reponse_cible");
        controleur->basculerPrediction();

        // Graph: the picture is scaled to the smaller area
        ouvrirStructure(TypeStructure::Graph);
        controleur->remplirAleatoirement();
        rendre(1.f);
        photo(theme + "graphe");
        controleur->lancerAlgorithme(IdAlgorithme::GrapheDijkstra, 1);
        suivant(48);
        photo(theme + "dijkstra");
        touche(sf::Keyboard::Key::Escape);
        rendre(1.f);
        photo(theme + "graphe_apres");

        ouvrirStructure(TypeStructure::Stack);
        controleur->remplirAleatoirement();
        controleur->pileEmpiler(42);
        suivant(1);
        photo(theme + "pile");

        // Animation only, in English
        ouvrirStructure(TypeStructure::Array);
        controleur->basculerApprentissage();
        traduction.basculer();
        controleur->appliquerTheme();
        controleur->lancerAlgorithme(IdAlgorithme::TriRapide, std::nullopt);
        rendre(3.f);
        photo(theme + "anglais_libre");
        controleur->basculerApprentissage();
        controleur->arrayInserer(2, 5);
        suivant(4);
        photo(theme + "anglais_lecon");
        traduction.basculer();
        controleur->appliquerTheme();
    }

    return 0;
}