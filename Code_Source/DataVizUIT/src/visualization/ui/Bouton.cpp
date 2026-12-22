#include "dataviz/visualization/ui/Bouton.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/Text.hpp>

Bouton::Bouton(const sf::Font& police, const Traduction& traduction,
               std::string cle, std::function<void()> action, StyleBouton style)
    : police(police), traduction(traduction), cle(std::move(cle)),
      action(std::move(action)), style(style)
{
}

void Bouton::setRect(const sf::FloatRect& nouveauRect)
{
    rect = nouveauRect;
}

void Bouton::setSelectionne(bool valeur)
{
    selectionne = valeur;
}

void Bouton::setActif(bool valeur)
{
    actif = valeur;
}

void Bouton::setTailleTexte(unsigned int taille)
{
    tailleTexte = taille;
}

void Bouton::setCle(std::string nouvelleCle)
{
    cle = std::move(nouvelleCle);
}

float Bouton::largeurIdeale() const
{
    return Dessin::largeurTexte(police, traduction.texte(cle), tailleTexte) + 32.f;
}

void Bouton::gererEvenement(const sf::Event& evenement)
{
    if (const auto* mouvement = evenement.getIf<sf::Event::MouseMoved>())
    {
        survol = rect.contains(sf::Vector2f(mouvement->position));
    }
    else if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
    {
        if (clic->button == sf::Mouse::Button::Left && rect.contains(sf::Vector2f(clic->position)))
            presse = true;
    }
    else if (const auto* relache = evenement.getIf<sf::Event::MouseButtonReleased>())
    {
        if (relache->button != sf::Mouse::Button::Left)
            return;

        const bool declencher = presse && actif && rect.contains(sf::Vector2f(relache->position));
        presse = false;

        if (declencher && action)
            action();
    }
}

void Bouton::dessiner(sf::RenderTarget& cible) const
{
    const bool enfonce = presse && survol && actif;
    const bool eclaire = survol && actif;

    sf::Color couleurTexte = Theme::texte;

    switch (style)
    {
        case StyleBouton::Primaire:
        {
            const sf::Color haut = eclaire ? Theme::primaireSurvolHaut : Theme::primaireHaut;
            const sf::Color bas = eclaire ? Theme::primaireSurvolBas : Theme::primaireBas;

            if (eclaire)
                Dessin::lueurRect(cible, rect, 9.f, Theme::cyan, 0.9f, 12.f);

            Dessin::rectDegrade(cible, enfonce ? sf::FloatRect({rect.position.x + 1.f, rect.position.y + 1.f},
                                                               {rect.size.x - 2.f, rect.size.y - 2.f})
                                               : rect,
                                9.f, haut, bas, Theme::estClair() ? haut : Dessin::avecAlpha(Theme::cyan, 0.8f), 1.f);
            couleurTexte = sf::Color::White;
            break;
        }

        case StyleBouton::Onglet:
        {
            if (Theme::estClair())
            {
                if (selectionne)
                    Dessin::rectArrondi(cible, {{rect.position.x + 10.f, rect.position.y + rect.size.y - 2.f},
                                                {rect.size.x - 20.f, 2.f}}, 0.f, Theme::texte);

                couleurTexte = selectionne || eclaire ? Theme::texte : Theme::texteSecondaire;
            }
            else if (selectionne)
            {
                Dessin::rectDegrade(cible, rect, 8.f, Dessin::avecAlpha(Theme::cyan, 0.16f),
                                    Dessin::avecAlpha(Theme::cyan, 0.04f));
                Dessin::lueurRect(cible, {{rect.position.x + 8.f, rect.position.y + rect.size.y - 3.f},
                                          {rect.size.x - 16.f, 2.f}}, 1.f, Theme::cyan, 1.f, 6.f);
                Dessin::rectArrondi(cible, {{rect.position.x + 8.f, rect.position.y + rect.size.y - 3.f},
                                            {rect.size.x - 16.f, 2.f}}, 1.f, Theme::cyan);
                couleurTexte = Theme::cyan;
            }
            else if (eclaire)
            {
                Dessin::rectArrondi(cible, rect, 8.f, Dessin::avecAlpha(Theme::cyan, 0.07f));
                couleurTexte = Theme::texte;
            }
            else
            {
                couleurTexte = Theme::texteSecondaire;
            }
            break;
        }

        case StyleBouton::Discret:
        {
            Dessin::rectArrondi(cible, rect, 7.f,
                                enfonce ? Theme::boutonPresse : (eclaire ? Theme::boutonSurvol : Theme::bouton),
                                eclaire ? Dessin::avecAlpha(Theme::cyan, 0.7f) : Dessin::avecAlpha(Theme::bordure, 0.9f),
                                1.f);
            couleurTexte = eclaire ? Theme::cyan : Theme::texte;
            break;
        }

        case StyleBouton::Danger:
        {
            Dessin::rectArrondi(cible, rect, 8.f,
                                eclaire ? Dessin::avecAlpha(Theme::rouge, 0.22f)
                                        : Dessin::avecAlpha(Theme::rouge, Theme::estClair() ? 0.f : 0.1f),
                                Dessin::avecAlpha(Theme::rouge, eclaire ? 0.9f : 0.5f), 1.f);
            couleurTexte = Theme::rouge;
            break;
        }

        case StyleBouton::Normal:
        {
            if (eclaire)
                Dessin::lueurRect(cible, rect, 8.f, Theme::cyan, 0.45f, 8.f);

            Dessin::rectDegrade(cible, rect, 8.f,
                                enfonce ? Theme::boutonPresse : (eclaire ? Theme::boutonSurvol : Theme::bouton),
                                Theme::estClair() && !enfonce ? (eclaire ? Theme::boutonSurvol : Theme::bouton) : Theme::boutonPresse,
                                eclaire ? Dessin::avecAlpha(Theme::estClair() ? Theme::texte : Theme::cyan, 0.8f)
                                        : Theme::bordure, 1.f);
            break;
        }
    }

    if (!actif)
        couleurTexte = Theme::texteDesactive;

    Dessin::texteCentre(cible, police, traduction.texte(cle), tailleTexte,
                        {rect.position.x + rect.size.x / 2.f, rect.position.y + rect.size.y / 2.f}, couleurTexte);
}
