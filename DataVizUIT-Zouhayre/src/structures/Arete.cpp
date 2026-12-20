#include "dataviz/structures/Arete.h"

#include <cmath>
#include <stdexcept>

// =====================================================
// 1. Constructeur
// =====================================================

Arete::Arete(
    Sommet* source,
    Sommet* destination,
    float poids
)
    : source(source),
      destination(destination),
      poids(poids) {

    // Verifier les extremites de l'arete
    if (!source || !destination) {
        throw std::invalid_argument(
            "Une arete exige deux sommets."
        );
    }

    // Verifier le poids
    if (!std::isfinite(poids) || poids < 0.0f) {
        throw std::invalid_argument(
            "Poids invalide."
        );
    }
}

// =====================================================
// 2. Acces au sommet source
// =====================================================

Sommet* Arete::getSource() const {
    return source;
}

// =====================================================
// 3. Acces au sommet destination
// =====================================================

Sommet* Arete::getDestination() const {
    return destination;
}

// =====================================================
// 4. Acces au poids
// =====================================================

float Arete::getPoids() const {
    return poids;
}

// =====================================================
// 5. Modification du poids
// =====================================================

void Arete::setPoids(float nouveauPoids) {

    if (!std::isfinite(nouveauPoids) ||
        nouveauPoids < 0.0f) {

        throw std::invalid_argument(
            "Poids invalide."
        );
    }

    poids = nouveauPoids;
}