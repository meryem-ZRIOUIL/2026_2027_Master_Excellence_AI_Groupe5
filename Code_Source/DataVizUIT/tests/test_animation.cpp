#include "dataviz/animation/MoteurAnimation.h"
#include <cassert>
#include <stdexcept>
#include <vector>

int main() {
    MoteurAnimation moteur;

    std::vector<EtapeAnimation> etapes = {
        {TypeEtape::VISITER, 1, "Visiter sommet 1"},
        {TypeEtape::VISITER, 2, "Visiter sommet 2"},
        {TypeEtape::COMPARER, 3, "Comparer sommet 3", 4.5}
    };

    moteur.chargerEtapes(etapes);

    assert(moteur.getNombreEtapes() == 3);
    assert(!moteur.estEnCours());
    assert(!moteur.estTermine());

    const auto* premiere = moteur.obtenirEtapeCourante();
    assert(premiere != nullptr);
    assert(premiere->getElementId() == 1);

    moteur.demarrer();
    assert(moteur.estEnCours());

    moteur.actualiser(0.5f);
    assert(moteur.getIndexEtapeCourante() == 0);

    moteur.actualiser(0.6f);
    assert(moteur.getIndexEtapeCourante() == 1);

    assert(moteur.etapeSuivante());
    assert(moteur.getIndexEtapeCourante() == 2);

    const auto* derniere = moteur.obtenirEtapeCourante();
    assert(derniere != nullptr);
    assert(derniere->getDistance().has_value());
    assert(derniere->getDistance().value() == 4.5);

    moteur.reglerVitesse(2.0f);
    assert(moteur.getVitesse() == 2.0f);

    bool exceptionLevee = false;
    try {
        moteur.reglerVitesse(0.0f);
    } catch (const std::invalid_argument&) {
        exceptionLevee = true;
    }
    assert(exceptionLevee);

    moteur.arreter();
    assert(moteur.getIndexEtapeCourante() == 0);
    assert(!moteur.estEnCours());

    moteur.chargerEtapes({});
    assert(moteur.estTermine());
    assert(moteur.obtenirEtapeCourante() == nullptr);

    return 0;
}
