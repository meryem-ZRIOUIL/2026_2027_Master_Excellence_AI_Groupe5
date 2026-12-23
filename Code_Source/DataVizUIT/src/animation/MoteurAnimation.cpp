#include "dataviz/animation/MoteurAnimation.h"
#include <cmath>
#include <stdexcept>

void MoteurAnimation::chargerEtapes(
    const std::vector<EtapeAnimation>& nouvellesEtapes
) {
    etapes = nouvellesEtapes;
    indexCourant = 0;
    tempsAccumule = 0.0;
    enCours = false;
}

void MoteurAnimation::demarrer() {
    if (!etapes.empty() && !estTermine()) {
        enCours = true;
    }
}

void MoteurAnimation::mettreEnPause() {
    enCours = false;
}

bool MoteurAnimation::etapeSuivante() {
    if (estTermine()) {
        enCours = false;
        return false;
    }

    ++indexCourant;
    tempsAccumule = 0.0;

    if (estTermine()) {
        enCours = false;
    }

    return true;
}

void MoteurAnimation::arreter() {
    enCours = false;
    indexCourant = 0;
    tempsAccumule = 0.0;
}

void MoteurAnimation::reglerVitesse(float nouvelleVitesse) {
    if (!std::isfinite(nouvelleVitesse) || nouvelleVitesse <= 0.0f) {
        throw std::invalid_argument("La vitesse doit etre strictement positive.");
    }

    vitesse = nouvelleVitesse;
}

void MoteurAnimation::actualiser(float deltaTemps) {
    if (!enCours || estTermine() || deltaTemps <= 0.0f) {
        return;
    }

    tempsAccumule += deltaTemps;
    const double intervalle = 1.0 / vitesse;

    while (tempsAccumule >= intervalle && !estTermine()) {
        tempsAccumule -= intervalle;
        ++indexCourant;
    }

    if (estTermine()) {
        enCours = false;
        tempsAccumule = 0.0;
    }
}

const EtapeAnimation* MoteurAnimation::obtenirEtapeCourante() const {
    if (estTermine()) {
        return nullptr;
    }

    return &etapes[indexCourant];
}

bool MoteurAnimation::estEnCours() const {
    return enCours;
}

bool MoteurAnimation::estTermine() const {
    return etapes.empty() || indexCourant >= etapes.size();
}

float MoteurAnimation::getVitesse() const {
    return vitesse;
}

std::size_t MoteurAnimation::getIndexEtapeCourante() const {
    return indexCourant;
}

std::size_t MoteurAnimation::getNombreEtapes() const {
    return etapes.size();
}
