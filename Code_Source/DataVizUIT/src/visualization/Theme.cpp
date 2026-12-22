#include "dataviz/visualization/Theme.h"

namespace Theme
{
    sf::Color fond, fondHaut, fondBas, barreHaut, barreBas, panneau, grille, bordure, separateur;
    sf::Color popupHaut, popupBas, voile;
    sf::Color cyan, violet, magenta, vert, ambre, rouge, bleu;
    sf::Color texte, texteSecondaire, texteDesactive, titreSection;
    sf::Color bouton, boutonSurvol, boutonPresse, champ;
    sf::Color primaireHaut, primaireBas, primaireSurvolHaut, primaireSurvolBas;
    sf::Color elementHaut, elementBas, elementBordure, lien;
    sf::Color actif, trouve, compare, supprime, attenue;
    sf::Color succes, erreur, info;

    namespace
    {
        ModeTheme modeCourant = ModeTheme::Sombre;

        void chargerSombre()
        {
            fond = {6, 9, 22};
            fondHaut = {12, 20, 46};
            fondBas = {4, 6, 16};
            barreHaut = {8, 13, 32};
            barreBas = fondBas;
            panneau = {10, 16, 38};
            grille = {18, 30, 62};
            bordure = {34, 58, 106};
            separateur = {24, 40, 78};
            popupHaut = {18, 30, 64};
            popupBas = {8, 13, 32};
            voile = {2, 4, 12, 180};

            cyan = {0, 229, 255};
            violet = {157, 92, 255};
            magenta = {255, 61, 203};
            vert = {43, 255, 166};
            ambre = {255, 200, 87};
            rouge = {255, 77, 109};
            bleu = {90, 160, 255};

            texte = {226, 236, 255};
            texteSecondaire = {128, 152, 196};
            texteDesactive = {70, 90, 132};
            titreSection = cyan;

            bouton = {20, 32, 68};
            boutonSurvol = {28, 48, 98};
            boutonPresse = {14, 24, 52};
            champ = {5, 9, 22};
            primaireHaut = {0, 170, 220};
            primaireBas = {84, 62, 210};
            primaireSurvolHaut = {40, 200, 255};
            primaireSurvolBas = {120, 90, 255};

            elementHaut = {34, 54, 104};
            elementBas = {18, 30, 66};
            elementBordure = {82, 112, 178};
            lien = {84, 112, 176};
            attenue = {48, 62, 96};
        }

        void chargerClair()
        {
            const sf::Color encre(28, 28, 26);
            const sf::Color papier(250, 249, 246);
            const sf::Color blanc(255, 255, 255);

            fond = papier;
            fondHaut = papier;
            fondBas = papier;
            barreHaut = blanc;
            barreBas = blanc;
            panneau = blanc;
            grille = papier;
            bordure = {209, 206, 198};
            separateur = {226, 223, 216};
            popupHaut = blanc;
            popupBas = blanc;
            voile = {40, 39, 35, 90};

            // One accent colour; the others are only used for element states.
            cyan = {32, 84, 164};
            violet = {92, 90, 84};
            magenta = encre;
            vert = {36, 124, 78};
            ambre = {176, 108, 12};
            rouge = {186, 48, 44};
            bleu = encre;

            texte = encre;
            texteSecondaire = {104, 102, 95};
            texteDesactive = {150, 147, 138};
            titreSection = texteSecondaire;

            bouton = blanc;
            boutonSurvol = {243, 241, 235};
            boutonPresse = {232, 229, 221};
            champ = blanc;
            primaireHaut = encre;
            primaireBas = encre;
            primaireSurvolHaut = {62, 61, 57};
            primaireSurvolBas = primaireSurvolHaut;

            elementHaut = blanc;
            elementBas = blanc;
            elementBordure = {92, 90, 84};
            lien = {132, 129, 120};
            attenue = {205, 202, 194};
        }

        const bool initialise = (appliquer(ModeTheme::Sombre), true);
    }

    void appliquer(ModeTheme nouveauMode)
    {
        modeCourant = nouveauMode;

        if (nouveauMode == ModeTheme::Clair)
            chargerClair();
        else
            chargerSombre();

        actif = cyan;
        trouve = vert;
        compare = ambre;
        supprime = rouge;
        succes = vert;
        erreur = rouge;
        info = texteSecondaire;
    }

    void basculer()
    {
        appliquer(estClair() ? ModeTheme::Sombre : ModeTheme::Clair);
    }

    ModeTheme mode()
    {
        return modeCourant;
    }

    bool estClair()
    {
        return modeCourant == ModeTheme::Clair;
    }
}
