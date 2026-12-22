#include "dataviz/visualization/ui/MenuContextuel.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <algorithm>

MenuContextuel::MenuContextuel(const Polices& polices, const Traduction& traduction)
    : polices(polices), traduction(traduction)
{
}

float MenuContextuel::hauteurItem(const ItemMenu& item) const
{
    switch (item.genre)
    {
        case ItemMenu::Genre::Titre:      return HAUTEUR_TITRE;
        case ItemMenu::Genre::Separateur: return HAUTEUR_SEPARATEUR;
        default:                          return HAUTEUR_ITEM;
    }
}

void MenuContextuel::ouvrir(sf::Vector2f position, std::vector<ItemMenu> nouveauxItems, sf::Vector2f tailleFenetre)
{
    items = std::move(nouveauxItems);

    float largeur = 210.f;
    float hauteur = 12.f;

    for (const ItemMenu& item : items)
    {
        hauteur += hauteurItem(item);

        if (!item.cle.empty())
        {
            const float texte = Dessin::largeurTexte(polices.texte, traduction.formater(item.cle, item.arguments), 14);
            largeur = std::max(largeur, texte + 44.f);
        }
    }

    // Keep the whole menu inside the window.
    position.x = std::clamp(position.x, 6.f, std::max(6.f, tailleFenetre.x - largeur - 6.f));
    position.y = std::clamp(position.y, 6.f, std::max(6.f, tailleFenetre.y - hauteur - 6.f));

    rect = sf::FloatRect(position, {largeur, hauteur});
    ouvert = true;
    age = 0.f;
    survol = -1;
}

void MenuContextuel::fermer()
{
    ouvert = false;
    items.clear();
}

bool MenuContextuel::estOuvert() const
{
    return ouvert;
}

int MenuContextuel::itemA(sf::Vector2f point) const
{
    if (!rect.contains(point))
        return -1;

    float y = rect.position.y + 6.f;

    for (std::size_t i = 0; i < items.size(); i++)
    {
        const float h = hauteurItem(items[i]);

        if (point.y >= y && point.y < y + h)
            return items[i].genre == ItemMenu::Genre::Action || items[i].genre == ItemMenu::Genre::Danger
                ? static_cast<int>(i) : -1;

        y += h;
    }

    return -1;
}

bool MenuContextuel::gererEvenement(const sf::Event& evenement)
{
    if (!ouvert)
        return false;

    if (const auto* mouvement = evenement.getIf<sf::Event::MouseMoved>())
    {
        survol = itemA(sf::Vector2f(mouvement->position));
        return false;
    }

    if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
    {
        const sf::Vector2f point(clic->position);

        if (clic->button == sf::Mouse::Button::Left)
        {
            const int indice = itemA(point);

            if (indice >= 0 && items[indice].actif)
            {
                auto action = items[indice].action;
                fermer();

                if (action)
                    action();
            }
            else if (!rect.contains(point))
            {
                fermer();
            }

            return true;
        }

        // A right click outside closes this menu and lets the click through,
        // so a new menu can open where the user clicked.
        if (!rect.contains(point))
        {
            fermer();
            return false;
        }

        return true;
    }

    if (const auto* touche = evenement.getIf<sf::Event::KeyPressed>())
    {
        if (touche->code == sf::Keyboard::Key::Escape)
        {
            fermer();
            return true;
        }
    }

    return false;
}

void MenuContextuel::mettreAJour(float dt)
{
    if (ouvert)
        age += dt;
}

void MenuContextuel::dessiner(sf::RenderTarget& cible) const
{
    if (!ouvert)
        return;

    const float apparition = std::min(1.f, age / 0.12f);
    const float alpha = apparition;
    const float decalage = (1.f - apparition) * -6.f;

    sf::FloatRect fond = rect;
    fond.position.y += decalage;

    Dessin::lueurRect(cible, fond, 10.f, Theme::cyan, 0.5f * alpha, 14.f);
    Dessin::rectDegrade(cible, fond, 10.f, Dessin::avecAlpha(Theme::popupHaut, alpha),
                        Dessin::avecAlpha(Theme::popupBas, alpha), Dessin::avecAlpha(Theme::estClair() ? Theme::elementBordure : Theme::cyan, 0.6f * alpha), 1.f);

    float y = fond.position.y + 6.f;

    for (std::size_t i = 0; i < items.size(); i++)
    {
        const ItemMenu& item = items[i];
        const float h = hauteurItem(item);

        if (item.genre == ItemMenu::Genre::Separateur)
        {
            Dessin::ligne(cible, {fond.position.x + 12.f, y + h / 2.f}, {fond.position.x + fond.size.x - 12.f, y + h / 2.f},
                          1.f, Dessin::avecAlpha(Theme::bordure, alpha));
        }
        else if (item.genre == ItemMenu::Genre::Titre)
        {
            Dessin::texteGauche(cible, polices.texte, traduction.formater(item.cle, item.arguments), 12,
                                {fond.position.x + 16.f, y + h / 2.f}, Dessin::avecAlpha(Theme::cyan, alpha));
        }
        else
        {
            const bool actif = item.actif;
            const bool danger = item.genre == ItemMenu::Genre::Danger;
            const bool eclaire = static_cast<int>(i) == survol && actif;
            const sf::Color accent = danger ? Theme::rouge : Theme::cyan;

            if (eclaire)
            {
                Dessin::rectArrondi(cible, {{fond.position.x + 5.f, y + 1.f}, {fond.size.x - 10.f, h - 2.f}}, 6.f,
                                    Dessin::avecAlpha(accent, 0.16f * alpha));
                Dessin::rectArrondi(cible, {{fond.position.x + 5.f, y + 6.f}, {3.f, h - 12.f}}, 1.5f, accent);
            }

            sf::Color couleurTexte = danger ? Theme::rouge : Theme::texte;
            if (!actif)
                couleurTexte = Theme::texteDesactive;
            else if (eclaire)
                couleurTexte = danger ? Dessin::eclaircir(Theme::rouge, Theme::estClair() ? 0.f : 0.4f) : Theme::cyan;

            Dessin::texteGauche(cible, polices.texte, traduction.formater(item.cle, item.arguments), 14,
                                {fond.position.x + 20.f, y + h / 2.f}, Dessin::avecAlpha(couleurTexte, alpha));
        }

        y += h;
    }
}
