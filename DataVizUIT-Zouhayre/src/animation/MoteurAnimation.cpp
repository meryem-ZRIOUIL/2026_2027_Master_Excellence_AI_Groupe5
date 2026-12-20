
#include "dataviz/animation/MoteurAnimation.h"

#include <cmath>
#include <stdexcept>

void MoteurAnimation::chargerEtapes(
    const std::vector<EtapeAnimation>& nouvellesEtapes
) {
    etapes = nouvellesEtapes;

    indexEtapeCourante = 0;
    tempsAccumule = 0.0;
    enCours = false;
}

void MoteurAnimation::demarrer() {
    if (etapes.empty() || estTermine()) {
        return;
    }

    enCours = true;
}

void MoteurAnimation::mettreEnPause() {
    enCours = false;
}

void MoteurAnimation::etapeSuivante() {
    if (etapes.empty() || estTermine()) {
        return;
    }

    ++indexEtapeCourante;
    tempsAccumule = 0.0;

    if (estTermine()) {
        enCours = false;
    }
}

void MoteurAnimation::arreter() {
    enCours = false;
    indexEtapeCourante = 0;
    tempsAccumule = 0.0;
}

void MoteurAnimation::reglerVitesse(float nouvelleVitesse) {
    if (!std::isfinite(nouvelleVitesse) ||
        nouvelleVitesse <= 0.0f) {

        throw std::invalid_argument(
            "La vitesse doit etre un nombre fini superieur a zero."
        );
    }

    vitesse = nouvelleVitesse;
}

void MoteurAnimation::actualiser(float deltaTemps) {
    if (!enCours || estTermine()) {
        return;
    }

    if (!std::isfinite(deltaTemps) || deltaTemps <= 0.0f) {
        return;
    }

    tempsAccumule += static_cast<double>(deltaTemps);

    const double dureeEtape = 1.0 / static_cast<double>(vitesse);

    while (tempsAccumule >= dureeEtape && !estTermine()) {
        tempsAccumule -= dureeEtape;
        ++indexEtapeCourante;
    }

    if (estTermine()) {
        enCours = false;
        tempsAccumule = 0.0;
    }
}

const EtapeAnimation*
MoteurAnimation::obtenirEtapeCourante() const {

    if (estTermine()) {
        return nullptr;
    }

    return &etapes[indexEtapeCourante];
}

bool MoteurAnimation::estEnCours() const {
    return enCours;
}

bool MoteurAnimation::estTermine() const {
    return indexEtapeCourante >= etapes.size();
}

float MoteurAnimation::getVitesse() const {
    return vitesse;
}

std::size_t MoteurAnimation::getIndexEtapeCourante() const {
    return indexEtapeCourante;
}

std::size_t MoteurAnimation::getNombreEtapes() const {
    return etapes.size();
}
