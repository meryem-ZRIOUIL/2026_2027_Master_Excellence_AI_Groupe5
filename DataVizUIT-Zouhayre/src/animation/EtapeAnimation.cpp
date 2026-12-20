#include "dataviz/animation/EtapeAnimation.h"

// =====================================================
// 1. Constructeur
// =====================================================

EtapeAnimation::EtapeAnimation(
    TypeEtape type,
    int elementId,
    const std::string& description
)
    : type(type),
      elementId(elementId),
      description(description) {
}

// =====================================================
// 2. Recuperer le type de l'etape
// =====================================================

TypeEtape EtapeAnimation::getType() const {
    return type;
}

// =====================================================
// 3. Recuperer l'identifiant de l'element
// =====================================================

int EtapeAnimation::getElementId() const {
    return elementId;
}

// =====================================================
// 4. Recuperer la description
// =====================================================

const std::string&
EtapeAnimation::getDescription() const {
    return description;
}