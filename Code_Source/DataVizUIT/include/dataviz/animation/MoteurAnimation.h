#pragma once

#include "dataviz/animation/EtapeAnimation.h"

#include <vector>

// Plays a sequence of steps over time. It knows nothing about structures
// or drawing: the controller asks which step is current and shows it.
class MoteurAnimation
{
private:
    static constexpr float DUREE_BASE = 0.75f;   // seconds per step at speed 1

    std::vector<EtapeAnimation> etapes;
    int courante = -1;
    bool enCours = false;       // a sequence is playing or paused
    bool enPause = false;
    float vitesse = 1.5f;
    float ecoule = 0.f;         // time spent on the current step

    bool seulementMajeures = false;     // skip the steps that are not major

    float dureeCourante() const;
    int indiceSuivant() const;          // -1 when there is none
    int indicePrecedent() const;

public:
    static constexpr float VITESSE_MIN = 0.25f;
    static constexpr float VITESSE_MAX = 16.f;

    void chargerEtapes(std::vector<EtapeAnimation> nouvellesEtapes);
    void demarrer();
    void mettreEnPause();
    void reprendre();
    void basculerPause();
    bool etapeSuivante();
    bool etapePrecedente();
    void arreter();      // stops playing, the display goes back to the live structure
    void terminer();     // jumps to the last step, then stops
    void reglerVitesse(float nouvelleVitesse);
    void setSeulementMajeures(bool valeur);
    bool getSeulementMajeures() const;

    // Step that will come next, or nullptr on the last one.
    const EtapeAnimation* etapeAVenir() const;
    // True when the current step has been shown long enough: the next
    // update will move on.
    bool vaAvancer(float dt) const;

    // Advances time. Returns true when the current step changed.
    bool mettreAJour(float dt);

    bool estEnCours() const;
    bool estEnPause() const;
    bool aDesEtapes() const;
    float getVitesse() const;
    int getCourante() const;
    int getTotal() const;
    float progressionEtape() const;     // 0..1 inside the current step
    float progressionTotale() const;    // 0..1 across the sequence
    const EtapeAnimation* etapeCourante() const;
};
