#include "dataviz/application/Application.h"

#include "dataviz/visualization/Theme.h"

#include <SFML/Graphics/View.hpp>
#include <SFML/Window/VideoMode.hpp>

#include <iostream>
#include <string>
#include <vector>

namespace
{
    constexpr unsigned int LARGEUR_INITIALE = 1280;
    constexpr unsigned int HAUTEUR_INITIALE = 760;
    constexpr unsigned int LARGEUR_MIN = 1100;
    constexpr unsigned int HAUTEUR_MIN = 700;
}

bool Application::chargerPolice()
{
    std::vector<std::string> chemins = {
        "assets/fonts/DejaVuSans.ttf",
        "../assets/fonts/DejaVuSans.ttf",
#ifdef DATAVIZ_ASSETS_DIR
        std::string(DATAVIZ_ASSETS_DIR) + "/fonts/DejaVuSans.ttf",
#endif
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    };

    for (const std::string& chemin : chemins)
    {
        if (police.openFromFile(chemin))
            return true;
    }

    return false;
}

int Application::demarrer()
{
    if (!chargerPolice())
    {
        std::cerr << "DataVizUIT: no font found. Put DejaVuSans.ttf in assets/fonts/.\n";
        return 1;
    }

    sf::ContextSettings parametres;
    parametres.antiAliasingLevel = 8;

    fenetre.create(sf::VideoMode({LARGEUR_INITIALE, HAUTEUR_INITIALE}), "DataVizUIT",
                   sf::Style::Default, sf::State::Windowed, parametres);
    fenetre.setFramerateLimit(60);
    fenetre.setMinimumSize(sf::Vector2u(LARGEUR_MIN, HAUTEUR_MIN));

    controleur = std::make_unique<Controleur>(police, fenetre.getSize());

    while (fenetre.isOpen())
    {
        while (const std::optional evenement = fenetre.pollEvent())
        {
            if (evenement->is<sf::Event::Closed>())
            {
                fermer();
                break;
            }

            if (const auto* redimension = evenement->getIf<sf::Event::Resized>())
            {
                const sf::Vector2f taille(redimension->size);
                fenetre.setView(sf::View(sf::FloatRect({0.f, 0.f}, taille)));
                controleur->redimensionner(redimension->size);
            }

            controleur->gererEvenement(*evenement);
        }

        if (!fenetre.isOpen())
            break;

        fenetre.clear(Theme::fond);
        controleur->actualiserAffichage(fenetre);
        fenetre.display();
    }

    return 0;
}

void Application::fermer()
{
    fenetre.close();
}
