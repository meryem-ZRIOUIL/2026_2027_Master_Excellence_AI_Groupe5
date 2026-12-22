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

    auto souris = [&](float x, float y)
    {
        traiterEvenement(sf::Event::MouseMoved{{static_cast<int>(x), static_cast<int>(y)}});
    };

    auto clic = [&](float x, float y, sf::Mouse::Button bouton)
    {
        const sf::Vector2i p(static_cast<int>(x), static_cast<int>(y));
        traiterEvenement(sf::Event::MouseMoved{p});
        traiterEvenement(sf::Event::MouseButtonPressed{bouton, p});
        traiterEvenement(sf::Event::MouseButtonReleased{bouton, p});
    };

    auto taper = [&](const std::string& chiffres)
    {
        for (char c : chiffres)
            traiterEvenement(sf::Event::TextEntered{static_cast<char32_t>(c)});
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

    // 1. Home page
    rendre(1.6f);
    photographier(dossier + "/01_accueil.png");

    souris(500.f, 380.f);
    rendre(0.6f);
    photographier(dossier + "/02_accueil_survol.png");

    // 2. Array: random data, right-click an element, insert in the middle (shifting)
    ouvrirStructure(TypeStructure::Array);
    controleur->remplirAleatoirement();
    rendre(1.2f);
    photographier(dossier + "/03_tableau.png");

    clic(676.f, 374.f, sf::Mouse::Button::Right);      // element 2 (8 elements)
    rendre(0.4f);
    photographier(dossier + "/04_menu_element.png");

    clic(740.f, 430.f, sf::Mouse::Button::Left);        // "Insert before..."
    rendre(0.4f);
    taper("55");
    rendre(0.2f);
    photographier(dossier + "/05_dialogue.png");

    touche(sf::Keyboard::Key::Enter);
    rendre(1.8f);
    photographier(dossier + "/06_decalage.png");
    rendre(6.f);

    // delete element 4 through its menu
    clic(790.f, 374.f, sf::Mouse::Button::Right);
    rendre(0.3f);
    clic(850.f, 536.f, sf::Mouse::Button::Left);
    rendre(1.6f);
    photographier(dossier + "/07_suppression.png");
    rendre(5.f);

    // 3. Sorting animation
    controleur->lancerAlgorithme(IdAlgorithme::TriRapide, std::nullopt);
    rendre(3.5f);
    photographier(dossier + "/08_tri_rapide.png");
    controleur->terminerAnimation();
    rendre(0.6f);
    photographier(dossier + "/09_tri_fini.png");

    controleur->lancerAlgorithme(IdAlgorithme::RechercheDichotomique, 70);
    rendre(2.5f);
    photographier(dossier + "/10_dichotomique.png");
    controleur->terminerAnimation();

    // 4. Linked list, stack, queue
    ouvrirStructure(TypeStructure::LinkedList);
    controleur->remplirAleatoirement();
    rendre(1.2f);
    controleur->listeInsererPosition(2, 99);
    rendre(2.2f);
    photographier(dossier + "/11_liste.png");
    controleur->terminerAnimation();

    ouvrirStructure(TypeStructure::Stack);
    controleur->remplirAleatoirement();
    rendre(1.2f);
    photographier(dossier + "/12_pile.png");

    ouvrirStructure(TypeStructure::Queue);
    controleur->remplirAleatoirement();
    rendre(1.2f);
    photographier(dossier + "/13_file.png");

    // 5. Tree: insertion path, then a traversal
    ouvrirStructure(TypeStructure::BinarySearchTree);
    controleur->remplirAleatoirement();
    rendre(1.4f);
    controleur->arbreInserer(50);
    rendre(2.4f);
    photographier(dossier + "/14_arbre_insertion.png");
    controleur->terminerAnimation();
    controleur->lancerAlgorithme(IdAlgorithme::ArbreLargeur, std::nullopt);
    rendre(4.f);
    photographier(dossier + "/15_arbre_parcours.png");
    controleur->terminerAnimation();
    rendre(0.5f);

    // 6. Graph: vertex menu, edge creation, algorithms
    ouvrirStructure(TypeStructure::Graph);
    controleur->remplirAleatoirement();
    rendre(1.4f);
    photographier(dossier + "/16_graphe.png");

    clic(790.f, 163.f, sf::Mouse::Button::Right);       // vertex 1
    rendre(0.4f);
    photographier(dossier + "/17_menu_sommet.png");

    clic(850.f, 219.f, sf::Mouse::Button::Left);        // "Create an edge from this vertex"
    souris(970.f, 480.f);
    rendre(0.4f);
    photographier(dossier + "/18_creation_arete.png");

    clic(975.f, 485.f, sf::Mouse::Button::Left);        // vertex 3
    rendre(0.3f);
    taper("7");
    photographier(dossier + "/19_poids.png");
    touche(sf::Keyboard::Key::Enter);
    rendre(1.4f);
    photographier(dossier + "/20_arete_ajoutee.png");

    controleur->lancerAlgorithme(IdAlgorithme::GrapheBFS, 1);
    rendre(3.f);
    photographier(dossier + "/21_bfs.png");
    controleur->terminerAnimation();

    controleur->lancerAlgorithme(IdAlgorithme::GrapheTopologique, std::nullopt);
    rendre(0.5f);
    controleur->terminerAnimation();
    rendre(0.5f);
    photographier(dossier + "/22_topologique.png");
    // 7. Language switch
    traduction.basculer();
    controleur->redimensionner(fenetre.getSize());
    rendre(0.5f);
    photographier(dossier + "/23_anglais.png");
    traduction.basculer();

    // 8. Drag and drop on every structure, then the light theme
    auto glisser = [&](int cle, sf::Vector2f prise, sf::Vector2f deplacement, const std::string& nom)
    {
        const sf::Vector2f debut = controleur->positionElement(cle) + prise;
        const sf::Vector2i a(debut);
        traiterEvenement(sf::Event::MouseMoved{a});
        traiterEvenement(sf::Event::MouseButtonPressed{sf::Mouse::Button::Left, a});

        for (int i = 1; i <= 20; i++)
        {
            const sf::Vector2f p = debut + deplacement * (static_cast<float>(i) / 20.f);
            souris(p.x, p.y);
            rendre(0.02f);
        }

        rendre(0.4f);
        photographier(dossier + "/" + nom + "_glisse.png");
        traiterEvenement(sf::Event::MouseButtonReleased{sf::Mouse::Button::Left, sf::Vector2i(debut + deplacement)});
        rendre(0.08f);
        photographier(dossier + "/" + nom + "_lache.png");
        rendre(1.2f);
        photographier(dossier + "/" + nom + "_fin.png");
    };

    for (const std::string prefixe : {"sombre_", "clair_"})
    {
        if (prefixe == "clair_")
        {
            demanderEcran(Ecran::Accueil);
            rendre(1.2f);
            clic(848.f, static_cast<float>(fenetre.getSize().y) - 38.f, sf::Mouse::Button::Left);   // theme button
            rendre(0.2f);
            souris(500.f, 380.f);
            rendre(0.5f);
            photographier(dossier + "/clair_accueil.png");
        }
        else
        {
            demanderEcran(Ecran::Accueil);
            rendre(1.6f);
            photographier(dossier + "/sombre_accueil.png");
        }

        clic(300.f, static_cast<float>(fenetre.getSize().y) - 38.f, sf::Mouse::Button::Left);
        rendre(0.3f);
        photographier(dossier + "/" + prefixe + "credits.png");
        clic(5.f, 5.f, sf::Mouse::Button::Left);
        clic(180.f, static_cast<float>(fenetre.getSize().y) - 38.f, sf::Mouse::Button::Left);
        rendre(0.3f);
        photographier(dossier + "/" + prefixe + "guide.png");
        clic(5.f, 5.f, sf::Mouse::Button::Left);

        ouvrirStructure(TypeStructure::Array);
        controleur->remplirAleatoirement();
        rendre(1.f);
        glisser(1, {33.f, 33.f}, {330.f, -110.f}, prefixe + "tableau");
        controleur->lancerAlgorithme(IdAlgorithme::TriRapide, std::nullopt);
        rendre(3.3f);
        photographier(dossier + "/" + prefixe + "tri.png");
        clic(700.f, 480.f, sf::Mouse::Button::Left);
        clic(700.f, 480.f, sf::Mouse::Button::Right);
        rendre(0.3f);
        photographier(dossier + "/" + prefixe + "menu.png");
        touche(sf::Keyboard::Key::Escape);

        ouvrirStructure(TypeStructure::LinkedList);
        controleur->remplirAleatoirement();
        rendre(1.f);
        glisser(1, {20.f, 20.f}, {390.f, 120.f}, prefixe + "liste");

        ouvrirStructure(TypeStructure::Stack);
        controleur->remplirAleatoirement();
        rendre(1.f);
        glisser(2, {60.f, 20.f}, {260.f, 0.f}, prefixe + "pile_refus");
        glisser(5, {60.f, 20.f}, {90.f, -50.f}, prefixe + "pile_dedans");
        glisser(5, {60.f, 20.f}, {220.f, -60.f}, prefixe + "pile");

        ouvrirStructure(TypeStructure::Queue);
        controleur->remplirAleatoirement();
        rendre(1.f);
        glisser(0, {30.f, 30.f}, {-60.f, -130.f}, prefixe + "file");

        ouvrirStructure(TypeStructure::BinarySearchTree);
        controleur->vider();
        for (int v : {50, 30, 70, 20, 40, 60, 80})
        {
            controleur->arbreInserer(v);
            controleur->terminerAnimation();
        }
        rendre(1.f);
        glisser(30, {0.f, 0.f}, {60.f, 170.f}, prefixe + "arbre");

        ouvrirStructure(TypeStructure::Graph);
        controleur->remplirAleatoirement();
        rendre(1.f);
        glisser(3, {0.f, 0.f}, {120.f, -40.f}, prefixe + "graphe");
        controleur->lancerAlgorithme(IdAlgorithme::GrapheDijkstra, 1);
        rendre(4.f);
        photographier(dossier + "/" + prefixe + "dijkstra.png");
        controleur->terminerAnimation();
    }

    return 0;
}
