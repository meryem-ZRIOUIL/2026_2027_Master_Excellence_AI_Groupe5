#pragma once

#include "dataviz/animation/TypeEtape.h"

#include <optional>
#include <string>

class Visualiseur;

class EtapeAnimation {
private:
    TypeEtape type;
    int elementId;
    std::string description;
    std::optional<double> distance;

public:
    EtapeAnimation(
        TypeEtape type,
        int elementId,
        const std::string& description
    );

    EtapeAnimation(
        TypeEtape type,
        int elementId,
        const std::string& description,
        double nouvelleDistance
    )
        : EtapeAnimation(type, elementId, description) {
        distance = nouvelleDistance;
    }

    TypeEtape getType() const;
    int getElementId() const;
    const std::string& getDescription() const;

    std::optional<double> getDistance() const {
        return distance;
    }

    void appliquer(Visualiseur& visualiseur) const;
};