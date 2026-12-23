#include "dataviz/visualization/Visualiseur.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <algorithm>
#include <cmath>
#include <functional>
#include <string>

namespace
{
    constexpr float MARGE_ENTETE = 54.f;
    constexpr float MARGE_LEGENDE = 44.f;
    constexpr float MARGE_COTES = 36.f;
    constexpr int CLE_FANTOME = -1000000;

    sf::Color couleurEtat(EtatVisuel etat)
    {
        switch (etat)
        {
            case EtatVisuel::Actif:    return Theme::actif;
            case EtatVisuel::Trouve:   return Theme::trouve;
            case EtatVisuel::Compare:  return Theme::compare;
            case EtatVisuel::Supprime: return Theme::supprime;
            case EtatVisuel::Attenue:  return Theme::attenue;
            case EtatVisuel::Normal:   break;
        }
        return Theme::elementBordure;
    }

    float apparitionEchelle(float t)
    {
        // ease-out-back: overshoots a little, then settles
        t = std::clamp(t, 0.f, 1.f);
        constexpr float c1 = 1.70158f;
        constexpr float c3 = c1 + 1.f;
        const float u = t - 1.f;
        return 1.f + c3 * u * u * u + c1 * u * u;
    }

    unsigned int taillePolice(float taille, unsigned int minimum, unsigned int maximum)
    {
        return std::clamp(static_cast<unsigned int>(taille), minimum, maximum);
    }

    const char* cleTitre(TypeStructure type)
    {
        switch (type)
        {
            case TypeStructure::Array:            return "onglet.array";
            case TypeStructure::LinkedList:       return "onglet.liste";
            case TypeStructure::Stack:            return "onglet.pile";
            case TypeStructure::Queue:            return "onglet.file";
            case TypeStructure::BinarySearchTree: return "onglet.arbre";
            case TypeStructure::Graph:            return "onglet.graphe";
        }
        return "";
    }

    struct Disposition
    {
        std::vector<sf::FloatRect> rects;
        float taille = 0.f;   // element height
    };

    // Lays `n` boxes left-to-right, wrapping to new rows, shrinking them until
    // everything fits in `zone`. `extra` is the vertical room added to every row
    // (labels, arrows) and `decalage` the part of it above the box.
    Disposition disposerEnLignes(int n, const sf::FloatRect& zone, float tailleMax, float tailleMin,
                                 float ratio, float espaceX, float extra, float decalage,
                                 bool preferUneLigne = false)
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

            const bool tient = lignes * (h + extra) <= zone.size.y && (!preferUneLigne || lignes == 1);

            if (tient || h <= tailleMin)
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

    float distanceSegment(sf::Vector2f p, sf::Vector2f a, sf::Vector2f b)
    {
        const sf::Vector2f ab = b - a;
        const float longueur2 = ab.x * ab.x + ab.y * ab.y;

        if (longueur2 < 0.0001f)
            return std::hypot(p.x - a.x, p.y - a.y);

        const float t = std::clamp(((p.x - a.x) * ab.x + (p.y - a.y) * ab.y) / longueur2, 0.f, 1.f);
        const sf::Vector2f projete = a + ab * t;
        return std::hypot(p.x - projete.x, p.y - projete.y);
    }
}

Visualiseur::Visualiseur(const Polices& polices, const Traduction& traduction)
    : polices(polices), traduction(traduction)
{
}

// ==========================================
// STATE
// ==========================================

void Visualiseur::setZone(const sf::FloatRect& nouvelleZone, sf::Vector2f reference)
{
    zone = nouvelleZone;
    tailleReference = reference;
}

sf::Vector2f Visualiseur::getTailleReference() const
{
    return tailleReference;
}

sf::Vector2f Visualiseur::echelleGraphe() const
{
    // A little less than the area during a lesson, for the labels under vertices.
    const float marge = lecon ? 22.f : 0.f;
    return {zone.size.x / std::max(1.f, tailleReference.x), (zone.size.y - marge) / std::max(1.f, tailleReference.y)};
}

void Visualiseur::setLecon(bool valeur)
{
    lecon = valeur;
}

sf::FloatRect Visualiseur::getZone() const
{
    return zone;
}

void Visualiseur::afficher(const Instantane& instantane, const Surbrillance& nouvelleSurbrillance)
{
    changerAffiche(instantane);
    surbrillance = nouvelleSurbrillance;
}

void Visualiseur::afficherVivant(const Instantane& instantane)
{
    changerAffiche(instantane);
}

void Visualiseur::definirSurbrillance(const Surbrillance& nouvelleSurbrillance)
{
    surbrillance = nouvelleSurbrillance;
}

void Visualiseur::reinitialiser()
{
    animes.clear();
    fantomes.clear();
    glisse.reset();
    emplacements.clear();
    tension = 0.f;
    survol.reset();
    selection.reset();
    sommetEnDeplacement.reset();
    apercuSource.reset();
}

void Visualiseur::mettreAJour(float deltaTemps)
{
    dt = std::min(deltaTemps, 0.1f);
    temps += dt;
    tension = std::clamp(tension + (glisse ? dt * 7.f : -dt * 2.5f), 0.f, 1.f);

    for (auto& fantome : fantomes)
        fantome.progression += dt * 4.f;

    fantomes.erase(std::remove_if(fantomes.begin(), fantomes.end(),
                                  [](const Fantome& f) { return f.progression >= 1.f; }),
                   fantomes.end());
}

void Visualiseur::setSurvol(std::optional<int> cle)
{
    survol = cle;
}

void Visualiseur::setSelection(std::optional<int> cle)
{
    selection = cle;
}

void Visualiseur::setSommetEnDeplacement(std::optional<int> id)
{
    sommetEnDeplacement = id;
}

void Visualiseur::setApercuArete(std::optional<int> sourceId, sf::Vector2f sourisEcran)
{
    apercuSource = sourceId;
    apercuSouris = sourisEcran;
}

const Instantane& Visualiseur::getAffiche() const
{
    return affiche;
}

float Visualiseur::pulsation() const
{
    return 0.5f + 0.5f * std::sin(temps * 4.2f);
}

sf::FloatRect Visualiseur::zoneDessin() const
{
    return {{zone.position.x + MARGE_COTES, zone.position.y + MARGE_ENTETE},
            {zone.size.x - 2.f * MARGE_COTES, zone.size.y - MARGE_ENTETE - MARGE_LEGENDE}};
}

Visualiseur::ElementAnime& Visualiseur::animer(int cle, sf::Vector2f cible, bool lisser)
{
    auto it = animes.find(cle);

    if (it == animes.end())
    {
        ElementAnime nouveau;
        nouveau.position = cible;
        it = animes.emplace(cle, nouveau).first;
    }

    ElementAnime& element = it->second;
    element.vu = true;

    if (estGlisse(cle))
    {
        sf::Vector2f decalage = glisse->souris - glisse->prise - cible;

        // Rubber band: the further it is pulled, the more it resists.
        if (resisteAuGlisse())
            decalage *= 70.f / (70.f + std::hypot(decalage.x, decalage.y));

        element.position = cible + decalage;
        element.vitesse = {};
        element.ressort = true;
    }
    else if (element.ressort)
    {
        constexpr float raideur = 300.f;
        constexpr float amortissement = 21.f;
        const int pas = std::max(1, static_cast<int>(std::ceil(dt * 240.f)));
        const float h = dt / static_cast<float>(pas);

        for (int i = 0; i < pas; i++)
        {
            element.vitesse += ((cible - element.position) * raideur - element.vitesse * amortissement) * h;
            element.position += element.vitesse * h;
        }

        const sf::Vector2f reste = cible - element.position;
        if (std::hypot(reste.x, reste.y) < 0.5f && std::hypot(element.vitesse.x, element.vitesse.y) < 8.f)
            element.ressort = false;
    }
    else if (lisser)
        element.position += (cible - element.position) * (1.f - std::exp(-dt * 10.f));
    else
        element.position = cible;

    element.apparition = std::min(1.f, element.apparition + dt * 4.5f);
    return element;
}

void Visualiseur::nettoyerAnimes()
{
    for (auto it = animes.begin(); it != animes.end();)
    {
        if (!it->second.vu)
        {
            ajouterFantome(it->second);
            it = animes.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void Visualiseur::ajouterFantome(const ElementAnime& element)
{
    // Empty slots and elements that were never drawn have nothing to fade out.
    if (!element.texte.empty() && element.taille.x > 0.f)
        fantomes.push_back({element, 0.f});
}

// Elements of linear structures are keyed by index. When the values change,
// find where each one went so its box travels there instead of being relabelled.
void Visualiseur::changerAffiche(const Instantane& instantane)
{
    if (!(instantane == affiche))
        dessine = false;

    const bool lineaire = instantane.type != TypeStructure::BinarySearchTree && instantane.type != TypeStructure::Graph;
    const bool arbre = instantane.type == TypeStructure::BinarySearchTree;

    // Traced pictures identify nodes, live ones use values or positions.
    if (instantane.type == affiche.type && (arbre || instantane.chainee || affiche.chainee))
    {
        std::map<int, int> correspondance;      // new key -> old key

        if (arbre)
        {
            for (const NoeudVue& n : instantane.noeuds)
            {
                for (const NoeudVue& ancien : affiche.noeuds)
                {
                    if (ancien.valeur == n.valeur && !correspondance.count(n.cle))
                        correspondance[n.cle] = ancien.cle;
                }
                for (const NoeudVue& ancien : affiche.noeuds)
                {
                    if (ancien.cle == n.cle)
                        correspondance[n.cle] = ancien.cle;
                }
            }
        }
        else if (instantane.chainee != affiche.chainee)
        {
            const std::vector<int> avant = affiche.clesOrdonnees();
            const std::vector<int> apres = instantane.clesOrdonnees();

            for (std::size_t i = 0; i < avant.size() && i < apres.size(); i++)
                correspondance[apres[i]] = avant[i];
        }
        else
        {
            affiche = instantane;
            return;
        }

        std::map<int, ElementAnime> nouveaux;

        for (const auto& [nouvelle, ancienne] : correspondance)
        {
            auto it = animes.find(ancienne);
            if (it != animes.end())
                nouveaux[nouvelle] = it->second;
        }

        for (const auto& [cle, element] : animes)
        {
            const bool repris = std::any_of(correspondance.begin(), correspondance.end(),
                                            [cle = cle](const auto& c) { return c.second == cle; });
            if (!repris)
                ajouterFantome(element);
        }

        animes = std::move(nouveaux);
        affiche = instantane;
        return;
    }

    if (!lineaire || instantane.type != affiche.type || instantane.valeurs == affiche.valeurs)
    {
        affiche = instantane;
        return;
    }

    const std::vector<int>& avant = affiche.valeurs;
    const std::vector<int>& apres = instantane.valeurs;
    std::vector<int> origine(apres.size(), -1);
    std::vector<bool> pris(avant.size(), false);

    for (std::size_t i = 0; i < apres.size() && i < avant.size(); i++)
    {
        if (apres[i] == avant[i])
        {
            origine[i] = static_cast<int>(i);
            pris[i] = true;
        }
    }

    for (std::size_t i = 0; i < apres.size(); i++)
    {
        for (std::size_t j = 0; origine[i] < 0 && j < avant.size(); j++)
        {
            if (!pris[j] && avant[j] == apres[i])
            {
                origine[i] = static_cast<int>(j);
                pris[j] = true;
            }
        }
    }

    // A slot whose value was overwritten (merge sort) keeps its box.
    for (std::size_t i = 0; i < apres.size() && i < avant.size(); i++)
    {
        if (origine[i] < 0 && !pris[i] && avant[i] != CASE_VIDE && apres[i] != CASE_VIDE &&
            avant.size() == apres.size())
        {
            origine[i] = static_cast<int>(i);
            pris[i] = true;
        }
    }

    std::map<int, ElementAnime> nouveaux;

    for (std::size_t i = 0; i < apres.size(); i++)
    {
        auto it = animes.find(origine[i]);
        if (origine[i] >= 0 && it != animes.end())
            nouveaux[static_cast<int>(i)] = it->second;
    }

    for (const auto& [cle, element] : animes)
    {
        if (cle >= 0 && cle < static_cast<int>(pris.size()) && !pris[cle])
            ajouterFantome(element);
    }

    animes = std::move(nouveaux);
    affiche = instantane;
}

// ==========================================
// DRAGGING
// ==========================================

void Visualiseur::commencerGlisse(int cle, sf::Vector2f souris)
{
    auto it = animes.find(cle);

    if (it == animes.end())
        return;

    glisse = Glisse{cle, cle, false, souris - it->second.position, souris};
}

void Visualiseur::deplacerGlisse(sf::Vector2f souris)
{
    if (!glisse)
        return;

    glisse->souris = {std::clamp(souris.x, zone.position.x, zone.position.x + zone.size.x),
                      std::clamp(souris.y, zone.position.y, zone.position.y + zone.size.y)};
    mettreAJourDestination(emplacements);
}

void Visualiseur::terminerGlisse()
{
    glisse.reset();
}

const std::optional<Visualiseur::Glisse>& Visualiseur::getGlisse() const
{
    return glisse;
}

void Visualiseur::permuter(int origine, int destination)
{
    const int n = static_cast<int>(affiche.valeurs.size());

    if (origine < 0 || origine >= n || destination < 0 || destination >= n)
        return;

    std::map<int, ElementAnime> nouveaux;

    for (const auto& [cle, element] : animes)
    {
        int nouvelle = destination;

        if (cle != origine)
        {
            nouvelle = cle > origine ? cle - 1 : cle;
            nouvelle += nouvelle >= destination ? 1 : 0;
        }

        nouveaux[nouvelle] = element;
    }

    animes = std::move(nouveaux);

    const int valeur = affiche.valeurs[origine];
    affiche.valeurs.erase(affiche.valeurs.begin() + origine);
    affiche.valeurs.insert(affiche.valeurs.begin() + destination, valeur);
}

void Visualiseur::retirer(int cle)
{
    if (cle < 0 || cle >= static_cast<int>(affiche.valeurs.size()))
        return;

    std::map<int, ElementAnime> nouveaux;

    for (const auto& [ancienne, element] : animes)
    {
        if (ancienne == cle)
            ajouterFantome(element);
        else
            nouveaux[ancienne > cle ? ancienne - 1 : ancienne] = element;
    }

    animes = std::move(nouveaux);
    affiche.valeurs.erase(affiche.valeurs.begin() + cle);
}

bool Visualiseur::estGlisse(int cle) const
{
    return glisse && glisse->cle == cle;
}

bool Visualiseur::estElastique(int cle) const
{
    auto it = animes.find(cle);
    return estGlisse(cle) || (it != animes.end() && it->second.ressort);
}

bool Visualiseur::resisteAuGlisse() const
{
    if (!glisse)
        return false;

    return (affiche.type == TypeStructure::Stack && glisse->cle != static_cast<int>(affiche.valeurs.size()) - 1) ||
           (affiche.type == TypeStructure::Queue && glisse->cle != 0);
}

int Visualiseur::emplacementDe(int indice) const
{
    if (!glisse)
        return indice;

    if (indice == glisse->cle)
        return glisse->destination;

    const int sansGlisse = indice > glisse->cle ? indice - 1 : indice;
    return sansGlisse >= glisse->destination ? sansGlisse + 1 : sansGlisse;
}

std::vector<int> Visualiseur::ordreAffichage(int n) const
{
    std::vector<int> ordre(n);

    for (int i = 0; i < n; i++)
        ordre[emplacementDe(i)] = i;

    return ordre;
}

void Visualiseur::mettreAJourDestination(const std::vector<sf::FloatRect>& slots)
{
    // Tree nodes are keyed by value and have no slot.
    if (!glisse || affiche.type == TypeStructure::BinarySearchTree || affiche.type == TypeStructure::Graph ||
        glisse->cle >= static_cast<int>(slots.size()))
        return;

    const sf::Vector2f centre = glisse->souris - glisse->prise + slots[glisse->cle].size / 2.f;

    if (affiche.type == TypeStructure::Array || affiche.type == TypeStructure::LinkedList)
    {
        float meilleure = 1e9f;

        for (std::size_t i = 0; i < slots.size(); i++)
        {
            const sf::Vector2f delta = centre - (slots[i].position + slots[i].size / 2.f);
            const float distance = std::hypot(delta.x, delta.y);

            if (distance < meilleure)
            {
                meilleure = distance;
                glisse->destination = static_cast<int>(i);
            }
        }
    }
    else if (!resisteAuGlisse())
    {
        const sf::FloatRect& slot = slots[glisse->cle];
        const sf::Vector2f delta = centre - (slot.position + slot.size / 2.f);
        glisse->sorti = std::abs(delta.x) > slot.size.x * 0.75f + 20.f || std::abs(delta.y) > 95.f;
    }
}

void Visualiseur::lienElastique(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, bool avecTete,
                                float alpha) const
{
    const float longueur = std::hypot(b.x - a.x, b.y - a.y);
    const float tirage = std::max(10.f, longueur * 0.45f);
    const float epaisseur = std::clamp(4.f - longueur / 110.f, 1.4f, 3.6f);     // thinner as it stretches

    Dessin::courbe(cible, a, a + sf::Vector2f(tirage, 0.f), b - sf::Vector2f(tirage, 0.f), b, epaisseur,
                   Dessin::avecAlpha(Theme::cyan, alpha), avecTete);
}

// Stack and Queue: the band holding an element to its slot. It snaps once
// the element has been pulled out.
void Visualiseur::attache(sf::RenderTarget& cible, const sf::FloatRect& slot, sf::Vector2f centreElement) const
{
    Dessin::rectArrondi(cible, slot, 8.f, sf::Color::Transparent, Dessin::avecAlpha(Theme::cyan, 0.45f), 1.f);

    if (glisse && !glisse->sorti)
    {
        const sf::Vector2f centre = slot.position + slot.size / 2.f;
        const float longueur = std::hypot(centreElement.x - centre.x, centreElement.y - centre.y);
        Dessin::ligne(cible, centre, centreElement, std::clamp(6.f - longueur / 28.f, 1.4f, 6.f), Theme::cyan);
        Dessin::cercle(cible, centre, 4.f, Theme::cyan);
    }
}

// ==========================================
// MOUSE QUERIES
// ==========================================

bool Visualiseur::estAJour() const
{
    return dessine;
}

std::optional<int> Visualiseur::elementA(sf::Vector2f point) const
{
    for (auto it = zones.rbegin(); it != zones.rend(); ++it)
    {
        if (it->cercle)
        {
            if (std::hypot(point.x - it->centre.x, point.y - it->centre.y) <= it->rayon)
                return it->cle;
        }
        else if (it->rect.contains(point))
        {
            return it->cle;
        }
    }

    return std::nullopt;
}

std::optional<std::pair<int, int>> Visualiseur::areteA(sf::Vector2f point) const
{
    std::optional<std::pair<int, int>> meilleure;
    float meilleureDistance = 9.f;

    for (const auto& segment : segments)
    {
        const float distance = distanceSegment(point, segment.a, segment.b);

        if (distance < meilleureDistance)
        {
            meilleureDistance = distance;
            meilleure = std::make_pair(segment.source, segment.destination);
        }
    }

    return meilleure;
}

sf::Vector2f Visualiseur::positionEcranSommet(int id) const
{
    auto it = animes.find(id);

    if (it != animes.end())
        return it->second.position;

    if (const SommetVue* sommet = affiche.sommet(id))
        return zone.position + sf::Vector2f(sommet->x, sommet->y);

    return zone.position;
}

sf::Vector2f Visualiseur::versLocal(sf::Vector2f pointEcran) const
{
    const sf::Vector2f echelle = echelleGraphe();
    return {(pointEcran.x - zone.position.x) / echelle.x, (pointEcran.y - zone.position.y) / echelle.y};
}

sf::Vector2f Visualiseur::limiterAuCanvas(sf::Vector2f pointLocal) const
{
    const float minX = RAYON_SOMMET + 12.f;
    const float minY = MARGE_ENTETE + RAYON_SOMMET + 6.f;
    const float maxX = std::max(minX, tailleReference.x - RAYON_SOMMET - 12.f);
    const float maxY = std::max(minY, tailleReference.y - MARGE_LEGENDE - RAYON_SOMMET - 14.f);

    return {std::clamp(pointLocal.x, minX, maxX), std::clamp(pointLocal.y, minY, maxY)};
}

// ==========================================
// FRAME
// ==========================================

void Visualiseur::dessiner(sf::RenderTarget& cible)
{
    zones.clear();
    segments.clear();
    dessine = true;

    for (auto& [cle, element] : animes)
        element.vu = false;

    dessinerFond(cible);
    dessinerEntete(cible);
    dessinerLegende(cible);
    dessinerFantomes(cible);

    if (affiche.estVide())
    {
        nettoyerAnimes();
        dessinerMessageVide(cible);
        return;
    }

    switch (affiche.type)
    {
        case TypeStructure::Array:            dessinerTableau(cible); break;
        case TypeStructure::LinkedList:
            if (affiche.chainee)
                dessinerChaine(cible);
            else
                dessinerListe(cible);
            break;
        case TypeStructure::Stack:            dessinerPile(cible); break;
        case TypeStructure::Queue:            dessinerFile(cible); break;
        case TypeStructure::BinarySearchTree: dessinerArbre(cible); break;
        case TypeStructure::Graph:            dessinerGraphe(cible); break;
    }

    nettoyerAnimes();
}

void Visualiseur::dessinerFond(sf::RenderTarget& cible) const
{
    Dessin::degradeVertical(cible, zone, Theme::fondHaut, Theme::fondBas);

    if (Theme::estClair())
        return;

    constexpr float pas = 40.f;
    sf::VertexArray grille(sf::PrimitiveType::Lines);
    const float decalageX = std::fmod(temps * 4.f, pas);

    for (float x = zone.position.x + pas - decalageX; x < zone.position.x + zone.size.x; x += pas)
    {
        if (x < zone.position.x)
            continue;
        grille.append({{x, zone.position.y}, Theme::grille});
        grille.append({{x, zone.position.y + zone.size.y}, Theme::grille});
    }

    for (float y = zone.position.y + pas; y < zone.position.y + zone.size.y; y += pas)
    {
        grille.append({{zone.position.x, y}, Theme::grille});
        grille.append({{zone.position.x + zone.size.x, y}, Theme::grille});
    }

    cible.draw(grille);

    // Corner brackets
    const sf::Color coin = Dessin::avecAlpha(Theme::cyan, 0.55f);
    const float x0 = zone.position.x + 10.f;
    const float y0 = zone.position.y + 10.f;
    const float x1 = zone.position.x + zone.size.x - 10.f;
    const float y1 = zone.position.y + zone.size.y - 10.f;
    constexpr float l = 20.f;

    Dessin::ligne(cible, {x0, y0}, {x0 + l, y0}, 2.f, coin);
    Dessin::ligne(cible, {x0, y0}, {x0, y0 + l}, 2.f, coin);
    Dessin::ligne(cible, {x1, y0}, {x1 - l, y0}, 2.f, coin);
    Dessin::ligne(cible, {x1, y0}, {x1, y0 + l}, 2.f, coin);
    Dessin::ligne(cible, {x0, y1}, {x0 + l, y1}, 2.f, coin);
    Dessin::ligne(cible, {x0, y1}, {x0, y1 - l}, 2.f, coin);
    Dessin::ligne(cible, {x1, y1}, {x1 - l, y1}, 2.f, coin);
    Dessin::ligne(cible, {x1, y1}, {x1, y1 - l}, 2.f, coin);
}

void Visualiseur::dessinerEntete(sf::RenderTarget& cible) const
{
    const sf::String titre = traduction.texte(cleTitre(affiche.type));
    sf::Text texteTitre(polices.titre, titre, 16);
    texteTitre.setFillColor(Theme::estClair() ? Theme::texte : Theme::cyan);
    texteTitre.setLetterSpacing(Theme::estClair() ? 1.f : 1.6f);
    texteTitre.setPosition({zone.position.x + 28.f, zone.position.y + 20.f});
    cible.draw(texteTitre);

    sf::String detail;

    if (affiche.type == TypeStructure::Graph)
    {
        detail = traduction.formater("canvas.graphe",
            {std::to_string(affiche.sommets.size()), std::to_string(affiche.aretes.size())});
    }
    else
    {
        detail = traduction.formater("canvas.taille", {std::to_string(affiche.taille())});
    }

    // The program has its own `taille` variable: a second count next to it
    // would disagree in the middle of an operation.
    if (lecon)
        return;

    const float x = zone.position.x + 28.f + texteTitre.getLocalBounds().size.x + 20.f;
    Dessin::texteGauche(cible, polices.texte, detail, 13, {x, zone.position.y + 30.f}, Theme::texteSecondaire);

    if (affiche.type == TypeStructure::Graph)
    {
        const sf::String aide = traduction.texte("aide.graphe");
        const float largeur = Dessin::largeurTexte(polices.texte, aide, 12);
        Dessin::texteGauche(cible, polices.texte, aide,
                            12, {zone.position.x + zone.size.x - largeur - 28.f, zone.position.y + 30.f},
                            Theme::texteDesactive);
    }
    else
    {
        const char* cle = affiche.type == TypeStructure::Stack ? "aide.pile"
                        : affiche.type == TypeStructure::Queue ? "aide.file"
                        : affiche.type == TypeStructure::BinarySearchTree ? "aide.arbre" : "aide.clicDroit";
        const sf::String aide = traduction.texte(cle);
        const float largeur = Dessin::largeurTexte(polices.texte, aide, 12);
        Dessin::texteGauche(cible, polices.texte, aide,
                            12, {zone.position.x + zone.size.x - largeur - 28.f, zone.position.y + 30.f},
                            Theme::texteDesactive);
    }
}

void Visualiseur::dessinerLegende(sf::RenderTarget& cible) const
{
    const std::pair<const char*, sf::Color> entrees[] = {
        {"legende.actif", Theme::actif},
        {"legende.compare", Theme::compare},
        {"legende.trouve", Theme::trouve},
        {"legende.supprime", Theme::supprime},
    };

    float x = zone.position.x + 28.f;
    const float y = zone.position.y + zone.size.y - 28.f;

    for (const auto& [cle, couleur] : entrees)
    {
        Dessin::lueurCercle(cible, {x + 5.f, y}, 4.f, couleur, 0.8f, 6.f);
        Dessin::cercle(cible, {x + 5.f, y}, 4.f, couleur);

        const sf::String texte = traduction.texte(cle);
        Dessin::texteGauche(cible, polices.texte, texte, 12, {x + 16.f, y}, Theme::texteSecondaire);
        x += 16.f + Dessin::largeurTexte(polices.texte, texte, 12) + 24.f;
    }
}

void Visualiseur::dessinerMessageVide(sf::RenderTarget& cible) const
{
    const sf::Vector2f centre = zone.position + zone.size / 2.f;
    const float pulse = pulsation();

    // A softly pulsing ring above the message
    if (!Theme::estClair())
        Dessin::cercle(cible, centre - sf::Vector2f(0.f, 56.f), 26.f + pulse * 3.f, sf::Color::Transparent,
                   Dessin::avecAlpha(Theme::cyan, 0.25f + 0.2f * pulse), 2.f);
    if (!Theme::estClair())
        Dessin::cercle(cible, centre - sf::Vector2f(0.f, 56.f), 14.f, sf::Color::Transparent,
                   Dessin::avecAlpha(Theme::cyan, 0.5f), 2.f);

    const sf::String contenu = Dessin::couperLignes(
        polices.texte, traduction.texte("canvas.vide"), 16, std::min(520.f, zone.size.x - 100.f));

    sf::Text texte(polices.texte, contenu, 16);
    texte.setFillColor(Theme::texteSecondaire);
    const sf::FloatRect bornes = texte.getLocalBounds();
    texte.setOrigin({bornes.position.x + bornes.size.x / 2.f, bornes.position.y + bornes.size.y / 2.f});
    texte.setPosition({std::round(centre.x), std::round(centre.y + 10.f)});
    cible.draw(texte);
}

void Visualiseur::dessinerFantomes(sf::RenderTarget& cible) const
{
    for (const auto& fantome : fantomes)
    {
        const ElementAnime& e = fantome.element;
        const float echelle = 1.f - fantome.progression * 0.5f;
        const float alpha = 1.f - fantome.progression;

        if (e.cercle)
            noeud(cible, e.position, e.taille.x, echelle, alpha, EtatVisuel::Supprime, e.texte, 14, CLE_FANTOME);
        else
            boite(cible, e.position, e.taille, echelle, alpha, EtatVisuel::Supprime, e.texte, 16, CLE_FANTOME);
    }
}

// ==========================================
// ELEMENT SHAPES
// ==========================================

void Visualiseur::boite(sf::RenderTarget& cible, sf::Vector2f position, sf::Vector2f taille, float echelle,
                        float alpha, EtatVisuel etat, const std::string& texte, unsigned int taillePolicex,
                        int cle, bool vide) const
{
    const sf::Vector2f centre = position + taille / 2.f;
    const bool souleve = cle != CLE_FANTOME && estGlisse(cle);
    const sf::Vector2f reduite = taille * std::max(0.01f, souleve ? echelle * 1.05f : echelle);
    const sf::FloatRect rect(centre - reduite / 2.f, reduite);
    const sf::Color couleur = couleurEtat(etat);

    if (cle != CLE_FANTOME)
        zones.push_back({cle, false, rect, centre, 0.f});

    if (vide)
    {
        Dessin::rectArrondi(cible, rect, 8.f, Dessin::avecAlpha(Theme::fondBas, 0.5f * alpha),
                            Dessin::avecAlpha(Theme::texteDesactive, alpha), 1.5f);
        return;
    }

    if (souleve)
        Dessin::rectArrondi(cible, sf::FloatRect(rect.position + sf::Vector2f(5.f, 8.f), rect.size), 8.f,
                            sf::Color(0, 0, 0, Theme::estClair() ? 32 : 110));

    if (etat != EtatVisuel::Normal && etat != EtatVisuel::Attenue)
        Dessin::lueurRect(cible, rect, 8.f, couleur, (0.7f + 0.3f * pulsation()) * alpha, 14.f);

    sf::Color haut = Theme::elementHaut;
    sf::Color bas = Theme::elementBas;

    if (etat == EtatVisuel::Attenue)
    {
        haut = Dessin::melanger(Theme::fondHaut, Theme::attenue, 0.35f);
        bas = Theme::fondBas;
    }
    else if (etat != EtatVisuel::Normal)
    {
        haut = Dessin::melanger(haut, couleur, 0.42f);
        bas = Dessin::melanger(bas, couleur, 0.16f);

        if (Theme::estClair())
            haut = bas = Dessin::melanger(Theme::elementBas, couleur, 0.24f);
    }

    Dessin::rectDegrade(cible, rect, 8.f, Dessin::avecAlpha(haut, alpha), Dessin::avecAlpha(bas, alpha),
                        Dessin::avecAlpha(couleur, alpha), 2.f);

    if (!texte.empty())
    {
        const sf::Color couleurTexte = etat == EtatVisuel::Attenue ? Theme::texteDesactive : Theme::texte;
        Dessin::texteCentre(cible, polices.texte, Dessin::depuisUtf8(texte), taillePolicex, centre,
                            Dessin::avecAlpha(couleurTexte, alpha));
    }

    if (cle != CLE_FANTOME)
    {
        if (selection && *selection == cle)
        {
            const sf::FloatRect anneau({rect.position.x - 5.f, rect.position.y - 5.f},
                                       {rect.size.x + 10.f, rect.size.y + 10.f});
            Dessin::rectArrondi(cible, anneau, 12.f, sf::Color::Transparent,
                                Dessin::avecAlpha(Theme::violet, 0.7f + 0.3f * pulsation()), 2.f);
        }
        else if (survol && *survol == cle)
        {
            const sf::FloatRect anneau({rect.position.x - 3.f, rect.position.y - 3.f},
                                       {rect.size.x + 6.f, rect.size.y + 6.f});
            Dessin::rectArrondi(cible, anneau, 11.f, sf::Color::Transparent,
                                Dessin::avecAlpha(Theme::cyan, 0.55f), 1.5f);
        }
    }
}

void Visualiseur::noeud(sf::RenderTarget& cible, sf::Vector2f centre, float rayon, float echelle, float alpha,
                        EtatVisuel etat, const std::string& texte, unsigned int taillePolicex, int cle) const
{
    const float r = rayon * std::max(0.01f, echelle);
    const sf::Color couleur = couleurEtat(etat);

    if (cle != CLE_FANTOME)
        zones.push_back({cle, true, {}, centre, rayon});

    if (etat != EtatVisuel::Normal && etat != EtatVisuel::Attenue)
        Dessin::lueurCercle(cible, centre, r, couleur, (0.7f + 0.3f * pulsation()) * alpha, 16.f);

    sf::Color remplissage = Theme::elementBas;

    if (etat == EtatVisuel::Attenue)
        remplissage = Dessin::melanger(Theme::fondHaut, Theme::attenue, 0.35f);
    else if (etat != EtatVisuel::Normal)
        remplissage = Dessin::melanger(Theme::elementHaut, couleur, Theme::estClair() ? 0.24f : 0.4f);
    else
        remplissage = Dessin::melanger(Theme::elementBas, Theme::elementHaut, 0.6f);

    Dessin::cercle(cible, centre, r, Dessin::avecAlpha(remplissage, alpha),
                   Dessin::avecAlpha(couleur, alpha), 2.f);

    // Soft highlight on the upper half
    if (!Theme::estClair())
        Dessin::cercle(cible, centre - sf::Vector2f(0.f, r * 0.35f), r * 0.55f,
                   Dessin::avecAlpha(sf::Color(255, 255, 255, 18), alpha));

    if (!texte.empty())
    {
        const sf::Color couleurTexte = etat == EtatVisuel::Attenue ? Theme::texteDesactive : Theme::texte;
        Dessin::texteCentre(cible, polices.texte, Dessin::depuisUtf8(texte), taillePolicex, centre,
                            Dessin::avecAlpha(couleurTexte, alpha));
    }

    if (cle != CLE_FANTOME)
    {
        if (selection && *selection == cle)
        {
            Dessin::cercle(cible, centre, r + 6.f, sf::Color::Transparent,
                           Dessin::avecAlpha(Theme::violet, 0.7f + 0.3f * pulsation()), 2.f);
        }
        else if (survol && *survol == cle)
        {
            Dessin::cercle(cible, centre, r + 4.f, sf::Color::Transparent,
                           Dessin::avecAlpha(Theme::cyan, 0.55f), 1.5f);
        }
    }
}

void Visualiseur::badgesLineaires(sf::RenderTarget& cible, const std::vector<sf::FloatRect>& rects,
                                  bool dessus) const
{
    for (const auto& [indice, texte] : surbrillance.etiquettes)
    {
        if (indice < 0 || indice >= static_cast<int>(rects.size()))
            continue;

        const sf::FloatRect& r = rects[indice];
        const sf::Vector2f centre(r.position.x + r.size.x / 2.f,
                                  dessus ? r.position.y - 17.f : r.position.y + r.size.y + 17.f);
        Dessin::badge(cible, polices.texte, texte, centre, Theme::violet);
    }
}

// ==========================================
// ARRAY
// ==========================================

void Visualiseur::dessinerTableau(sf::RenderTarget& cible)
{
    const auto& valeurs = affiche.valeurs;
    const int n = static_cast<int>(valeurs.size());
    const Disposition d = disposerEnLignes(n, zoneDessin(), 66.f, 28.f, 1.f, 10.f, lecon ? 118.f : 66.f,
                                           lecon ? 80.f : 28.f, lecon);
    emplacements = d.rects;

    std::vector<sf::FloatRect> rects;

    for (int i = 0; i < n; i++)
    {
        const ElementAnime& e = animer(i, d.rects[emplacementDe(i)].position);
        rects.push_back({e.position, d.rects[i].size});
    }

    if (tension > 0.f)
    {
        // One thread runs through the whole array; the dragged element pulls on it.
        const std::vector<int> ordre = ordreAffichage(n);

        for (int k = 0; k + 1 < n; k++)
        {
            const sf::FloatRect& a = rects[ordre[k]];
            const sf::FloatRect& b = rects[ordre[k + 1]];
            const bool memeLigne = std::abs(a.position.y - b.position.y) < 2.f;

            if (memeLigne || estElastique(ordre[k]) || estElastique(ordre[k + 1]))
            {
                lienElastique(cible, {a.position.x + a.size.x, a.position.y + a.size.y / 2.f},
                              {b.position.x, b.position.y + b.size.y / 2.f}, false, tension);
            }
        }
    }

    if (glisse)
        Dessin::rectArrondi(cible, d.rects[glisse->destination], 8.f, sf::Color::Transparent,
                            Dessin::avecAlpha(Theme::cyan, 0.45f), 1.f);

    // Empty slots at the back, the dragged element on top.
    std::vector<int> ordreDessin;
    for (int i = 0; i < n; i++)
    {
        if (valeurs[i] == CASE_VIDE)
            ordreDessin.push_back(i);
    }
    for (int i = 0; i < n; i++)
    {
        if (valeurs[i] != CASE_VIDE && !estGlisse(i))
            ordreDessin.push_back(i);
    }
    if (glisse)
        ordreDessin.push_back(glisse->cle);

    for (int i : ordreDessin)
    {
        ElementAnime& e = animes[i];
        const bool vide = valeurs[i] == CASE_VIDE;
        const std::string texte = vide ? "" : std::to_string(valeurs[i]);

        e.cercle = false;
        e.taille = d.rects[i].size;
        e.texte = texte;
        e.etat = estGlisse(i) ? EtatVisuel::Actif : surbrillance.etat(i);

        boite(cible, e.position, d.rects[i].size, apparitionEchelle(e.apparition), 1.f,
              e.etat, texte, taillePolice(d.taille * 0.34f, 11, 22), i, vide);
    }

    for (int i = 0; i < n; i++)
    {
        Dessin::texteCentre(cible, polices.texte, std::to_string(i), taillePolice(d.taille * 0.2f, 10, 13),
                            {d.rects[i].position.x + d.rects[i].size.x / 2.f,
                             d.rects[i].position.y + d.rects[i].size.y + 14.f},
                            Theme::texteSecondaire);
    }

    badgesLineaires(cible, rects, true);

    for (int i = 0; i < n; i++)
        pointeurs(cible, i, {rects[i].position.x + rects[i].size.x / 2.f, rects[i].position.y - 6.f});
}

// ==========================================
// LINKED LIST
// ==========================================

void Visualiseur::dessinerListe(sf::RenderTarget& cible)
{
    const auto& valeurs = affiche.valeurs;
    const int n = static_cast<int>(valeurs.size());

    // One extra slot for the NULL terminator.
    const Disposition d = disposerEnLignes(n + 1, zoneDessin(), 52.f, 30.f, 1.75f, 40.f, 84.f, 40.f, true);
    emplacements.assign(d.rects.begin(), d.rects.begin() + n);
    const std::vector<int> ordre = ordreAffichage(n);
    const float h = d.taille;
    const float largeurValeur = h * 1.05f;
    const unsigned int taille = taillePolice(h * 0.36f, 11, 19);

    std::vector<sf::FloatRect> rects;

    for (int i = 0; i <= n; i++)
    {
        if (i == n)
        {
            rects.push_back(d.rects[i]);
            continue;
        }

        ElementAnime& e = animer(i, d.rects[emplacementDe(i)].position);
        e.cercle = false;
        e.taille = d.rects[i].size;
        e.texte = std::to_string(valeurs[i]);
        e.etat = estGlisse(i) ? EtatVisuel::Actif : surbrillance.etat(i);
        rects.push_back({e.position, d.rects[i].size});
    }

    if (glisse)
        Dessin::rectArrondi(cible, d.rects[glisse->destination], 8.f, sf::Color::Transparent,
                            Dessin::avecAlpha(Theme::cyan, 0.45f), 1.f);

    // Arrows first, nodes on top
    for (int k = 0; k < n; k++)
    {
        const int i = ordre[k];
        const int j = k + 1 < n ? ordre[k + 1] : n;
        const sf::FloatRect& r = rects[i];
        const sf::FloatRect& suivant = rects[j];
        const sf::Vector2f pointeur(r.position.x + largeurValeur + (r.size.x - largeurValeur) / 2.f,
                                    r.position.y + h / 2.f);
        const float centreSuivantY = suivant.position.y + h / 2.f;

        if (estElastique(i) || estElastique(j))
        {
            lienElastique(cible, pointeur, {suivant.position.x - 4.f, centreSuivantY}, true, 1.f);
        }
        else if (std::abs(suivant.position.y - r.position.y) < h * 0.6f)
        {
            Dessin::fleche(cible, pointeur, {suivant.position.x - 3.f, centreSuivantY}, 2.f, Theme::lien);
        }
        else
        {
            const float milieuY = r.position.y + h + (suivant.position.y - r.position.y - h) / 2.f;
            const float xEntree = suivant.position.x - 20.f;

            Dessin::ligne(cible, pointeur, {pointeur.x, milieuY}, 2.f, Theme::lien);
            Dessin::ligne(cible, {pointeur.x, milieuY}, {xEntree, milieuY}, 2.f, Theme::lien);
            Dessin::ligne(cible, {xEntree, milieuY}, {xEntree, centreSuivantY}, 2.f, Theme::lien);
            Dessin::fleche(cible, {xEntree - 1.f, centreSuivantY}, {suivant.position.x - 3.f, centreSuivantY},
                           2.f, Theme::lien);
        }
    }

    std::vector<int> ordreDessin;
    for (int i = 0; i < n; i++)
    {
        if (!estGlisse(i))
            ordreDessin.push_back(i);
    }
    if (glisse)
        ordreDessin.push_back(glisse->cle);

    for (int i : ordreDessin)
    {
        const sf::FloatRect& r = rects[i];
        ElementAnime& e = animes[i];
        const EtatVisuel etat = e.etat;
        const float echelle = apparitionEchelle(e.apparition);

        boite(cible, r.position, r.size, echelle, 1.f, etat, "", taille, i);

        const sf::Vector2f centreValeur(r.position.x + largeurValeur / 2.f, r.position.y + h / 2.f);
        const sf::Color couleurTexte = etat == EtatVisuel::Attenue ? Theme::texteDesactive : Theme::texte;
        Dessin::texteCentre(cible, polices.texte, std::to_string(valeurs[i]), taille, centreValeur, couleurTexte);

        Dessin::ligne(cible, {r.position.x + largeurValeur, r.position.y + 6.f},
                      {r.position.x + largeurValeur, r.position.y + h - 6.f}, 1.5f,
                      Dessin::avecAlpha(Theme::elementBordure, 0.8f));

        const sf::Vector2f pointeur(r.position.x + largeurValeur + (r.size.x - largeurValeur) / 2.f,
                                    r.position.y + h / 2.f);
        Dessin::cercle(cible, pointeur, 4.f, Theme::cyan);

        if (i == ordre[0])
        {
            const sf::Vector2f haut(r.position.x + largeurValeur / 2.f, r.position.y);
            Dessin::texteCentre(cible, polices.texte, traduction.texte("etiquette.tete"), 12,
                                {haut.x, haut.y - 36.f}, Theme::cyan);
            Dessin::fleche(cible, {haut.x, haut.y - 26.f}, {haut.x, haut.y - 4.f}, 2.f, Theme::cyan, 8.f);
        }
    }

    const sf::FloatRect& rectNull = rects[n];
    Dessin::texteCentre(cible, polices.texte, "NULL", taille,
                        {rectNull.position.x + h * 0.6f, rectNull.position.y + h / 2.f}, Theme::texteDesactive);

    std::vector<sf::FloatRect> rectsNoeuds(rects.begin(), rects.begin() + n);
    badgesLineaires(cible, rectsNoeuds, false);
}

// ==========================================
// STACK
// ==========================================

void Visualiseur::dessinerPile(sf::RenderTarget& cible)
{
    const auto& valeurs = affiche.valeurs;
    const int n = static_cast<int>(valeurs.size());
    const sf::FloatRect z = zoneDessin();

    const float largeur = 190.f;
    const float h = std::clamp((z.size.y - 30.f) / static_cast<float>(n), 16.f, 50.f);
    const float x = z.position.x + (z.size.x - largeur) / 2.f;
    const float bas = z.position.y + z.size.y - 8.f;
    const float hauteurConteneur = std::max(n * h, 4.f * 50.f) + 18.f;
    const unsigned int taille = taillePolice(h * 0.42f, 11, 20);

    // Open container
    const sf::Color conteneur = Dessin::avecAlpha(Theme::cyan, 0.65f);
    Dessin::ligneLueur(cible, {x - 12.f, bas - hauteurConteneur}, {x - 12.f, bas + 8.f}, 3.f, conteneur, 0.6f);
    Dessin::ligneLueur(cible, {x + largeur + 12.f, bas - hauteurConteneur}, {x + largeur + 12.f, bas + 8.f}, 3.f, conteneur, 0.6f);
    Dessin::ligneLueur(cible, {x - 13.5f, bas + 8.f}, {x + largeur + 13.5f, bas + 8.f}, 3.f, conteneur, 0.6f);

    std::vector<sf::FloatRect> slots;
    std::vector<sf::FloatRect> rects;

    for (int i = 0; i < n; i++)
    {
        const sf::Vector2f cibleP(x, bas - (i + 1) * h + 1.f);
        const sf::Vector2f taillePos(largeur, h - 3.f);
        slots.push_back({cibleP, taillePos});
        ElementAnime& e = animer(i, cibleP);

        e.cercle = false;
        e.taille = taillePos;
        e.texte = std::to_string(valeurs[i]);
        e.etat = surbrillance.etat(i);

        rects.push_back({e.position, taillePos});

        if (!estGlisse(i))
            boite(cible, e.position, taillePos, apparitionEchelle(e.apparition), 1.f, e.etat, e.texte, taille, i);
    }

    emplacements = slots;

    if (glisse)
    {
        const int i = glisse->cle;
        attache(cible, slots[i], rects[i].position + rects[i].size / 2.f);
        boite(cible, rects[i].position, rects[i].size, 1.f, 1.f,
              glisse->sorti ? EtatVisuel::Supprime : EtatVisuel::Actif, animes[i].texte, taille, i);
    }

    const float yHaut = bas - n * h + h / 2.f;
    const float xFleche = x + largeur + 22.f;
    Dessin::fleche(cible, {xFleche + 48.f, yHaut}, {xFleche, yHaut}, 2.f, Theme::cyan, 9.f);
    Dessin::texteGauche(cible, polices.texte, traduction.texte("etiquette.sommet"), 13,
                        {xFleche + 56.f, yHaut}, Theme::cyan);

    for (const auto& [indice, texte] : surbrillance.etiquettes)
    {
        if (indice < 0 || indice >= n)
            continue;

        Dessin::badge(cible, polices.texte, texte,
                      {rects[indice].position.x - 36.f, rects[indice].position.y + rects[indice].size.y / 2.f},
                      Theme::violet);
    }
}

// ==========================================
// QUEUE
// ==========================================

void Visualiseur::dessinerFile(sf::RenderTarget& cible)
{
    const auto& valeurs = affiche.valeurs;
    const int n = static_cast<int>(valeurs.size());
    const Disposition d = disposerEnLignes(n, zoneDessin(), 62.f, 28.f, 1.f, 10.f, 80.f, 34.f);
    emplacements = d.rects;

    std::vector<sf::FloatRect> rects;

    for (int i = 0; i < n; i++)
    {
        ElementAnime& e = animer(i, d.rects[i].position);
        e.cercle = false;
        e.taille = d.rects[i].size;
        e.texte = std::to_string(valeurs[i]);
        e.etat = surbrillance.etat(i);

        rects.push_back({e.position, d.rects[i].size});

        if (!estGlisse(i))
            boite(cible, e.position, d.rects[i].size, apparitionEchelle(e.apparition), 1.f, e.etat, e.texte,
                  taillePolice(d.taille * 0.34f, 11, 22), i);
    }

    const sf::FloatRect& premier = d.rects.front();
    const sf::FloatRect& dernier = d.rects.back();

    Dessin::texteCentre(cible, polices.texte, traduction.texte("etiquette.debut"), 12,
                        {premier.position.x + premier.size.x / 2.f, premier.position.y + premier.size.y + 36.f},
                        Theme::cyan);
    Dessin::fleche(cible, {premier.position.x + premier.size.x / 2.f, premier.position.y + premier.size.y + 24.f},
                   {premier.position.x + premier.size.x / 2.f, premier.position.y + premier.size.y + 4.f},
                   2.f, Theme::cyan, 8.f);

    Dessin::texteCentre(cible, polices.texte, traduction.texte("etiquette.fin"), 12,
                        {dernier.position.x + dernier.size.x / 2.f, dernier.position.y + dernier.size.y + 36.f},
                        Theme::ambre);
    Dessin::fleche(cible, {dernier.position.x + dernier.size.x / 2.f, dernier.position.y + dernier.size.y + 24.f},
                   {dernier.position.x + dernier.size.x / 2.f, dernier.position.y + dernier.size.y + 4.f},
                   2.f, Theme::ambre, 8.f);

    if (glisse)
    {
        const int i = glisse->cle;
        attache(cible, d.rects[i], rects[i].position + rects[i].size / 2.f);
        boite(cible, rects[i].position, rects[i].size, 1.f, 1.f,
              glisse->sorti ? EtatVisuel::Supprime : EtatVisuel::Actif, animes[i].texte,
              taillePolice(d.taille * 0.34f, 11, 22), i);
    }

    badgesLineaires(cible, rects, true);
}

// ==========================================
// BINARY SEARCH TREE
// ==========================================

void Visualiseur::dessinerArbre(sf::RenderTarget& cible)
{
    struct Placement
    {
        int indice;
        int rang;
        int profondeur;
    };

    std::vector<Placement> placements;
    int profondeurMax = 0;

    // In-order rank gives the x position, depth gives the y position:
    // nodes never overlap and the left < node < right rule is visible.
    // During a traced operation some nodes may not be linked: they keep the
    // place their value gives them, at the depth they had.
    std::function<void(int, int)> parcourir = [&](int indice, int profondeur)
    {
        if (indice < 0)
            return;

        placements.push_back({indice, 0, profondeur});
        profondeurMax = std::max(profondeurMax, profondeur);
        parcourir(affiche.noeuds[indice].gauche, profondeur + 1);
        parcourir(affiche.noeuds[indice].droite, profondeur + 1);
    };

    parcourir(affiche.racine, 0);

    for (int i = 0; i < static_cast<int>(affiche.noeuds.size()); i++)
    {
        if (affiche.noeuds[i].profondeur >= 0)
        {
            placements.push_back({i, 0, affiche.noeuds[i].profondeur});
            profondeurMax = std::max(profondeurMax, affiche.noeuds[i].profondeur);
        }
    }

    std::stable_sort(placements.begin(), placements.end(), [&](const Placement& a, const Placement& b)
    {
        const int va = affiche.noeuds[a.indice].valeur;
        const int vb = affiche.noeuds[b.indice].valeur;
        return va != vb ? va < vb : a.profondeur < b.profondeur;
    });

    for (std::size_t i = 0; i < placements.size(); i++)
        placements[i].rang = static_cast<int>(i);

    if (placements.empty())
        return;

    const sf::FloatRect z = zoneDessin();
    const int n = static_cast<int>(placements.size());
    const float espaceX = z.size.x / static_cast<float>(n);
    const float hauteurNiveau = std::min(96.f, (z.size.y - 64.f) / static_cast<float>(std::max(profondeurMax, 1)));
    const float rayon = std::clamp(std::min(espaceX * 0.42f, hauteurNiveau * 0.34f), 11.f, 25.f);
    const unsigned int taille = taillePolice(rayon * 0.72f, 9, 17);

    std::map<int, sf::Vector2f> positions;   // keyed by node index
    std::map<int, sf::Vector2f> cibles;

    for (const auto& p : placements)
    {
        cibles[p.indice] = {z.position.x + (p.rang + 0.5f) * espaceX,
                            z.position.y + 30.f + rayon + p.profondeur * hauteurNiveau};
    }

    if (glisse)
    {
        // The subtree is towed by the dragged node, less and less with depth.
        const int racineGlissee = affiche.indiceNoeud(glisse->cle);

        std::function<void(int, sf::Vector2f)> tirer = [&](int indice, sf::Vector2f decalage)
        {
            if (indice < 0)
                return;

            cibles[indice] += decalage;
            tirer(affiche.noeuds[indice].gauche, decalage * 0.5f);
            tirer(affiche.noeuds[indice].droite, decalage * 0.5f);
        };

        if (racineGlissee >= 0)
        {
            const sf::Vector2f decalage = glisse->souris - glisse->prise - cibles[racineGlissee];
            tirer(affiche.noeuds[racineGlissee].gauche, decalage * 0.5f);
            tirer(affiche.noeuds[racineGlissee].droite, decalage * 0.5f);
        }
    }

    for (const auto& p : placements)
    {
        const int valeur = affiche.noeuds[p.indice].valeur;
        const int cle = affiche.noeuds[p.indice].cle;
        const sf::Vector2f cibleP = cibles[p.indice];
        ElementAnime& e = animer(cle, cibleP);

        e.cercle = true;
        e.taille = {rayon, rayon};
        e.texte = std::to_string(valeur);
        e.etat = estGlisse(cle) ? EtatVisuel::Actif : surbrillance.etat(cle);
        positions[p.indice] = e.position;
    }

    for (const auto& p : placements)
    {
        const NoeudVue& parent = affiche.noeuds[p.indice];

        for (int enfant : {parent.gauche, parent.droite})
        {
            if (enfant < 0)
                continue;

            const EtatVisuel etatParent = surbrillance.etat(parent.cle);
            const EtatVisuel etatEnfant = surbrillance.etat(affiche.noeuds[enfant].cle);
            const bool surligne = etatParent != EtatVisuel::Normal && etatEnfant != EtatVisuel::Normal &&
                                  etatParent != EtatVisuel::Attenue && etatEnfant != EtatVisuel::Attenue;

            const sf::Vector2f delta = positions[enfant] - positions[p.indice];
            const float epaisseur = std::clamp(4.f - std::hypot(delta.x, delta.y) / 110.f, 1.2f, 3.4f);

            if (estElastique(parent.cle) || estElastique(affiche.noeuds[enfant].cle))
                Dessin::ligne(cible, positions[p.indice], positions[enfant], epaisseur, Theme::cyan);
            else if (surligne)
                Dessin::ligneLueur(cible, positions[p.indice], positions[enfant], 2.5f, couleurEtat(etatEnfant), 0.8f);
            else
                Dessin::ligne(cible, positions[p.indice], positions[enfant], 2.f, Theme::lien);
        }
    }

    for (const auto& p : placements)
    {
        const int cle = affiche.noeuds[p.indice].cle;
        ElementAnime& e = animes[cle];

        if (affiche.noeuds[p.indice].profondeur >= 0)
        {
            Dessin::cercle(cible, positions[p.indice], rayon + 7.f, sf::Color::Transparent,
                           Dessin::avecAlpha(Theme::ambre, 0.8f), 1.5f);
            Dessin::texteCentre(cible, polices.texte, traduction.texte("etiquette.detache"), 11,
                                {positions[p.indice].x, positions[p.indice].y + rayon + 17.f}, Theme::ambre);
        }

        noeud(cible, positions[p.indice], rayon, apparitionEchelle(e.apparition), 1.f,
              e.etat, e.texte, taille, cle);
        pointeurs(cible, cle, {positions[p.indice].x - rayon - 5.f, positions[p.indice].y + 4.f}, -1.f);

        auto it = surbrillance.etiquettes.find(cle);
        if (it != surbrillance.etiquettes.end())
        {
            Dessin::badge(cible, polices.texte, it->second,
                          {positions[p.indice].x + rayon + 14.f, positions[p.indice].y - rayon * 0.8f}, Theme::violet);
        }
    }

    if (affiche.racine < 0)
        return;

    const sf::Vector2f racine = positions[affiche.racine];
    Dessin::texteCentre(cible, polices.texte, traduction.texte("etiquette.racine"), 12,
                        {racine.x, racine.y - rayon - 16.f}, Theme::texteSecondaire);
}

// ==========================================
// GRAPH
// ==========================================

void Visualiseur::dessinerGraphe(sf::RenderTarget& cible)
{
    std::map<int, sf::Vector2f> positions;
    const sf::Vector2f echelle = echelleGraphe();

    for (const auto& sommet : affiche.sommets)
    {
        const sf::Vector2f local = limiterAuCanvas({sommet.x, sommet.y});
        const sf::Vector2f cibleP = zone.position + sf::Vector2f(local.x * echelle.x, local.y * echelle.y);
        const bool lisser = !(sommetEnDeplacement && *sommetEnDeplacement == sommet.id);
        ElementAnime& e = animer(sommet.id, cibleP, lisser);

        e.cercle = true;
        e.taille = {RAYON_SOMMET, RAYON_SOMMET};
        e.texte = std::to_string(sommet.id);
        e.etat = surbrillance.etat(sommet.id);
        positions[sommet.id] = e.position;
    }

    auto existe = [&](int id) { return positions.count(id) > 0; };

    for (const auto& arete : affiche.aretes)
    {
        if (!existe(arete.source) || !existe(arete.destination))
            continue;

        const sf::Vector2f a = positions[arete.source];
        const sf::Vector2f b = positions[arete.destination];
        const sf::Vector2f delta = b - a;
        const float longueur = std::hypot(delta.x, delta.y);

        if (longueur < 2.f * RAYON_SOMMET)
            continue;

        const sf::Vector2f direction = delta / longueur;
        const sf::Vector2f normale(-direction.y, direction.x);

        // Two opposite edges are drawn side by side instead of on top of each other.
        bool doubleSens = false;
        for (const auto& autre : affiche.aretes)
        {
            if (autre.source == arete.destination && autre.destination == arete.source)
                doubleSens = true;
        }

        const sf::Vector2f decalage = doubleSens ? normale * 8.f : sf::Vector2f();
        const sf::Vector2f debut = a + direction * RAYON_SOMMET + decalage;
        const sf::Vector2f fin = b - direction * (RAYON_SOMMET + 3.f) + decalage;

        segments.push_back({arete.source, arete.destination, debut, fin});

        const bool surligne = surbrillance.aretes.count({arete.source, arete.destination}) > 0;
        const bool tiree = sommetEnDeplacement &&
                           (*sommetEnDeplacement == arete.source || *sommetEnDeplacement == arete.destination);
        const sf::Color couleur = surligne ? Theme::trouve : (tiree ? Theme::cyan : Theme::lien);

        if (surligne)
        {
            Dessin::ligneLueur(cible, debut, fin - direction * 10.f, 2.5f, couleur, 0.9f);
            Dessin::fleche(cible, fin - direction * 14.f, fin, 2.5f, couleur, 13.f);
        }
        else
        {
            Dessin::fleche(cible, debut, fin, 2.f, couleur, 11.f);
        }

        const sf::Vector2f milieu = (debut + fin) / 2.f + normale * (doubleSens ? 15.f : 13.f);
        const sf::String poids = std::to_string(arete.poids);
        const float largeurPoids = Dessin::largeurTexte(polices.texte, poids, 12) + 10.f;

        Dessin::rectArrondi(cible, sf::FloatRect({milieu.x - largeurPoids / 2.f, milieu.y - 9.f}, {largeurPoids, 18.f}),
                            9.f, Dessin::avecAlpha(Theme::fondBas, 0.92f));
        Dessin::texteCentre(cible, polices.texte, poids, 12, milieu, surligne ? Theme::trouve : Theme::ambre);
    }

    if (apercuSource && existe(*apercuSource))
    {
        const sf::Vector2f a = positions[*apercuSource];
        Dessin::ligneLueur(cible, a, apercuSouris, 2.f, Theme::violet, 0.7f);
        Dessin::cercle(cible, apercuSouris, 5.f, Theme::violet);
    }

    for (const auto& sommet : affiche.sommets)
    {
        ElementAnime& e = animes[sommet.id];
        noeud(cible, positions[sommet.id], RAYON_SOMMET, apparitionEchelle(e.apparition), 1.f,
              surbrillance.etat(sommet.id), std::to_string(sommet.id), 16, sommet.id);
        pointeurs(cible, sommet.id, {positions[sommet.id].x, positions[sommet.id].y - RAYON_SOMMET - 5.f});

        auto it = surbrillance.etiquettes.find(sommet.id);
        if (it != surbrillance.etiquettes.end())
        {
            Dessin::badge(cible, polices.texte, it->second,
                          {positions[sommet.id].x, positions[sommet.id].y + RAYON_SOMMET + 15.f}, Theme::violet);
        }
    }
}

// ==========================================
// TRACED OPERATIONS
// ==========================================

void Visualiseur::pointeurs(sf::RenderTarget& cible, int cle, sf::Vector2f bas, float alignement) const
{
    auto it = surbrillance.pointeurs.find(cle);

    if (it == surbrillance.pointeurs.end())
        return;

    float y = bas.y - 9.f;

    for (const std::string& nom : it->second)
    {
        const float largeur = Dessin::largeurTexte(polices.code, nom, 12) + 14.f;
        const float x = bas.x + alignement * largeur / 2.f;
        const sf::FloatRect rect({x - largeur / 2.f, y - 9.f}, {largeur, 18.f});

        Dessin::rectArrondi(cible, rect, 4.f, Theme::cyan);
        Dessin::texteCentre(cible, polices.code, nom, 12, {x, y}, Theme::fondBas);
        y -= 20.f;
    }
}

// Nodes keep their place while the links change, so that a link being turned
// or bypassed is seen for what it is. The order is only tidied up at the end.
void Visualiseur::dessinerChaine(sf::RenderTarget& cible)
{
    const int places = std::max(1, affiche.places);
    const Disposition d = disposerEnLignes(places, zoneDessin(), 50.f, 28.f, 1.7f, 44.f, 200.f, 74.f, true);
    const float h = d.taille;
    const float largeurValeur = h * 1.05f;
    const float pas = h * 1.7f + 44.f;
    const unsigned int taille = taillePolice(h * 0.36f, 11, 19);
    emplacements = d.rects;

    std::map<int, sf::FloatRect> rects;
    std::map<int, const NoeudListeVue*> noeuds;

    for (const NoeudListeVue& n : affiche.chaine)
    {
        const int place = std::clamp(static_cast<int>(n.place), 0, places - 1);
        sf::FloatRect rect = d.rects[place];

        if (n.nouveau)
        {
            // Under the row, below the gap where the node will go.
            rect.position.x += n.place > static_cast<float>(places) - 0.5f ? pas / 2.f : -pas / 2.f;
            rect.position.x = std::clamp(rect.position.x, zone.position.x + 16.f,
                                         zone.position.x + zone.size.x - rect.size.x - 16.f);
            rect.position.y += h + 52.f;

            if (affiche.places == 0)
                rect.position = d.rects[0].position;
        }

        ElementAnime& e = animer(n.cle, rect.position);
        e.cercle = false;
        e.taille = rect.size;
        e.texte = std::to_string(n.valeur);
        e.etat = surbrillance.etat(n.cle);
        rects[n.cle] = {e.position, rect.size};
        noeuds[n.cle] = &n;
    }

    // A node is linked when the head or another node points to it.
    std::map<int, bool> relies;
    relies[affiche.tete] = true;
    for (const NoeudListeVue& n : affiche.chaine)
        relies[n.suivant] = true;

    for (const NoeudListeVue& n : affiche.chaine)
    {
        const sf::FloatRect& r = rects[n.cle];
        const EtatVisuel etat = surbrillance.etat(n.cle);

        if (!relies[n.cle])
        {
            const sf::FloatRect cadre(r.position - sf::Vector2f(6.f, 6.f), r.size + sf::Vector2f(12.f, 12.f));
            Dessin::rectArrondi(cible, cadre, 10.f, sf::Color::Transparent, Dessin::avecAlpha(Theme::ambre, 0.8f), 1.5f);
            Dessin::texteCentre(cible, polices.texte, traduction.texte("etiquette.detache"), 11,
                                {r.position.x + 24.f, r.position.y + r.size.y + 18.f}, Theme::ambre);
        }

        boite(cible, r.position, r.size, apparitionEchelle(animes[n.cle].apparition), 1.f, etat, "", taille, n.cle);
        Dessin::texteCentre(cible, polices.texte, std::to_string(n.valeur), taille,
                            {r.position.x + largeurValeur / 2.f, r.position.y + h / 2.f},
                            etat == EtatVisuel::Attenue ? Theme::texteDesactive : Theme::texte);
        Dessin::ligne(cible, {r.position.x + largeurValeur, r.position.y + 6.f},
                      {r.position.x + largeurValeur, r.position.y + h - 6.f}, 1.5f,
                      Dessin::avecAlpha(Theme::elementBordure, 0.8f));
        pointeurs(cible, n.cle, {r.position.x + r.size.x / 2.f, r.position.y - (relies[n.cle] ? 6.f : 12.f)});
    }

    // Arrows last: they are the subject of these lessons.
    for (const NoeudListeVue& n : affiche.chaine)
    {
        const sf::FloatRect& r = rects[n.cle];
        const sf::Vector2f depart(r.position.x + largeurValeur + (r.size.x - largeurValeur) / 2.f, r.position.y + h / 2.f);
        const sf::Color couleur = surbrillance.etat(n.cle) == EtatVisuel::Actif ? Theme::cyan : Theme::lien;
        Dessin::cercle(cible, depart, 4.f, Theme::cyan);

        auto it = rects.find(n.suivant);

        if (it == rects.end())
        {
            // nullptr: a short line ending on a bar
            const sf::Vector2f fin(r.position.x + r.size.x + 14.f, depart.y);
            Dessin::ligne(cible, depart, fin, 2.f, couleur);
            Dessin::ligne(cible, {fin.x, fin.y - 9.f}, {fin.x, fin.y + 9.f}, 2.5f, couleur);
            continue;
        }

        const sf::FloatRect& s = it->second;
        const bool memeHauteur = std::abs(s.position.y - r.position.y) < 6.f;
        const float ecart = s.position.x - (r.position.x + r.size.x);

        if (memeHauteur && ecart > 0.f && ecart < 70.f)
        {
            Dessin::fleche(cible, depart, {s.position.x - 3.f, depart.y}, 2.f, couleur);
        }
        else if (memeHauteur)
        {
            // Backwards, or over other nodes: go round underneath.
            const float creux = 34.f + std::min(40.f, std::abs(s.position.x - r.position.x) * 0.08f);
            const sf::Vector2f arrivee(s.position.x + s.size.x * 0.4f, s.position.y + h + 4.f);
            Dessin::courbe(cible, depart, depart + sf::Vector2f(0.f, h / 2.f + creux),
                           arrivee + sf::Vector2f(0.f, creux), arrivee, 2.f, couleur, true);
        }
        else if (s.position.y > r.position.y)
        {
            const sf::Vector2f arrivee(s.position.x + s.size.x * 0.4f, s.position.y - 4.f);
            Dessin::courbe(cible, depart, depart + sf::Vector2f(0.f, 46.f), arrivee - sf::Vector2f(0.f, 34.f), arrivee,
                           2.f, couleur, true);
        }
        else
        {
            const sf::Vector2f arrivee(s.position.x + s.size.x * 0.4f, s.position.y + h + 4.f);
            Dessin::courbe(cible, depart, depart + sf::Vector2f(46.f, 0.f), arrivee + sf::Vector2f(0.f, 40.f), arrivee,
                           2.f, couleur, true);
        }
    }
}