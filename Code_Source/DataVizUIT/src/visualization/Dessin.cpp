#include "dataviz/visualization/Dessin.h"

#include "dataviz/visualization/Theme.h"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <algorithm>
#include <cmath>
#include <vector>

namespace
{
    constexpr float PI = 3.14159265358979f;

    std::vector<sf::Vector2f> pointsArrondis(const sf::FloatRect& rect, float rayon)
    {
        rayon = std::max(0.f, std::min(rayon, std::min(rect.size.x, rect.size.y) / 2.f));
        constexpr int segments = 6;

        const float gauche = rect.position.x;
        const float haut = rect.position.y;
        const float droite = rect.position.x + rect.size.x;
        const float bas = rect.position.y + rect.size.y;

        const sf::Vector2f centres[4] = {
            {droite - rayon, haut + rayon},
            {droite - rayon, bas - rayon},
            {gauche + rayon, bas - rayon},
            {gauche + rayon, haut + rayon},
        };

        std::vector<sf::Vector2f> points;
        points.reserve(4 * (segments + 1));

        for (int coin = 0; coin < 4; coin++)
        {
            const float debut = -PI / 2.f + coin * PI / 2.f;

            for (int i = 0; i <= segments; i++)
            {
                const float angle = debut + (PI / 2.f) * static_cast<float>(i) / segments;
                points.push_back({centres[coin].x + rayon * std::cos(angle),
                                  centres[coin].y + rayon * std::sin(angle)});
            }
        }

        return points;
    }
}

namespace Dessin
{
    sf::Color avecAlpha(sf::Color couleur, float alpha)
    {
        couleur.a = static_cast<std::uint8_t>(std::clamp(couleur.a * alpha, 0.f, 255.f));
        return couleur;
    }

    sf::Color melanger(sf::Color a, sf::Color b, float t)
    {
        t = std::clamp(t, 0.f, 1.f);
        auto mix = [t](std::uint8_t x, std::uint8_t y)
        {
            return static_cast<std::uint8_t>(x + (y - x) * t);
        };
        return {mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b), mix(a.a, b.a)};
    }

    sf::Color eclaircir(sf::Color couleur, float quantite)
    {
        return melanger(couleur, sf::Color(255, 255, 255, couleur.a), quantite);
    }

    void rectArrondi(sf::RenderTarget& cible, const sf::FloatRect& rect, float rayon,
                     sf::Color remplissage, sf::Color contour, float epaisseurContour)
    {
        if (Theme::estClair())
            rayon = std::min(rayon, 3.f);

        const auto points = pointsArrondis(rect, rayon);
        sf::ConvexShape forme(points.size());

        for (std::size_t i = 0; i < points.size(); i++)
            forme.setPoint(i, points[i]);

        forme.setFillColor(remplissage);

        if (epaisseurContour > 0.f)
        {
            forme.setOutlineColor(contour);
            forme.setOutlineThickness(epaisseurContour);
        }

        cible.draw(forme);
    }

    void rectDegrade(sf::RenderTarget& cible, const sf::FloatRect& rect, float rayon,
                     sf::Color haut, sf::Color bas, sf::Color contour, float epaisseurContour)
    {
        if (Theme::estClair())
            rayon = std::min(rayon, 3.f);

        const auto points = pointsArrondis(rect, rayon);
        sf::VertexArray eventail(sf::PrimitiveType::TriangleFan);

        auto couleurA = [&](float y)
        {
            return melanger(haut, bas, (y - rect.position.y) / std::max(1.f, rect.size.y));
        };

        const sf::Vector2f centre = rect.position + rect.size / 2.f;
        eventail.append({centre, couleurA(centre.y)});

        for (const auto& p : points)
            eventail.append({p, couleurA(p.y)});

        eventail.append({points.front(), couleurA(points.front().y)});
        cible.draw(eventail);

        if (epaisseurContour > 0.f)
            rectArrondi(cible, rect, rayon, sf::Color::Transparent, contour, epaisseurContour);
    }

    void lueurRect(sf::RenderTarget& cible, const sf::FloatRect& rect, float rayon,
                   sf::Color couleur, float intensite, float portee)
    {
        if (Theme::estClair())
            return;

        constexpr int couches = 4;

        for (int k = couches; k >= 1; k--)
        {
            const float marge = portee * static_cast<float>(k) / couches;
            const float force = (1.f - static_cast<float>(k - 1) / couches);
            const sf::FloatRect agrandi({rect.position.x - marge, rect.position.y - marge},
                                        {rect.size.x + 2.f * marge, rect.size.y + 2.f * marge});

            rectArrondi(cible, agrandi, rayon + marge,
                        avecAlpha(couleur, 0.07f * force * force * intensite * 3.f));
        }
    }

    void lueurCercle(sf::RenderTarget& cible, sf::Vector2f centre, float rayon,
                     sf::Color couleur, float intensite, float portee)
    {
        if (Theme::estClair())
            return;

        constexpr int couches = 5;

        for (int k = couches; k >= 1; k--)
        {
            const float marge = portee * static_cast<float>(k) / couches;
            const float force = (1.f - static_cast<float>(k - 1) / couches);
            cercle(cible, centre, rayon + marge, avecAlpha(couleur, 0.06f * force * force * intensite * 3.f));
        }
    }

    void cercle(sf::RenderTarget& cible, sf::Vector2f centre, float rayon, sf::Color remplissage,
                sf::Color contour, float epaisseurContour)
    {
        if (rayon <= 0.f)
            return;

        sf::CircleShape forme(rayon, 40);
        forme.setOrigin({rayon, rayon});
        forme.setPosition(centre);
        forme.setFillColor(remplissage);

        if (epaisseurContour > 0.f)
        {
            forme.setOutlineColor(contour);
            forme.setOutlineThickness(epaisseurContour);
        }

        cible.draw(forme);
    }

    void degradeVertical(sf::RenderTarget& cible, const sf::FloatRect& rect, sf::Color haut, sf::Color bas)
    {
        sf::VertexArray quad(sf::PrimitiveType::TriangleStrip, 4);
        quad[0] = {{rect.position.x, rect.position.y}, haut};
        quad[1] = {{rect.position.x + rect.size.x, rect.position.y}, haut};
        quad[2] = {{rect.position.x, rect.position.y + rect.size.y}, bas};
        quad[3] = {{rect.position.x + rect.size.x, rect.position.y + rect.size.y}, bas};
        cible.draw(quad);
    }

    void ligne(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, float epaisseur, sf::Color couleur)
    {
        const sf::Vector2f delta = b - a;
        const float longueur = std::hypot(delta.x, delta.y);

        if (longueur < 0.5f)
            return;

        sf::RectangleShape trait({longueur, epaisseur});
        trait.setOrigin({0.f, epaisseur / 2.f});
        trait.setPosition(a);
        trait.setRotation(sf::radians(std::atan2(delta.y, delta.x)));
        trait.setFillColor(couleur);
        cible.draw(trait);
    }

    void ligneLueur(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, float epaisseur,
                    sf::Color couleur, float intensite)
    {
        if (!Theme::estClair())
        {
            ligne(cible, a, b, epaisseur + 8.f, avecAlpha(couleur, 0.08f * intensite * 3.f));
            ligne(cible, a, b, epaisseur + 4.f, avecAlpha(couleur, 0.16f * intensite * 2.f));
        }

        ligne(cible, a, b, epaisseur, couleur);
    }

    void fleche(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, float epaisseur,
                sf::Color couleur, float tailleTete)
    {
        const sf::Vector2f delta = b - a;
        const float longueur = std::hypot(delta.x, delta.y);

        if (longueur < 1.f)
            return;

        const sf::Vector2f direction = delta / longueur;
        const sf::Vector2f normale(-direction.y, direction.x);
        const sf::Vector2f baseTete = b - direction * tailleTete;

        ligne(cible, a, baseTete + direction, epaisseur, couleur);

        sf::ConvexShape tete(3);
        tete.setPoint(0, b);
        tete.setPoint(1, baseTete + normale * (tailleTete * 0.55f));
        tete.setPoint(2, baseTete - normale * (tailleTete * 0.55f));
        tete.setFillColor(couleur);
        cible.draw(tete);
    }

    void courbe(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f controleA, sf::Vector2f controleB,
                sf::Vector2f b, float epaisseur, sf::Color couleur, bool avecTete)
    {
        constexpr int segments = 28;
        const float demi = epaisseur / 2.f;

        auto point = [&](float t)
        {
            const float u = 1.f - t;
            return a * (u * u * u) + controleA * (3.f * u * u * t) + controleB * (3.f * u * t * t) + b * (t * t * t);
        };

        sf::VertexArray ruban(sf::PrimitiveType::TriangleStrip);
        sf::Vector2f direction(1.f, 0.f);

        for (int i = 0; i <= segments; i++)
        {
            const float t = static_cast<float>(i) / segments;
            const sf::Vector2f delta = point(std::min(1.f, t + 0.01f)) - point(std::max(0.f, t - 0.01f));
            const float longueur = std::hypot(delta.x, delta.y);

            if (longueur > 0.001f)
                direction = delta / longueur;

            const sf::Vector2f normale(-direction.y, direction.x);
            const sf::Vector2f p = point(t);
            ruban.append({p + normale * demi, couleur});
            ruban.append({p - normale * demi, couleur});
        }

        cible.draw(ruban);

        if (avecTete)
        {
            const sf::Vector2f normale(-direction.y, direction.x);
            sf::ConvexShape tete(3);
            tete.setPoint(0, b + direction * 2.f);
            tete.setPoint(1, b - direction * 9.f + normale * 6.f);
            tete.setPoint(2, b - direction * 9.f - normale * 6.f);
            tete.setFillColor(couleur);
            cible.draw(tete);
        }
    }

    void texteCentre(sf::RenderTarget& cible, const sf::Font& police, const sf::String& contenu,
                     unsigned int taille, sf::Vector2f centre, sf::Color couleur)
    {
        sf::Text texte(police, contenu, taille);
        texte.setFillColor(couleur);
        const sf::FloatRect bornes = texte.getLocalBounds();
        // Whole pixels only, otherwise the glyphs are blurred.
        texte.setOrigin({std::round(bornes.position.x + bornes.size.x / 2.f),
                         std::round(bornes.position.y + bornes.size.y / 2.f)});
        texte.setPosition({std::round(centre.x), std::round(centre.y)});
        cible.draw(texte);
    }

    void texteGauche(sf::RenderTarget& cible, const sf::Font& police, const sf::String& contenu,
                     unsigned int taille, sf::Vector2f positionCentreVertical, sf::Color couleur)
    {
        sf::Text texte(police, contenu, taille);
        texte.setFillColor(couleur);
        const sf::FloatRect reference = sf::Text(police, "Ag", taille).getLocalBounds();
        texte.setPosition({std::round(positionCentreVertical.x),
                           std::round(positionCentreVertical.y - reference.position.y - reference.size.y / 2.f)});
        cible.draw(texte);
    }

    float largeurTexte(const sf::Font& police, const sf::String& contenu, unsigned int taille)
    {
        return sf::Text(police, contenu, taille).getLocalBounds().size.x;
    }

    void badge(sf::RenderTarget& cible, const sf::Font& police, const std::string& contenuUtf8,
               sf::Vector2f centre, sf::Color couleur)
    {
        const sf::String contenu = depuisUtf8(contenuUtf8);
        const float largeur = largeurTexte(police, contenu, 12) + 14.f;
        const sf::FloatRect rect({centre.x - largeur / 2.f, centre.y - 9.f}, {largeur, 18.f});

        rectArrondi(cible, rect, 9.f, Theme::fondBas, couleur, 1.f);
        texteCentre(cible, police, contenu, 12, centre, couleur);
    }

    sf::String couperLignes(const sf::Font& police, const sf::String& texte, unsigned int taille,
                            float largeurMax)
    {
        sf::String resultat;
        sf::String ligneCourante;
        sf::String mot;

        auto ajouterMot = [&]()
        {
            if (mot.isEmpty())
                return;

            const sf::String essai = ligneCourante.isEmpty() ? mot : ligneCourante + " " + mot;

            if (!ligneCourante.isEmpty() && largeurTexte(police, essai, taille) > largeurMax)
            {
                resultat += ligneCourante + "\n";
                ligneCourante = mot;
            }
            else
            {
                ligneCourante = essai;
            }

            mot.clear();
        };

        for (char32_t c : texte)
        {
            if (c == U' ')
                ajouterMot();
            else
                mot += c;
        }

        ajouterMot();
        resultat += ligneCourante;
        return resultat;
    }

    sf::String depuisUtf8(const std::string& texte)
    {
        return sf::String::fromUtf8(texte.begin(), texte.end());
    }
}
