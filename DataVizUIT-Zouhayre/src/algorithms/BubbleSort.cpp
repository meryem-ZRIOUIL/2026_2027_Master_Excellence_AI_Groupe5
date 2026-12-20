
#include "dataviz/algorithms/BubbleSort.h"

#include <stdexcept>
#include <string>

BubbleSort::BubbleSort(Array* tableau)
    : tableau(tableau) {
}

void BubbleSort::executer() {
    etapes.clear();

    if (tableau == nullptr) {
        throw std::invalid_argument("Le tableau ne peut pas etre null.");
    }

    int n = tableau->getTaille();

    for (int i = 0; i < n - 1; ++i) {
        bool echangeEffectue = false;

        for (int j = 0; j < n - i - 1; ++j) {

            int gauche = tableau->obtenir(j);
            int droite = tableau->obtenir(j + 1);

            etapes.emplace_back(
                TypeEtape::COMPARER,
                j,
                "Comparaison des positions " +
                std::to_string(j) + " et " +
                std::to_string(j + 1)
            );

            if (gauche > droite) {

                tableau->echanger(j, j + 1);

                etapes.emplace_back(
                    TypeEtape::ECHANGER,
                    j,
                    "Echange des positions " +
                    std::to_string(j) + " et " +
                    std::to_string(j + 1)
                );

                echangeEffectue = true;
            }
        }

        if (!echangeEffectue) {
            break;
        }
    }
}
