#pragma once

#include "dataviz/animation/EtapeAnimation.h"

#include <string>
#include <vector>

// Common contract of every algorithm. The data is injected through the
// constructor of the concrete class; executer() runs the algorithm once and
// records the animation steps, which obtenirEtapes() then returns.
class Algorithme
{
protected:
    std::vector<EtapeAnimation> etapes;
    std::string cleErreur;

    void ajouter(TypeEtape type, const Instantane& etat, Surbrillance surbrillance,
                 const std::string& cle, std::vector<std::string> arguments = {},
                 TypeMessage typeMessage = TypeMessage::Info, float poids = 1.f);

public:
    virtual ~Algorithme() = default;

    virtual void executer() = 0;
    virtual std::string cleNom() const = 0;     // translation key of the name

    const std::vector<EtapeAnimation>& obtenirEtapes() const;
    std::vector<EtapeAnimation> prendreEtapes();

    bool aErreur() const;
    const std::string& getCleErreur() const;
};

std::string joindreValeurs(const std::vector<int>& valeurs, const std::string& separateur);
