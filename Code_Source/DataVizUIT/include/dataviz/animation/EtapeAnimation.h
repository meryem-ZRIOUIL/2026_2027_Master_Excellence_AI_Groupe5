#pragma once

#include "dataviz/animation/TypeEtape.h"
#include <optional>
#include <string>

class EtapeAnimation {
private:
    TypeEtape type;
    int elementId;
    std::string description;
    std::optional<double> distance;

public:
    EtapeAnimation(TypeEtape type, int elementId, std::string description);
    EtapeAnimation(TypeEtape type, int elementId,
                   std::string description, double distance);

    TypeEtape getType() const;
    int getElementId() const;
    const std::string& getDescription() const;
    const std::optional<double>& getDistance() const;
};
