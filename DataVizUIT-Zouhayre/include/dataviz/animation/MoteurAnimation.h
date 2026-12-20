
#pragma once

#include <cstddef>
#include <vector>

#include "dataviz/animation/EtapeAnimation.h"

class MoteurAnimation {
private:
    std::vector<EtapeAnimation> etapes;

    std::size_t indexEtapeCourante = 0;

    float vitesse = 1.0f;
    double tempsAccumule = 0.0;

    bool enCours = false;

public:
    MoteurAnimation() = default;
    ~MoteurAnimation() = default;

    // Chargement des etapes
    void chargerEtapes(
        const std::vector<EtapeAnimation>& nouvellesEtapes
    );

    // Controles de l'animation
    void demarrer();
    void mettreEnPause();
    void etapeSuivante();
    void arreter();

    // Reglage de la vitesse
    void reglerVitesse(float nouvelleVitesse);

    // Mise a jour temporelle
    void actualiser(float deltaTemps);

    // Acces a l'etape actuelle
    const EtapeAnimation* obtenirEtapeCourante() const;

    // Etat du moteur
    bool estEnCours() const;
    bool estTermine() const;

    // Getters
    float getVitesse() const;
    std::size_t getIndexEtapeCourante() const;
    std::size_t getNombreEtapes() const;
};
