#include "dataviz/animation/EtapeAnimation.h"

#include "dataviz/visualization/Visualiseur.h"

void EtapeAnimation::appliquer(Visualiseur& visualiseur) const
{
    visualiseur.afficher(etat, surbrillance);
}
