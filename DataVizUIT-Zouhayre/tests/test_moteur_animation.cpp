
#include <iostream>
#include <cassert>

#include "dataviz/animation/MoteurAnimation.h"

int main()
{
    MoteurAnimation moteur;

    std::vector<EtapeAnimation> etapes = {
        EtapeAnimation(TypeEtape::VISITER, 1, "Visiter A"),
        EtapeAnimation(TypeEtape::VISITER, 2, "Visiter B"),
        EtapeAnimation(TypeEtape::VISITER, 3, "Visiter C")
    };

    // TEST 1 : Chargement
    moteur.chargerEtapes(etapes);

    assert(moteur.getNombreEtapes() == 3);
    assert(moteur.getIndexEtapeCourante() == 0);
    assert(moteur.obtenirEtapeCourante()->getElementId() == 1);

    std::cout << "TEST 1 : Chargement OK\n";

    // TEST 2 : Demarrage et progression
    moteur.demarrer();
    assert(moteur.estEnCours());

    moteur.actualiser(0.5f);
    assert(moteur.getIndexEtapeCourante() == 0);

    moteur.actualiser(0.5f);
    assert(moteur.getIndexEtapeCourante() == 1);

    std::cout << "TEST 2 : Demarrage et progression OK\n";

    // TEST 3 : Pause
    moteur.mettreEnPause();
    assert(!moteur.estEnCours());

    moteur.actualiser(2.0f);
    assert(moteur.getIndexEtapeCourante() == 1);

    std::cout << "TEST 3 : Pause OK\n";

    // TEST 4 : Reprise
    moteur.demarrer();
    moteur.actualiser(0.5f);

    assert(moteur.getIndexEtapeCourante() == 1);

    moteur.actualiser(0.5f);
    assert(moteur.getIndexEtapeCourante() == 2);

    std::cout << "TEST 4 : Reprise OK\n";

    // TEST 5 : Etape suivante
    moteur.etapeSuivante();

    assert(moteur.estTermine());
    assert(moteur.obtenirEtapeCourante() == nullptr);
    assert(!moteur.estEnCours());

    std::cout << "TEST 5 : Etape suivante OK\n";

    // TEST 6 : Arret et retour au debut
    moteur.arreter();

    assert(moteur.getIndexEtapeCourante() == 0);
    assert(!moteur.estEnCours());
    assert(moteur.obtenirEtapeCourante()->getElementId() == 1);

    std::cout << "TEST 6 : Arret OK\n";

    // TEST 7 : Reglage de vitesse
    moteur.reglerVitesse(2.0f);
    assert(moteur.getVitesse() == 2.0f);

    std::cout << "TEST 7 : Vitesse OK\n";

    // TEST 8 : Vitesse invalide
    bool exceptionDetectee = false;

    try
    {
        moteur.reglerVitesse(0.0f);
    }
    catch (const std::invalid_argument&)
    {
        exceptionDetectee = true;
    }

    assert(exceptionDetectee);

    std::cout << "TEST 8 : Validation de vitesse OK\n";

    std::cout << "\nTOUS LES TESTS SONT REUSSIS !\n";

    return 0;
}
