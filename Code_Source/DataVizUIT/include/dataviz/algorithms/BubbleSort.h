#pragma once

#include "dataviz/algorithms/EtapeExecution.h"
#include "dataviz/structures/Array.h"

#include <vector>

class BubbleSort
{
private:
    std::vector<EtapeExecution> etapes;

public:
    void trier(Array& tableau);
    const std::vector<EtapeExecution>& getEtapes() const;
    void viderEtapes();
};
