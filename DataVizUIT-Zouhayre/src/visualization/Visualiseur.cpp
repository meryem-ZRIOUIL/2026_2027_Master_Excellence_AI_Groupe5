#include "dataviz/visualization/Visualiseur.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <iomanip>
#include <locale>
#include <map>
#include <set>
#include <sstream>
#include <utility>
#include <vector>

namespace {
using Point = sf::Vector2f;
using Couleur = sf::Color;
using Lien = std::pair<int, int>;

constexpr float PI = 3.14159265f;
constexpr int SEGMENTS = 32;

// Palette bleu nuit, assortie à Application.cpp.
const Couleur FOND(9, 24, 43);
const Couleur ENCRE(247, 251, 255);
const Couleur SOMBRE(7, 17, 32);
const Couleur BLEU_CIEL(108, 190, 255);
const Couleur BLEU_MARINE(20, 65, 116);
const Couleur CYAN(92, 219, 255);
const Couleur BLEU_FONCE(18, 65, 104);
const Couleur LIGNE(151, 190, 225);
const Couleur VERT(83, 229, 188);
const Couleur ORANGE(255, 181, 80);
const Couleur CORAIL(255, 127, 111);

float longueur(Point v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

Point normaliser(Point v) {
    const float d = longueur(v);
    if (d < 0.0001f) return {0.f, 0.f};
    return v / d;
}

Couleur opacite(Couleur couleur, unsigned char alpha) {
    couleur.a = alpha;
    return couleur;
}

void centrer(sf::Text& texte, Point centre) {
    const auto limites = texte.getLocalBounds();
    texte.setOrigin(limites.position + limites.size / 2.f);
    texte.setPosition(centre);
}

void cercle(sf::RenderTarget& cible, Point centre, float rayon,
            Couleur fond, Couleur bord = sf::Color::Transparent,
            float epaisseur = 0.f) {
    sf::CircleShape forme(rayon, 64);
    forme.setOrigin({rayon, rayon});
    forme.setPosition(centre);
    forme.setFillColor(fond);
    forme.setOutlineColor(bord);
    forme.setOutlineThickness(epaisseur);
    cible.draw(forme);
}

void ligne(sf::RenderTarget& cible, Point a, Point b,
           Couleur couleur, float epaisseur) {
    const Point v = b - a;
    const float distance = longueur(v);
    if (distance < 0.001f) return;

    sf::RectangleShape segment({distance, epaisseur});
    segment.setOrigin({0.f, epaisseur / 2.f});
    segment.setPosition(a);
    segment.setRotation(sf::radians(std::atan2(v.y, v.x)));
    segment.setFillColor(couleur);
    cible.draw(segment);
}

void fleche(sf::RenderTarget& cible, Point fin, Point direction, Couleur couleur) {
    const Point u = normaliser(direction);
    const Point normale{-u.y, u.x};
    const Point base = fin - u * 11.f;
    sf::ConvexShape triangle(3);
    triangle.setPoint(0, fin);
    triangle.setPoint(1, base + normale * 4.5f);
    triangle.setPoint(2, base - normale * 4.5f);
    triangle.setFillColor(couleur);
    cible.draw(triangle);
}

Point bezier(Point a, Point controle, Point b, float t) {
    const float u = 1.f - t;
    return a * (u * u) + controle * (2.f * u * t) + b * (t * t);
}

Couleur couleurPoids(float poids) {
    if (poids <= 2.f) return VERT;
    if (poids <= 5.f) return CYAN;
    if (poids <= 10.f) return ORANGE;
    return Couleur(255, 145, 105);
}

void dessinerPoids(sf::RenderTarget& cible, const sf::Font& police,
                   Point position, float poids, bool actif) {
    std::ostringstream flux;
    flux.imbue(std::locale::classic());
    flux << std::setprecision(6) << std::defaultfloat << poids;
    sf::Text texte(police, flux.str(), 15);
    texte.setStyle(sf::Text::Bold);
    texte.setFillColor(SOMBRE);
    const float r = std::max(14.f, texte.getLocalBounds().size.x / 2.f + 6.f);
    const auto couleur = couleurPoids(poids);
    cercle(cible, position, r + 3.f, FOND);
    cercle(cible, position, r + 4.f, opacite(couleur, 32));
    cercle(cible, position, r, couleur, actif ? ENCRE : FOND, actif ? 2.f : 1.5f);
    centrer(texte, position);
    cible.draw(texte);
}

void afficherVide(sf::RenderTarget& cible, const sf::Font& police,
                  const std::string& message) {
    sf::Text texte(police, message, 22);
    texte.setFillColor(Couleur(194, 216, 237));
    centrer(texte, cible.getView().getCenter());
    cible.draw(texte);
}

struct TraceArete {
    std::array<Point, SEGMENTS + 1> points{};
    Point positionPoids{};
    float poids = 1.f;
    bool active = false;
};

// Deux cordes d’une ellipse se coupent si leurs extrémités alternent.
int compterCroisements(const std::vector<int>& ordre, const std::vector<Lien>& liens) {
    std::map<int, int> position;
    for (std::size_t i = 0; i < ordre.size(); ++i)
        position[ordre[i]] = static_cast<int>(i);

    int total = 0;
    for (std::size_t i = 0; i < liens.size(); ++i) {
        const auto [a, b] = liens[i];
        if (a == b) continue;
        const int debut = std::min(position.at(a), position.at(b));
        const int fin = std::max(position.at(a), position.at(b));
        auto interieur = [&](int id) {
            const int p = position.at(id);
            return p > debut && p < fin;
        };
        for (std::size_t j = i + 1; j < liens.size(); ++j) {
            const auto [c, d] = liens[j];
            if (c == d || a == c || a == d || b == c || b == d) continue;
            if (interieur(c) != interieur(d)) ++total;
        }
    }
    return total;
}
} // namespace

bool Visualiseur::chargerPolice(const std::string& chemin) {
    policeChargee = police.openFromFile(chemin);
    return policeChargee;
}

void Visualiseur::definirElementActif(int id, TypeEtape type) {
    if (tempsAnimation == 0.0 || id != elementActif || type != typeEtapeActuelle)
        tempsAnimation = 0.0001;
    elementActif = id;
    typeEtapeActuelle = type;
}

void Visualiseur::reinitialiserSurlignage() {
    elementActif = -1;
    typeEtapeActuelle = TypeEtape::VISITER;
    tempsAnimation = 0.0;
}

void Visualiseur::actualiser(float deltaTemps) {
    if (tempsAnimation > 0.0 && std::isfinite(deltaTemps) && deltaTemps > 0.f)
        tempsAnimation += deltaTemps;
}

int Visualiseur::getElementActif() const {
    return elementActif;
}

sf::Color Visualiseur::obtenirCouleurElement(int id) const {
    if (tempsAnimation <= 0.0 || id != elementActif) return BLEU_CIEL;
    switch (typeEtapeActuelle) {
        case TypeEtape::VISITER:   return VERT;
        case TypeEtape::COMPARER:  return ORANGE;
        case TypeEtape::ECHANGER:  return CYAN;
        case TypeEtape::INSERER:   return VERT;
        case TypeEtape::SUPPRIMER: return CORAIL;
    }
    return CYAN;
}

// Nœuds de l’arbre et sommets du graphe.
void Visualiseur::dessinerNoeudModerne(sf::RenderTarget& cible, float x, float y,
                                        const std::string& texte, int id,
                                        float rayon, bool arbre) {
    const Point centre{x, y};
    const bool actif = tempsAnimation > 0.0 && id == elementActif;
    const Couleur bord = actif ? obtenirCouleurElement(id) : (arbre ? BLEU_CIEL : CYAN);
    const Couleur fond = actif ? Couleur(14, 44, 67) : (arbre ? BLEU_MARINE : BLEU_FONCE);

    cercle(cible, centre + Point{0.f, 4.f}, rayon + 2.f, Couleur(2, 9, 18, 135));
    cercle(cible, centre, rayon + 5.f, opacite(bord, 24));
    if (actif) {
        const float phase = static_cast<float>(std::fmod(tempsAnimation, 1.2) / 1.2);
        cercle(cible, centre, rayon + 5.f + phase * 11.f, sf::Color::Transparent,
               opacite(bord, static_cast<unsigned char>(175.f * (1.f - phase))), 2.f);
        cercle(cible, centre, rayon + 7.f, opacite(bord, 45));
    }
    cercle(cible, centre, rayon, fond, bord, actif ? 3.f : 1.8f);
    if (rayon > 10.f)
        cercle(cible, centre, rayon - 4.f, sf::Color::Transparent, opacite(bord, 65), 1.f);

    if (!policeChargee) return;
    const unsigned int taille = rayon >= 24.f ? 19u : rayon >= 18.f ? 16u : 12u;
    sf::Text label(police, sf::String::fromUtf8(texte.begin(), texte.end()), taille);
    label.setStyle(sf::Text::Bold);
    label.setFillColor(ENCRE);
    const float largeur = label.getLocalBounds().size.x;
    if (largeur > rayon * 1.65f) {
        const float facteur = rayon * 1.65f / largeur;
        label.setScale({facteur, facteur});
    }
    centrer(label, centre);
    cible.draw(label);
}

// Le placement est recalculé uniquement lorsque la topologie change.
void Visualiseur::optimiserPlacement(const Graph& graphe) {
    std::vector<int> ids;
    std::vector<Lien> liens;
    for (const auto& s : graphe.getSommets()) ids.push_back(s->getId());
    for (const auto& a : graphe.getAretes())
        liens.emplace_back(a->getSource()->getId(), a->getDestination()->getId());

    if (ids == anciensSommets && liens == anciennesAretes) return;
    anciensSommets = ids;
    anciennesAretes = liens;
    ordreOptimise = ids;
    if (ids.size() < 4 || ids.size() > 24 || liens.size() > 80) return;

    int score = compterCroisements(ordreOptimise, liens);
    for (int tour = 0; tour < 5; ++tour) {
        bool avance = false;
        for (std::size_t i = 1; i < ids.size(); ++i) {
            for (std::size_t j = i + 1; j < ids.size(); ++j) {
                if (score == 0) return;
                std::swap(ordreOptimise[i], ordreOptimise[j]);
                const int nouveau = compterCroisements(ordreOptimise, liens);
                if (nouveau < score) {
                    score = nouveau;
                    avance = true;
                } else {
                    std::swap(ordreOptimise[i], ordreOptimise[j]);
                }
            }
        }
        if (!avance) break;
    }
}

// Arbre : le rang infixe détermine l’abscisse, la profondeur donne la hauteur.
void Visualiseur::dessinerArbre(sf::RenderTarget& cible, const BinarySearchTree& arbre) {
    const auto* racine = arbre.getRacine();
    if (!racine) {
        if (policeChargee) afficherVide(cible, police, "Arbre vide");
        return;
    }
    const auto& vue = cible.getView();
    const Point taille = vue.getSize();
    const Point centre = vue.getCenter();
    const float gauche = centre.x - taille.x / 2.f;
    std::function<int(const NoeudArbre*)> hauteur = [&](const NoeudArbre* n) -> int {
        if (!n) return 0;
        return 1 + std::max(hauteur(n->getGauche()), hauteur(n->getDroite()));
    };
    const int niveaux = hauteur(racine);
    const float pasX = taille.x / static_cast<float>(std::max(1, arbre.getTaille()) + 1);
    const float pasY = std::clamp((taille.y - 110.f) / std::max(1, niveaux - 1), 1.f, 130.f);
    const float rayon = std::clamp(std::min(pasX * 0.40f, pasY * 0.32f), 8.f, 26.f);
    const float debutY = centre.y - (niveaux - 1) * pasY / 2.f;
    std::map<const NoeudArbre*, Point> positions;
    int index = 0;
    std::function<void(const NoeudArbre*, int)> placer = [&](const NoeudArbre* n, int niveau) {
        if (!n) return;
        placer(n->getGauche(), niveau + 1);
        ++index;
        positions[n] = {gauche + index * pasX, debutY + niveau * pasY};
        placer(n->getDroite(), niveau + 1);
    };
    placer(racine, 0);

    for (const auto& [n, origine] : positions) {
        for (const auto* enfant : {n->getGauche(), n->getDroite()}) {
            if (!enfant) continue;
            const Point destination = positions.at(enfant);
            if (longueur(destination - origine) <= 2.f * rayon) continue;
            const Point marge = normaliser(destination - origine) * rayon;
            const bool actif = tempsAnimation > 0.0 && enfant->getValeur() == elementActif;
            ligne(cible, origine + marge, destination - marge,
                  actif ? obtenirCouleurElement(elementActif) : LIGNE, actif ? 2.4f : 1.4f);
        }
    }
    for (const auto& [n, p] : positions)
        dessinerNoeudModerne(cible, p.x, p.y, std::to_string(n->getValeur()),
                             n->getValeur(), rayon, true);
}

// Graphe orienté pondéré.
void Visualiseur::dessinerGraphe(sf::RenderTarget& cible, const Graph& graphe) {
    const auto& sommets = graphe.getSommets();
    const auto& aretes = graphe.getAretes();
    if (sommets.empty()) {
        if (policeChargee) afficherVide(cible, police, "Graphe vide");
        return;
    }
    optimiserPlacement(graphe);
    const auto& vue = cible.getView();
    const Point centre = vue.getCenter();
    const float nombre = static_cast<float>(sommets.size());
    const float rx = vue.getSize().x * 0.35f;
    const float ry = vue.getSize().y * 0.34f;
    const float rayon = std::clamp(std::min(rx, ry) *
        std::sin(PI / std::max(2.f, nombre)) * 0.70f, 10.f, 28.f);

    std::map<int, Point> positions;
    for (std::size_t i = 0; i < ordreOptimise.size(); ++i) {
        const float angle = PI + 2.f * PI * static_cast<float>(i) / nombre;
        const Point decalage{rx * std::cos(angle), ry * std::sin(angle)};
        positions[ordreOptimise[i]] = sommets.size() == 1 ? centre : centre + decalage;
    }
    std::set<Lien> directions(anciennesAretes.begin(), anciennesAretes.end());
    std::vector<TraceArete> traces;
    traces.reserve(aretes.size());
    for (const auto& arete : aretes) {
        const int source = arete->getSource()->getId();
        const int destination = arete->getDestination()->getId();
        const Point a = positions.at(source);
        const Point b = positions.at(destination);
        TraceArete trace;
        trace.poids = arete->getPoids();
        trace.active = tempsAnimation > 0.0 && elementActif == source;

        if (source == destination) {
            Point exterieur = normaliser(a - centre);
            if (longueur(exterieur) < 0.01f) exterieur = {0.f, -1.f};
            const Point normale{-exterieur.y, exterieur.x};
            const Point origine = a + exterieur * (rayon + 12.f);
            for (int i = 0; i <= SEGMENTS; ++i) {
                const float angle = -2.35f + 4.70f * i / SEGMENTS;
                trace.points[i] = origine + exterieur * (std::cos(angle) * 22.f)
                                          + normale * (std::sin(angle) * 22.f);
            }
            trace.positionPoids = origine + exterieur * 22.f;
        } else {
            const Point u = normaliser(b - a);
            const Point normale{-u.y, u.x};
            const bool retour = directions.count({destination, source}) != 0;
            const Point controle = (a + b) / 2.f + normale * (retour ? 52.f : 0.f);
            const Point depart = a + normaliser(controle - a) * (rayon + 2.f);
            const Point fin = b - normaliser(b - controle) * (rayon + 3.f);
            for (int i = 0; i <= SEGMENTS; ++i)
                trace.points[i] = bezier(depart, controle, fin, static_cast<float>(i) / SEGMENTS);

            // Éloigner les poids des sommets et des autres étiquettes.
            float meilleur = -1.e9f;
            for (float t : {0.50f, 0.38f, 0.62f, 0.30f, 0.70f, 0.22f, 0.78f}) {
                const Point p = bezier(depart, controle, fin, t);
                float espace = 10000.f;
                for (const auto& autre : traces)
                    espace = std::min(espace, longueur(p - autre.positionPoids));
                for (const auto& sommet : positions)
                    espace = std::min(espace, longueur(p - sommet.second) - rayon);
                if (espace > meilleur) {
                    meilleur = espace;
                    trace.positionPoids = p;
                }
                if (espace >= 40.f) break;
            }
        }
        traces.push_back(trace);
    }

    const auto accent = obtenirCouleurElement(elementActif);
    for (bool actif : {false, true}) {
        for (const auto& trace : traces) {
            if (trace.active != actif) continue;
            const auto couleur = actif ? accent : LIGNE;
            const auto& pts = trace.points;
            for (int i = 1; i <= SEGMENTS; ++i)
                ligne(cible, pts[i - 1], pts[i], couleur, actif ? 2.2f : 1.3f);
            fleche(cible, pts.back(), pts.back() - pts[SEGMENTS - 1], couleur);
            if (actif) {
                const float phase = static_cast<float>(std::fmod(tempsAnimation, 1.2) / 1.2);
                const float progression = std::min(phase, 0.999f) * SEGMENTS;
                const int i = static_cast<int>(progression);
                const Point p = pts[i] + (pts[i + 1] - pts[i]) * (progression - i);
                cercle(cible, p, 7.f, opacite(accent, 50));
                cercle(cible, p, 3.5f, accent);
            }
        }
    }
    if (policeChargee) {
        for (const auto& t : traces)
            dessinerPoids(cible, police, t.positionPoids, t.poids, t.active);
    }
    for (const auto& s : sommets) {
        const Point p = positions.at(s->getId());
        dessinerNoeudModerne(cible, p.x, p.y, s->getNom(), s->getId(), rayon, false);
    }
}
