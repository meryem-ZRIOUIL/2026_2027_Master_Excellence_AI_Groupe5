#include "dataviz/animation/EtapeAnimation.h"
#include <utility>

EtapeAnimation::EtapeAnimation(
    TypeEtape type, int elementId, std::string description
)
    : type(type),
      elementId(elementId),
      description(std::move(description)) {}

EtapeAnimation::EtapeAnimation(
    TypeEtape type, int elementId,
    std::string description, double distance
)
    : type(type),
      elementId(elementId),
      description(std::move(description)),
      distance(distance) {}

TypeEtape EtapeAnimation::getType() const {
    return type;
}

int EtapeAnimation::getElementId() const {
    return elementId;
}

const std::string& EtapeAnimation::getDescription() const {
    return description;
}

const std::optional<double>& EtapeAnimation::getDistance() const {
    return distance;
}
