#pragma once

#include <SFML/Graphics/Color.hpp>

namespace Theme
{
    // Window chrome
    inline constexpr sf::Color fond{23, 26, 36};
    inline constexpr sf::Color barreHaut{17, 19, 27};
    inline constexpr sf::Color panneau{30, 34, 47};
    inline constexpr sf::Color canvas{36, 41, 56};
    inline constexpr sf::Color grille{44, 50, 67};
    inline constexpr sf::Color bordure{58, 65, 86};
    inline constexpr sf::Color separateur{50, 56, 75};

    // Text
    inline constexpr sf::Color texte{230, 233, 240};
    inline constexpr sf::Color texteSecondaire{150, 158, 180};
    inline constexpr sf::Color texteDesactive{100, 107, 128};

    // Controls
    inline constexpr sf::Color bouton{48, 55, 75};
    inline constexpr sf::Color boutonSurvol{60, 69, 94};
    inline constexpr sf::Color boutonPresse{40, 46, 63};
    inline constexpr sf::Color accent{74, 144, 226};
    inline constexpr sf::Color accentSurvol{98, 163, 240};
    inline constexpr sf::Color champ{22, 25, 35};
    inline constexpr sf::Color champFocus{74, 144, 226};

    // Structure elements
    inline constexpr sf::Color element{58, 65, 87};
    inline constexpr sf::Color elementBordure{138, 147, 173};
    inline constexpr sf::Color lien{138, 147, 173};

    // States (match the animation step types planned for phase B)
    inline constexpr sf::Color actif{74, 144, 226};     // inserted / current
    inline constexpr sf::Color trouve{67, 181, 129};    // found / visited
    inline constexpr sf::Color compare{240, 178, 50};   // compared
    inline constexpr sf::Color supprime{229, 83, 75};   // deleted / error

    inline constexpr sf::Color succes{67, 181, 129};
    inline constexpr sf::Color erreur{229, 83, 75};
    inline constexpr sf::Color info{150, 158, 180};
}
