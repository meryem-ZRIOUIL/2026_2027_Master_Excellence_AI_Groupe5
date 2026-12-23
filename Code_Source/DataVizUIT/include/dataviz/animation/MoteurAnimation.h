#pragma once

#include "dataviz/animation/EtapeAnimation.h"
#include <cstddef>
#include <vector>

class MoteurAnimation {
private:
    std::vector<EtapeAnimation> etapes;
    std::size_t indexCourant = 0;
    float vitesse = 1.0f;
    double tempsAccumule = 0.0;
    bool enCours = false;

public:
    void chargerEtapes(const std::vector<EtapeAnimation>& nouvellesEtapes);
    void demarrer();
    void mettreEnPause();
    bool etapeSuivante();
    void arreter();
    void reglerVitesse(float nouvelleVitesse);
    void actualiser(float deltaTemps);

    const EtapeAnimation* obtenirEtapeCourante() const;
    bool estEnCours() const;
    bool estTermine() const;
    float getVitesse() const;
    std::size_t getIndexEtapeCourante() const;
    std::size_t getNombreEtapes() const;
};
