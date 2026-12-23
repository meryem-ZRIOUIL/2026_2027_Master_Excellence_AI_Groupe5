#pragma once

#include "dataviz/animation/Instantane.h"
#include "dataviz/visualization/Polices.h"
#include "dataviz/visualization/Surbrillance.h"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class Traduction;

// Draws one snapshot of a structure inside the canvas area. It never
// touches the real structures: it only knows the Instantane it was given,
// plus what to highlight. Elements glide to their new place, pop in when
// they appear and fade out when they disappear.
class Visualiseur
{
public:
    static constexpr float RAYON_SOMMET = 25.f;

    Visualiseur(const Polices& polices, const Traduction& traduction);

    // `reference`: size of the drawing area outside lessons. Vertex positions
    // are stored for that size and scaled when the area shrinks.
    void setZone(const sf::FloatRect& nouvelleZone, sf::Vector2f reference);
    void setLecon(bool valeur);     // leaves room for variable labels, hides the mouse hints
    sf::FloatRect getZone() const;
    sf::Vector2f getTailleReference() const;

    // Shows a snapshot with its highlights (one animation step).
    void afficher(const Instantane& instantane, const Surbrillance& nouvelleSurbrillance);
    // Shows the live structure: highlights stay as they were.
    void afficherVivant(const Instantane& instantane);
    void definirSurbrillance(const Surbrillance& nouvelleSurbrillance);
    void reinitialiser();    // forget element positions (structure switch)

    void mettreAJour(float dt);
    void dessiner(sf::RenderTarget& cible);

    // Mouse interaction
    void setSurvol(std::optional<int> cle);
    void setSelection(std::optional<int> cle);
    void setSommetEnDeplacement(std::optional<int> id);
    void setApercuArete(std::optional<int> sourceId, sf::Vector2f sourisEcran);
    // False between a change of picture and the next frame: the clickable areas
    // still describe the previous picture.
    bool estAJour() const;
    std::optional<int> elementA(sf::Vector2f pointEcran) const;
    std::optional<std::pair<int, int>> areteA(sf::Vector2f pointEcran) const;
    sf::Vector2f positionEcranSommet(int id) const;

    // Graph vertices are stored in canvas-local coordinates.
    sf::Vector2f versLocal(sf::Vector2f pointEcran) const;
    sf::Vector2f limiterAuCanvas(sf::Vector2f pointLocal) const;

    const Instantane& getAffiche() const;

    // Dragging an element of any structure except the graph. What a drop means
    // is decided by the controller; here the element only follows the mouse,
    // its links stretch and the others make room.
    struct Glisse
    {
        int cle;                    // element being dragged
        int destination;            // slot it would take (Array and LinkedList)
        bool sorti = false;         // pulled far enough out (Stack top, Queue front)
        sf::Vector2f prise;         // mouse position relative to the element
        sf::Vector2f souris;
    };

    void commencerGlisse(int cle, sf::Vector2f souris);
    void deplacerGlisse(sf::Vector2f souris);
    void terminerGlisse();          // the element springs to its slot
    const std::optional<Glisse>& getGlisse() const;

    // Keep the picture in step with a change made by a drop.
    void permuter(int origine, int destination);
    void retirer(int cle);

private:
    struct ElementAnime
    {
        sf::Vector2f position;
        sf::Vector2f vitesse;
        float apparition = 0.f;
        bool vu = false;
        bool ressort = false;       // just released: comes back like a spring

        // What it looked like last frame, kept for the fade-out.
        bool cercle = false;
        sf::Vector2f taille;
        std::string texte;
        EtatVisuel etat = EtatVisuel::Normal;
    };

    struct Fantome
    {
        ElementAnime element;
        float progression = 0.f;
    };

    struct Zone
    {
        int cle;
        bool cercle;
        sf::FloatRect rect;
        sf::Vector2f centre;
        float rayon;
    };

    struct Segment
    {
        int source;
        int destination;
        sf::Vector2f a;
        sf::Vector2f b;
    };

    const Polices& polices;
    const Traduction& traduction;
    sf::FloatRect zone;
    sf::Vector2f tailleReference;
    bool lecon = false;

    Instantane affiche;
    bool dessine = false;       // is `affiche` really on screen yet?
    Surbrillance surbrillance;

    std::map<int, ElementAnime> animes;
    std::vector<Fantome> fantomes;
    mutable std::vector<Zone> zones;
    mutable std::vector<Segment> segments;

    std::optional<int> survol;
    std::optional<int> selection;
    std::optional<int> sommetEnDeplacement;
    std::optional<int> apercuSource;
    sf::Vector2f apercuSouris;

    std::optional<Glisse> glisse;
    std::vector<sf::FloatRect> emplacements;    // slots of the last drawn frame
    float tension = 0.f;                        // visibility of the elastic thread, 0..1

    float temps = 0.f;
    float dt = 0.f;

    sf::FloatRect zoneDessin() const;
    float pulsation() const;
    sf::Vector2f echelleGraphe() const;

    ElementAnime& animer(int cle, sf::Vector2f cible, bool lisser = true);
    void nettoyerAnimes();
    void ajouterFantome(const ElementAnime& element);
    void changerAffiche(const Instantane& instantane);

    bool estGlisse(int cle) const;
    bool estElastique(int cle) const;           // dragged, or springing back
    bool resisteAuGlisse() const;               // may not leave its place
    int emplacementDe(int indice) const;
    std::vector<int> ordreAffichage(int n) const;
    void mettreAJourDestination(const std::vector<sf::FloatRect>& slots);
    void lienElastique(sf::RenderTarget& cible, sf::Vector2f a, sf::Vector2f b, bool avecTete, float alpha) const;
    void attache(sf::RenderTarget& cible, const sf::FloatRect& slot, sf::Vector2f centreElement) const;

    void dessinerFond(sf::RenderTarget& cible) const;
    void dessinerEntete(sf::RenderTarget& cible) const;
    void dessinerLegende(sf::RenderTarget& cible) const;
    void dessinerMessageVide(sf::RenderTarget& cible) const;
    void dessinerFantomes(sf::RenderTarget& cible) const;

    void boite(sf::RenderTarget& cible, sf::Vector2f position, sf::Vector2f taille, float echelle, float alpha,
               EtatVisuel etat, const std::string& texte, unsigned int taillePolice, int cle, bool vide = false) const;
    void noeud(sf::RenderTarget& cible, sf::Vector2f centre, float rayon, float echelle, float alpha,
               EtatVisuel etat, const std::string& texte, unsigned int taillePolice, int cle) const;
    void badgesLineaires(sf::RenderTarget& cible, const std::vector<sf::FloatRect>& rects, bool dessus) const;

    void dessinerTableau(sf::RenderTarget& cible);
    void dessinerListe(sf::RenderTarget& cible);
    void dessinerChaine(sf::RenderTarget& cible);       // list with its real pointers
    // Names of the variables designating an element, stacked upwards from `bas`.
    void pointeurs(sf::RenderTarget& cible, int cle, sf::Vector2f bas, float alignement = 0.f) const;
    void dessinerPile(sf::RenderTarget& cible);
    void dessinerFile(sf::RenderTarget& cible);
    void dessinerArbre(sf::RenderTarget& cible);
    void dessinerGraphe(sf::RenderTarget& cible);
};
