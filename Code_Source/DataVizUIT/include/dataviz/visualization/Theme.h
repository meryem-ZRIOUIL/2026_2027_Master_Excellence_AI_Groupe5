#pragma once

#include <SFML/Graphics/Color.hpp>

enum class ModeTheme
{
    Sombre,     // neon
    Clair       // minimalist: flat, no glow, no gradient, no grid
};

// Colours of the current theme. They change when appliquer() is called, so
// read them while drawing instead of keeping copies.
namespace Theme
{
    void appliquer(ModeTheme mode);
    void basculer();
    ModeTheme mode();
    bool estClair();

    // Backgrounds
    extern sf::Color fond;
    extern sf::Color fondHaut;
    extern sf::Color fondBas;
    extern sf::Color barreHaut;
    extern sf::Color barreBas;
    extern sf::Color panneau;
    extern sf::Color grille;
    extern sf::Color bordure;
    extern sf::Color separateur;
    extern sf::Color popupHaut;
    extern sf::Color popupBas;
    extern sf::Color voile;

    // Accents. `cyan` is the main accent of the theme, whatever its hue.
    extern sf::Color cyan;
    extern sf::Color violet;
    extern sf::Color magenta;
    extern sf::Color vert;
    extern sf::Color ambre;
    extern sf::Color rouge;
    extern sf::Color bleu;

    // Text
    extern sf::Color texte;
    extern sf::Color texteSecondaire;
    extern sf::Color texteDesactive;
    extern sf::Color titreSection;

    // Controls
    extern sf::Color bouton;
    extern sf::Color boutonSurvol;
    extern sf::Color boutonPresse;
    extern sf::Color primaireHaut;
    extern sf::Color primaireBas;
    extern sf::Color primaireSurvolHaut;
    extern sf::Color primaireSurvolBas;
    extern sf::Color champ;

    // Structure elements
    extern sf::Color elementHaut;
    extern sf::Color elementBas;
    extern sf::Color elementBordure;
    extern sf::Color lien;

    // Element states
    extern sf::Color actif;        // inserted / current
    extern sf::Color trouve;       // found / visited / sorted
    extern sf::Color compare;      // being compared
    extern sf::Color supprime;     // being removed
    extern sf::Color attenue;      // out of range

    extern sf::Color succes;
    extern sf::Color erreur;
    extern sf::Color info;
}
