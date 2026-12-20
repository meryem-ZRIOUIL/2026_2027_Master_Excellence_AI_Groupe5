#include "dataviz/animation/EtapeAnimation.h"
#include "dataviz/visualization/Visualiseur.h"

// =====================================================
// Application graphique d'une etape d'animation
// =====================================================

void EtapeAnimation::appliquer(
    Visualiseur& visualiseur
) const {

    visualiseur.definirElementActif(
        elementId,
        type
    );
}