#pragma once

#include "dataviz/animation/Instantane.h"
#include "dataviz/animation/TypeEtape.h"
#include "dataviz/application/Message.h"
#include "dataviz/pedagogie/EtatProgramme.h"
#include "dataviz/visualization/Surbrillance.h"

#include <optional>

class Visualiseur;

// One frame of an animated operation: the picture to show, what to
// highlight on it and the sentence explaining what just happened.
struct EtapeAnimation
{
    TypeEtape type = TypeEtape::Initial;
    Instantane etat;
    Surbrillance surbrillance;
    Message message;
    float poids = 1.f;      // relative duration
    std::optional<EtatProgramme> programme;     // code, variables and explanation (traced operations)

    void appliquer(Visualiseur& visualiseur) const;
};
