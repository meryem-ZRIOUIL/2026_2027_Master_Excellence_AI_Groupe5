
#pragma once

#include "dataviz/algorithms/Algorithme.h"
#include "dataviz/structures/Array.h"

class BubbleSort : public Algorithme {
private:
    Array* tableau;

public:
    explicit BubbleSort(Array* tableau);

    void executer() override;
};
