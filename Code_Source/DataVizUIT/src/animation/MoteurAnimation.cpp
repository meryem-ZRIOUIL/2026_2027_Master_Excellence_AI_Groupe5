#include "dataviz/animation/MoteurAnimation.h"

#include <algorithm>

float MoteurAnimation::dureeCourante() const
{
    if (courante < 0 || courante >= getTotal())
        return DUREE_BASE;

    return DUREE_BASE * etapes[courante].poids / vitesse;
}

int MoteurAnimation::indiceSuivant() const
{
    for (int i = courante + 1; i < getTotal(); i++)
    {
        if (!seulementMajeures || !etapes[i].programme || etapes[i].programme->majeure)
            return i;
    }

    return -1;
}

int MoteurAnimation::indicePrecedent() const
{
    for (int i = (courante < 0 ? getTotal() : courante) - 1; i >= 0; i--)
    {
        if (!seulementMajeures || !etapes[i].programme || etapes[i].programme->majeure)
            return i;
    }

    return 0;
}

void MoteurAnimation::setSeulementMajeures(bool valeur)
{
    seulementMajeures = valeur;
}

bool MoteurAnimation::getSeulementMajeures() const
{
    return seulementMajeures;
}

const EtapeAnimation* MoteurAnimation::etapeAVenir() const
{
    const int suivant = indiceSuivant();
    return suivant < 0 ? nullptr : &etapes[suivant];
}

bool MoteurAnimation::vaAvancer(float dt) const
{
    return enCours && !enPause && !etapes.empty() && ecoule + dt >= dureeCourante();
}

void MoteurAnimation::chargerEtapes(std::vector<EtapeAnimation> nouvellesEtapes)
{
    etapes = std::move(nouvellesEtapes);
    courante = -1;
    enCours = false;
    enPause = false;
    ecoule = 0.f;
}

void MoteurAnimation::demarrer()
{
    if (etapes.empty())
        return;

    courante = 0;
    ecoule = 0.f;
    enCours = true;
    enPause = false;
}

void MoteurAnimation::mettreEnPause()
{
    if (enCours)
        enPause = true;
}

void MoteurAnimation::reprendre()
{
    if (enCours)
        enPause = false;
}

void MoteurAnimation::basculerPause()
{
    if (enCours)
        enPause = !enPause;
}

bool MoteurAnimation::etapeSuivante()
{
    if (etapes.empty())
        return false;

    ecoule = 0.f;

    const int suivant = indiceSuivant();

    if (suivant < 0)
    {
        courante = getTotal() - 1;
        enCours = false;
        enPause = false;
        return true;
    }

    courante = suivant;
    enCours = true;
    enPause = true;
    return true;
}

bool MoteurAnimation::etapePrecedente()
{
    if (etapes.empty())
        return false;

    ecoule = 0.f;
    courante = std::max(0, indicePrecedent());
    enCours = true;
    enPause = true;
    return true;
}

void MoteurAnimation::arreter()
{
    enCours = false;
    enPause = false;
    ecoule = 0.f;
}

void MoteurAnimation::terminer()
{
    if (etapes.empty())
        return;

    courante = getTotal() - 1;
    enCours = false;
    enPause = false;
    ecoule = 0.f;
}

void MoteurAnimation::reglerVitesse(float nouvelleVitesse)
{
    vitesse = std::clamp(nouvelleVitesse, VITESSE_MIN, VITESSE_MAX);
}

bool MoteurAnimation::mettreAJour(float dt)
{
    if (!enCours || enPause || etapes.empty())
        return false;

    ecoule += dt;

    bool change = false;

    while (ecoule >= dureeCourante())
    {
        ecoule -= dureeCourante();

        const int suivant = indiceSuivant();

        if (suivant < 0)
        {
            enCours = false;
            ecoule = 0.f;
            return change;
        }

        courante = suivant;
        change = true;
    }

    return change;
}

bool MoteurAnimation::estEnCours() const
{
    return enCours;
}

bool MoteurAnimation::estEnPause() const
{
    return enPause;
}

bool MoteurAnimation::aDesEtapes() const
{
    return !etapes.empty();
}

float MoteurAnimation::getVitesse() const
{
    return vitesse;
}

int MoteurAnimation::getCourante() const
{
    return courante;
}

int MoteurAnimation::getTotal() const
{
    return static_cast<int>(etapes.size());
}

float MoteurAnimation::progressionEtape() const
{
    if (!enCours)
        return 1.f;

    return std::clamp(ecoule / dureeCourante(), 0.f, 1.f);
}

float MoteurAnimation::progressionTotale() const
{
    if (etapes.empty())
        return 0.f;

    if (courante < 0)
        return 0.f;

    return static_cast<float>(courante + 1) / static_cast<float>(getTotal());
}

const EtapeAnimation* MoteurAnimation::etapeCourante() const
{
    if (courante < 0 || courante >= getTotal())
        return nullptr;

    return &etapes[courante];
}
