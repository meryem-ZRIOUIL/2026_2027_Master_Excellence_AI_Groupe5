#include "dataviz/visualization/Visualiseur.h"

#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/LinkedList.h"
#include "dataviz/structures/Queue.h"
#include "dataviz/structures/Stack.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"
#include "dataviz/visualization/ui/Etiquette.h"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace
{
    constexpr float MARGE_ENTETE = 44.f;
    constexpr float MARGE_LEGENDE = 40.f;
    constexpr float MARGE_COTES = 30.f;

    // ---------- colours ----------

    sf::Color couleurRemplissage(EtatVisuel etat)
    {
        switch (etat)
        {
            case EtatVisuel::Actif:    return Theme::actif;
            case EtatVisuel::Trouve:   return Theme::trouve;
            case EtatVisuel::Compare:  return Theme::compare;
            case EtatVisuel::Supprime: return Theme::supprime;
            case EtatVisuel::Normal:   break;
        }
        return Theme::element;
    }

    sf::Color couleurBordure(EtatVisuel etat)
    {
        if (etat == EtatVisuel::Normal)
            return Theme::elementBordure;

        sf::Color c = couleurRemplissage(etat);
        auto eclaircir = [](std::uint8_t v) { return static_cast<std::uint8_t>(std::min(255, v + 60)); };
        return {eclaircir(c.r), eclaircir(c.g), eclaircir(c.b)};
    }

    sf::Color couleurTexte(EtatVisuel etat)
    {
        return etat == EtatVisuel::Compare ? sf::Color(30, 30, 30) : Theme::texte;
    }

    unsigned int tailleTexte(float taille, unsigned int minimum, unsigned int maximum)
    {
        return std::clamp(static_cast<unsigned int>(taille), minimum, maximum);
    }

    // ---------- primitives ----------

    void texteCentre(sf::RenderTarget& cible, const sf::Font& police, const sf::String& contenu,
                     unsigned int taille, sf::Vector2f centre, sf::Color couleur)
    {
        sf::Text texte(police, contenu, taille);
        texte.setFillColor(couleur);
        const sf::FloatRect bornes = texte.getLocalBounds();
        texte.setOrigin({bornes.position.x + bornes.size.x / 2.f,
                         bornes.position.y + bornes.size.y / 2.f});
        texte.setPosition({std::round(centre.x), std::round(centre.y)});
        cible.draw(texte);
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

    void fleche(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, float epaisseur,
                sf::Color couleur, float tailleTete = 11.f)
    {
        const sf::Vector2f delta = b - a;
        const float longueur = std::hypot(delta.x, delta.y);

        if (longueur < 1.f)
            return;

        const sf::Vector2f direction = delta / longueur;
        const sf::Vector2f normale(-direction.y, direction.x);
        const sf::Vector2f baseTete = b - direction * tailleTete;

        ligne(cible, a, baseTete + direction * 1.f, epaisseur, couleur);

        sf::ConvexShape tete(3);
        tete.setPoint(0, b);
        tete.setPoint(1, baseTete + normale * (tailleTete * 0.55f));
        tete.setPoint(2, baseTete - normale * (tailleTete * 0.55f));
        tete.setFillColor(couleur);
        cible.draw(tete);
    }

    void boite(sf::RenderTarget& cible, const sf::FloatRect& rect, EtatVisuel etat)
    {
        sf::RectangleShape forme(rect.size);
        forme.setPosition(rect.position);
        forme.setFillColor(couleurRemplissage(etat));
        forme.setOutlineThickness(2.f);
        forme.setOutlineColor(couleurBordure(etat));
        cible.draw(forme);
    }

    void badge(sf::RenderTarget& cible, const sf::Font& police, const std::string& contenu,
               sf::Vector2f centre)
    {
        sf::Text texte(police, Traduction::depuisUtf8(contenu), 12);
        const sf::FloatRect bornes = texte.getLocalBounds();

        sf::RectangleShape fond({bornes.size.x + 12.f, 18.f});
        fond.setOrigin(fond.getSize() / 2.f);
        fond.setPosition(centre);
        fond.setFillColor(Theme::barreHaut);
        fond.setOutlineThickness(1.f);
        fond.setOutlineColor(Theme::trouve);
        cible.draw(fond);

        texteCentre(cible, police, Traduction::depuisUtf8(contenu), 12, centre, Theme::texte);
    }

    // ---------- layout ----------

    struct Disposition
    {
        std::vector<sf::FloatRect> rects;
        float taille = 0.f;   // element height
    };

    // Lays `n` boxes left-to-right, wrapping to new rows, shrinking them
    // until everything fits in `zone`. `extra` is the vertical room added
    // to every row (labels, arrows) and `decalage` the part of it above the box.
    Disposition disposerEnLignes(int n, const sf::FloatRect& zone, float tailleMax, float tailleMin,
                                 float ratio, float espaceX, float extra, float decalage)
    {
        Disposition disposition;

        if (n <= 0)
            return disposition;

        float h = tailleMax;
        int parLigne = 1;
        int lignes = 1;

        while (true)
        {
            const float w = h * ratio;
            parLigne = std::max(1, static_cast<int>((zone.size.x + espaceX) / (w + espaceX)));
            lignes = (n + parLigne - 1) / parLigne;

            if (lignes * (h + extra) <= zone.size.y || h <= tailleMin)
                break;

            h -= 2.f;
        }

        const float w = h * ratio;
        const int colonnes = std::min(n, parLigne);
        const float largeurBloc = colonnes * (w + espaceX) - espaceX;
        const float hauteurBloc = lignes * (h + extra);
        const float x0 = zone.position.x + (zone.size.x - largeurBloc) / 2.f;
        const float y0 = zone.position.y + std::max(0.f, (zone.size.y - hauteurBloc) / 2.f);

        for (int i = 0; i < n; i++)
        {
            const int ligneIndex = i / parLigne;
            const int colonne = i % parLigne;
            disposition.rects.push_back({{x0 + colonne * (w + espaceX), y0 + ligneIndex * (h + extra) + decalage},
                                         {w, h}});
        }

        disposition.taille = h;
        return disposition;
    }

    sf::Vector2f centreDe(const sf::FloatRect& rect)
    {
        return rect.position + rect.size / 2.f;
    }
}

Visualiseur::Visualiseur(const sf::Font& police, const Traduction& traduction)
    : police(police), traduction(traduction)
{
}

void Visualiseur::setZone(const sf::FloatRect& nouvelleZone)
{
    zone = nouvelleZone;
}

sf::FloatRect Visualiseur::getZone() const
{
    return zone;
}

sf::FloatRect Visualiseur::zoneDessin() const
{
    return {{zone.position.x + MARGE_COTES, zone.position.y + MARGE_ENTETE},
            {zone.size.x - 2.f * MARGE_COTES, zone.size.y - MARGE_ENTETE - MARGE_LEGENDE}};
}

// ==========================================
// GENERAL
// ==========================================

void Visualiseur::dessiner(sf::RenderTarget& cible, const StructureDonnees& structure,
                           const Surbrillance& surbrillance) const
{
    dessinerFond(cible);
    dessinerEntete(cible, structure);
    dessinerLegende(cible);

    if (structure.estVide())
    {
        dessinerMessageVide(cible);
        return;
    }

    if (const auto* tableau = dynamic_cast<const Array*>(&structure))
        dessinerArray(cible, *tableau, surbrillance);
    else if (const auto* liste = dynamic_cast<const LinkedList*>(&structure))
        dessinerListe(cible, *liste, surbrillance);
    else if (const auto* pile = dynamic_cast<const Stack*>(&structure))
        dessinerPile(cible, *pile, surbrillance);
    else if (const auto* file = dynamic_cast<const Queue*>(&structure))
        dessinerFile(cible, *file, surbrillance);
    else if (const auto* arbre = dynamic_cast<const BinarySearchTree*>(&structure))
        dessinerArbre(cible, *arbre, surbrillance);
    else if (const auto* graphe = dynamic_cast<const Graph*>(&structure))
        dessinerGraphe(cible, *graphe, surbrillance);
}

void Visualiseur::dessinerFond(sf::RenderTarget& cible) const
{
    sf::RectangleShape fond(zone.size);
    fond.setPosition(zone.position);
    fond.setFillColor(Theme::canvas);
    cible.draw(fond);

    constexpr float pas = 32.f;
    sf::VertexArray grille(sf::PrimitiveType::Lines);

    for (float x = zone.position.x + pas; x < zone.position.x + zone.size.x; x += pas)
    {
        grille.append({{x, zone.position.y}, Theme::grille});
        grille.append({{x, zone.position.y + zone.size.y}, Theme::grille});
    }

    for (float y = zone.position.y + pas; y < zone.position.y + zone.size.y; y += pas)
    {
        grille.append({{zone.position.x, y}, Theme::grille});
        grille.append({{zone.position.x + zone.size.x, y}, Theme::grille});
    }

    cible.draw(grille);
}

void Visualiseur::dessinerEntete(sf::RenderTarget& cible, const StructureDonnees& structure) const
{
    sf::String contenu;

    if (const auto* graphe = dynamic_cast<const Graph*>(&structure))
    {
        contenu = traduction.formater("canvas.graphe",
            {std::to_string(graphe->getTaille()), std::to_string(graphe->getNombreAretes())});
    }
    else
    {
        contenu = traduction.formater("canvas.taille", {std::to_string(structure.getTaille())});
    }

    sf::Text texte(police, contenu, 14);
    texte.setFillColor(Theme::texteSecondaire);
    texte.setPosition({zone.position.x + 16.f, zone.position.y + 12.f});
    cible.draw(texte);

    if (dynamic_cast<const Graph*>(&structure) != nullptr)
    {
        sf::Text aide(police, traduction.texte("aide.glisser"), 13);
        aide.setFillColor(Theme::texteDesactive);
        const float largeur = aide.getLocalBounds().size.x;
        aide.setPosition({zone.position.x + zone.size.x - largeur - 16.f, zone.position.y + 13.f});
        cible.draw(aide);
    }
}

void Visualiseur::dessinerLegende(sf::RenderTarget& cible) const
{
    const std::pair<const char*, sf::Color> entrees[] = {
        {"legende.actif", Theme::actif},
        {"legende.trouve", Theme::trouve},
        {"legende.compare", Theme::compare},
    };

    float x = zone.position.x + 16.f;
    const float y = zone.position.y + zone.size.y - 26.f;

    for (const auto& [cle, couleur] : entrees)
    {
        sf::RectangleShape pastille({12.f, 12.f});
        pastille.setPosition({x, y + 2.f});
        pastille.setFillColor(couleur);
        cible.draw(pastille);

        sf::Text texte(police, traduction.texte(cle), 13);
        texte.setFillColor(Theme::texteSecondaire);
        texte.setPosition({x + 18.f, y - 1.f});
        cible.draw(texte);

        x += 18.f + texte.getLocalBounds().size.x + 24.f;
    }
}

void Visualiseur::dessinerMessageVide(sf::RenderTarget& cible) const
{
    const sf::String contenu = Etiquette::couperLignes(
        police, traduction.texte("canvas.vide"), 16, std::min(520.f, zone.size.x - 80.f));

    sf::Text texte(police, contenu, 16);
    texte.setFillColor(Theme::texteDesactive);
    const sf::FloatRect bornes = texte.getLocalBounds();
    texte.setOrigin({bornes.position.x + bornes.size.x / 2.f, bornes.position.y + bornes.size.y / 2.f});
    texte.setPosition({std::round(zone.position.x + zone.size.x / 2.f),
                       std::round(zone.position.y + zone.size.y / 2.f)});
    cible.draw(texte);
}

// ==========================================
// ARRAY
// ==========================================

void Visualiseur::dessinerArray(sf::RenderTarget& cible, const Array& tableau, const Surbrillance& s) const
{
    const auto& elements = tableau.getElements();
    const int n = static_cast<int>(elements.size());
    const Disposition d = disposerEnLignes(n, zoneDessin(), 64.f, 26.f, 1.f, 8.f, 30.f, 0.f);

    for (int i = 0; i < n; i++)
    {
        const sf::FloatRect& rect = d.rects[i];
        const EtatVisuel etat = s.etat(i);

        boite(cible, rect, etat);
        texteCentre(cible, police, std::to_string(elements[i]),
                    tailleTexte(d.taille * 0.32f, 10, 20), centreDe(rect), couleurTexte(etat));
        texteCentre(cible, police, std::to_string(i), tailleTexte(d.taille * 0.2f, 10, 13),
                    {rect.position.x + rect.size.x / 2.f, rect.position.y + rect.size.y + 12.f},
                    Theme::texteSecondaire);
    }
}

// ==========================================
// LINKED LIST
// ==========================================

void Visualiseur::dessinerListe(sf::RenderTarget& cible, const LinkedList& liste, const Surbrillance& s) const
{
    std::vector<int> valeurs;

    for (const NoeudListe* noeud = liste.getTete(); noeud != nullptr; noeud = noeud->suivant)
        valeurs.push_back(noeud->valeur);

    const int n = static_cast<int>(valeurs.size());

    // One extra slot for the NULL terminator.
    const Disposition d = disposerEnLignes(n + 1, zoneDessin(), 50.f, 24.f, 1.6f, 44.f, 48.f, 30.f);
    const float h = d.taille;
    const float largeurValeur = h;
    const unsigned int taillePolice = tailleTexte(h * 0.34f, 10, 18);

    for (int i = 0; i < n; i++)
    {
        const sf::FloatRect& rect = d.rects[i];
        const EtatVisuel etat = s.etat(i);

        // Value compartment and "next" pointer compartment.
        boite(cible, {rect.position, {largeurValeur, h}}, etat);
        boite(cible, {{rect.position.x + largeurValeur, rect.position.y}, {rect.size.x - largeurValeur, h}}, etat);

        texteCentre(cible, police, std::to_string(valeurs[i]), taillePolice,
                    {rect.position.x + largeurValeur / 2.f, rect.position.y + h / 2.f}, couleurTexte(etat));

        const sf::Vector2f pointeur(rect.position.x + largeurValeur + (rect.size.x - largeurValeur) / 2.f,
                                    rect.position.y + h / 2.f);

        sf::CircleShape point(4.f);
        point.setOrigin({4.f, 4.f});
        point.setPosition(pointeur);
        point.setFillColor(Theme::texte);
        cible.draw(point);

        const sf::FloatRect& suivant = d.rects[i + 1];
        const float centreSuivantY = suivant.position.y + h / 2.f;

        if (std::abs(suivant.position.y - rect.position.y) < 1.f)
        {
            fleche(cible, pointeur, {suivant.position.x - 2.f, centreSuivantY}, 2.f, Theme::lien);
        }
        else
        {
            // Wrap to the next row with an elbow-shaped arrow.
            const float milieuY = rect.position.y + h + (suivant.position.y - rect.position.y - h) / 2.f;
            const float xEntree = suivant.position.x - 18.f;

            ligne(cible, pointeur, {pointeur.x, milieuY}, 2.f, Theme::lien);
            ligne(cible, {pointeur.x, milieuY}, {xEntree, milieuY}, 2.f, Theme::lien);
            ligne(cible, {xEntree, milieuY}, {xEntree, centreSuivantY}, 2.f, Theme::lien);
            fleche(cible, {xEntree - 1.f, centreSuivantY}, {suivant.position.x - 2.f, centreSuivantY},
                   2.f, Theme::lien);
        }

        if (i == 0)
        {
            const sf::Vector2f haut(rect.position.x + largeurValeur / 2.f, rect.position.y);
            texteCentre(cible, police, traduction.texte("etiquette.tete"), 13,
                        {haut.x, haut.y - 26.f}, Theme::accent);
            fleche(cible, {haut.x, haut.y - 17.f}, {haut.x, haut.y - 3.f}, 2.f, Theme::accent, 8.f);
        }
    }

    const sf::FloatRect& rectNull = d.rects[n];
    texteCentre(cible, police, "NULL", taillePolice,
                {rectNull.position.x + h * 0.6f, rectNull.position.y + h / 2.f}, Theme::texteSecondaire);
}

// ==========================================
// STACK
// ==========================================

void Visualiseur::dessinerPile(sf::RenderTarget& cible, const Stack& pile, const Surbrillance& s) const
{
    const auto& elements = pile.getElements();
    const int n = static_cast<int>(elements.size());
    const sf::FloatRect z = zoneDessin();

    const float largeur = 170.f;
    const float h = std::clamp((z.size.y - 30.f) / static_cast<float>(n), 14.f, 46.f);
    const float x = z.position.x + (z.size.x - largeur) / 2.f;
    const float bas = z.position.y + z.size.y - 6.f;
    const float hauteurConteneur = std::max(n * h, 4.f * 46.f) + 16.f;
    const unsigned int taillePolice = tailleTexte(h * 0.42f, 10, 18);

    // Container: open at the top.
    const sf::Color couleurConteneur = Theme::elementBordure;
    ligne(cible, {x - 10.f, bas - hauteurConteneur}, {x - 10.f, bas + 6.f}, 3.f, couleurConteneur);
    ligne(cible, {x + largeur + 10.f, bas - hauteurConteneur}, {x + largeur + 10.f, bas + 6.f}, 3.f, couleurConteneur);
    ligne(cible, {x - 11.5f, bas + 6.f}, {x + largeur + 11.5f, bas + 6.f}, 3.f, couleurConteneur);

    for (int i = 0; i < n; i++)
    {
        const sf::FloatRect rect({x, bas - (i + 1) * h + 1.f}, {largeur, h - 2.f});
        const EtatVisuel etat = s.etat(i);

        boite(cible, rect, etat);
        texteCentre(cible, police, std::to_string(elements[i]), taillePolice, centreDe(rect), couleurTexte(etat));
    }

    const float yHaut = bas - n * h + h / 2.f;
    const float xFleche = x + largeur + 16.f;
    fleche(cible, {xFleche + 46.f, yHaut}, {xFleche, yHaut}, 2.f, Theme::accent, 9.f);

    sf::Text texte(police, traduction.texte("etiquette.sommet"), 13);
    texte.setFillColor(Theme::accent);
    const sf::FloatRect bornes = texte.getLocalBounds();
    texte.setPosition({xFleche + 52.f, std::round(yHaut - bornes.position.y - bornes.size.y / 2.f)});
    cible.draw(texte);
}

// ==========================================
// QUEUE
// ==========================================

void Visualiseur::dessinerFile(sf::RenderTarget& cible, const Queue& file, const Surbrillance& s) const
{
    const auto& elements = file.getElements();
    const int n = static_cast<int>(elements.size());
    const Disposition d = disposerEnLignes(n, zoneDessin(), 60.f, 26.f, 1.f, 8.f, 48.f, 24.f);

    for (int i = 0; i < n; i++)
    {
        const sf::FloatRect& rect = d.rects[i];
        const EtatVisuel etat = s.etat(i);

        boite(cible, rect, etat);
        texteCentre(cible, police, std::to_string(elements[i]),
                    tailleTexte(d.taille * 0.32f, 10, 20), centreDe(rect), couleurTexte(etat));
    }

    const sf::FloatRect& premier = d.rects.front();
    const sf::FloatRect& dernier = d.rects.back();

    texteCentre(cible, police, traduction.texte("etiquette.debut"), 13,
                {premier.position.x + premier.size.x / 2.f, premier.position.y + premier.size.y + 14.f},
                Theme::accent);
    texteCentre(cible, police, traduction.texte("etiquette.fin"), 13,
                {dernier.position.x + dernier.size.x / 2.f, dernier.position.y - 14.f},
                Theme::compare);
}

// ==========================================
// BINARY SEARCH TREE
// ==========================================

void Visualiseur::dessinerArbre(sf::RenderTarget& cible, const BinarySearchTree& arbre, const Surbrillance& s) const
{
    struct Placement
    {
        const NoeudArbre* noeud;
        int rang;
        int profondeur;
    };

    std::vector<Placement> placements;
    int profondeurMax = 0;

    // In-order rank gives the x position, depth gives the y position:
    // nodes never overlap and the left < node < right rule is visible.
    std::function<void(const NoeudArbre*, int)> parcourir = [&](const NoeudArbre* noeud, int profondeur)
    {
        if (noeud == nullptr)
            return;

        parcourir(noeud->gauche, profondeur + 1);
        placements.push_back({noeud, static_cast<int>(placements.size()), profondeur});
        profondeurMax = std::max(profondeurMax, profondeur);
        parcourir(noeud->droite, profondeur + 1);
    };

    parcourir(arbre.getRacine(), 0);

    const sf::FloatRect z = zoneDessin();
    const int n = static_cast<int>(placements.size());
    const float espaceX = z.size.x / static_cast<float>(n);
    const float hauteurNiveau = std::min(90.f, (z.size.y - 40.f) / static_cast<float>(std::max(profondeurMax, 1)));
    const float rayon = std::clamp(std::min(espaceX * 0.42f, hauteurNiveau * 0.34f), 10.f, 24.f);
    const unsigned int taillePolice = tailleTexte(rayon * 0.72f, 9, 16);

    std::map<const NoeudArbre*, sf::Vector2f> positions;

    for (const auto& p : placements)
    {
        positions[p.noeud] = {z.position.x + (p.rang + 0.5f) * espaceX,
                              z.position.y + 20.f + rayon + p.profondeur * hauteurNiveau};
    }

    for (const auto& p : placements)
    {
        for (const NoeudArbre* enfant : {p.noeud->gauche, p.noeud->droite})
        {
            if (enfant == nullptr)
                continue;

            const EtatVisuel etatParent = s.etat(p.noeud->valeur);
            const EtatVisuel etatEnfant = s.etat(enfant->valeur);
            const bool surligne = etatParent != EtatVisuel::Normal && etatEnfant != EtatVisuel::Normal;

            ligne(cible, positions[p.noeud], positions[enfant], surligne ? 3.5f : 2.f,
                  surligne ? couleurRemplissage(etatEnfant) : Theme::lien);
        }
    }

    for (const auto& p : placements)
    {
        const sf::Vector2f centre = positions[p.noeud];
        const EtatVisuel etat = s.etat(p.noeud->valeur);

        sf::CircleShape cercle(rayon);
        cercle.setOrigin({rayon, rayon});
        cercle.setPosition(centre);
        cercle.setFillColor(couleurRemplissage(etat));
        cercle.setOutlineThickness(2.f);
        cercle.setOutlineColor(couleurBordure(etat));
        cible.draw(cercle);

        texteCentre(cible, police, std::to_string(p.noeud->valeur), taillePolice, centre, couleurTexte(etat));

        auto it = s.etiquettes.find(p.noeud->valeur);
        if (it != s.etiquettes.end())
            badge(cible, police, it->second, {centre.x + rayon * 0.9f, centre.y - rayon - 4.f});
    }

    const sf::Vector2f racine = positions[arbre.getRacine()];
    texteCentre(cible, police, traduction.texte("etiquette.racine"), 12,
                {racine.x, racine.y - rayon - 12.f}, Theme::texteSecondaire);
}

// ==========================================
// GRAPH
// ==========================================

void Visualiseur::dessinerGraphe(sf::RenderTarget& cible, const Graph& graphe, const Surbrillance& s) const
{
    auto position = [&](const Sommet& sommet)
    {
        return zone.position + limiterAuCanvas({sommet.x, sommet.y});
    };

    for (const auto& arete : graphe.getAretes())
    {
        const sf::Vector2f a = position(*arete->source);
        const sf::Vector2f b = position(*arete->destination);
        const sf::Vector2f delta = b - a;
        const float longueur = std::hypot(delta.x, delta.y);

        if (longueur < 2.f * RAYON_SOMMET)
            continue;

        const sf::Vector2f direction = delta / longueur;
        const sf::Vector2f normale(-direction.y, direction.x);

        // Two opposite edges are drawn side by side instead of on top of each other.
        const bool doubleSens = graphe.contientArete(arete->destination->id, arete->source->id);
        const sf::Vector2f decalage = doubleSens ? normale * 7.f : sf::Vector2f();

        const sf::Vector2f debut = a + direction * RAYON_SOMMET + decalage;
        const sf::Vector2f fin = b - direction * (RAYON_SOMMET + 2.f) + decalage;

        const bool surligne = s.aretes.count({arete->source->id, arete->destination->id}) > 0;
        fleche(cible, debut, fin, surligne ? 3.5f : 2.f, surligne ? Theme::trouve : Theme::lien,
               surligne ? 13.f : 11.f);

        const sf::Vector2f milieu = (debut + fin) / 2.f + normale * (doubleSens ? 14.f : 12.f);
        sf::Text poids(police, std::to_string(arete->poids), 13);
        const sf::FloatRect bornes = poids.getLocalBounds();

        sf::RectangleShape fond({bornes.size.x + 8.f, 17.f});
        fond.setOrigin(fond.getSize() / 2.f);
        fond.setPosition(milieu);
        fond.setFillColor(Theme::canvas);
        cible.draw(fond);

        texteCentre(cible, police, std::to_string(arete->poids), 13, milieu,
                    surligne ? Theme::trouve : Theme::compare);
    }

    for (const auto& sommet : graphe.getSommets())
    {
        const sf::Vector2f centre = position(*sommet);
        const EtatVisuel etat = s.etat(sommet->id);

        sf::CircleShape cercle(RAYON_SOMMET);
        cercle.setOrigin({RAYON_SOMMET, RAYON_SOMMET});
        cercle.setPosition(centre);
        cercle.setFillColor(couleurRemplissage(etat));
        cercle.setOutlineThickness(2.f);
        cercle.setOutlineColor(couleurBordure(etat));
        cible.draw(cercle);

        texteCentre(cible, police, Traduction::depuisUtf8(sommet->nom), 15, centre, couleurTexte(etat));

        auto it = s.etiquettes.find(sommet->id);
        if (it != s.etiquettes.end())
            badge(cible, police, it->second, {centre.x, centre.y + RAYON_SOMMET + 13.f});
    }
}

sf::Vector2f Visualiseur::versLocal(sf::Vector2f pointEcran) const
{
    return pointEcran - zone.position;
}

sf::Vector2f Visualiseur::limiterAuCanvas(sf::Vector2f pointLocal) const
{
    const float minX = RAYON_SOMMET + 8.f;
    const float minY = MARGE_ENTETE + RAYON_SOMMET;
    const float maxX = std::max(minX, zone.size.x - RAYON_SOMMET - 8.f);
    const float maxY = std::max(minY, zone.size.y - MARGE_LEGENDE - RAYON_SOMMET - 14.f);

    return {std::clamp(pointLocal.x, minX, maxX), std::clamp(pointLocal.y, minY, maxY)};
}

std::optional<int> Visualiseur::sommetALaPosition(const Graph& graphe, sf::Vector2f pointEcran) const
{
    const auto& sommets = graphe.getSommets();

    // Last drawn is on top, so search backwards.
    for (auto it = sommets.rbegin(); it != sommets.rend(); ++it)
    {
        const sf::Vector2f centre = zone.position + limiterAuCanvas({(*it)->x, (*it)->y});
        const sf::Vector2f delta = pointEcran - centre;

        if (std::hypot(delta.x, delta.y) <= RAYON_SOMMET)
            return (*it)->id;
    }

    return std::nullopt;
}
