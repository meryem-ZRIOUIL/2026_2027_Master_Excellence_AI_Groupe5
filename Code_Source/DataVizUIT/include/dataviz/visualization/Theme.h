#pragma once

#include <SFML/Graphics/Color.hpp>

// Neon / sci-fi palette.
namespace Theme
{
    // Backgrounds
    inline constexpr sf::Color fond{6, 9, 22};
    inline constexpr sf::Color fondHaut{12, 20, 46};
    inline constexpr sf::Color fondBas{4, 6, 16};
    inline constexpr sf::Color barreHaut{8, 13, 32};
    inline constexpr sf::Color panneau{10, 16, 38};
    inline constexpr sf::Color verre{14, 22, 50, 235};
    inline constexpr sf::Color canvas{8, 13, 30};
    inline constexpr sf::Color grille{18, 30, 62};
    inline constexpr sf::Color bordure{34, 58, 106};
    inline constexpr sf::Color separateur{24, 40, 78};

    // Neon accents
    inline constexpr sf::Color cyan{0, 229, 255};
    inline constexpr sf::Color violet{157, 92, 255};
    inline constexpr sf::Color magenta{255, 61, 203};
    inline constexpr sf::Color vert{43, 255, 166};
    inline constexpr sf::Color ambre{255, 200, 87};
    inline constexpr sf::Color rouge{255, 77, 109};

    // Text
    inline constexpr sf::Color texte{226, 236, 255};
    inline constexpr sf::Color texteSecondaire{128, 152, 196};
    inline constexpr sf::Color texteDesactive{70, 90, 132};

    // Controls
    inline constexpr sf::Color bouton{20, 32, 68};
    inline constexpr sf::Color boutonSurvol{28, 48, 98};
    inline constexpr sf::Color boutonPresse{14, 24, 52};
    inline constexpr sf::Color champ{5, 9, 22};

    // Structure elements
    inline constexpr sf::Color elementHaut{34, 54, 104};
    inline constexpr sf::Color elementBas{18, 30, 66};
    inline constexpr sf::Color elementBordure{82, 112, 178};
    inline constexpr sf::Color lien{84, 112, 176};

    // Element states
    inline constexpr sf::Color actif = cyan;        // inserted / current
    inline constexpr sf::Color trouve = vert;       // found / visited / sorted
    inline constexpr sf::Color compare = ambre;     // being compared
    inline constexpr sf::Color supprime = rouge;    // being removed
    inline constexpr sf::Color attenue{48, 62, 96}; // out of range

    inline constexpr sf::Color succes = vert;
    inline constexpr sf::Color erreur = rouge;
    inline constexpr sf::Color info{128, 152, 196};
}
