
#pragma once

#include <vector>
#include "dataviz/animation/EtapeAnimation.h"

class Algorithme {
protected:
    std::vector<EtapeAnimation> etapes;

public:
    virtual ~Algorithme() = default;

    virtual void executer() = 0;

    const std::vector<EtapeAnimation>& obtenirEtapes() const;
};
