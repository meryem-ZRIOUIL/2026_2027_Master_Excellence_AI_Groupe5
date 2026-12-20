#include "dataviz/algorithms/BubbleSort.h"

void BubbleSort::trier(Array& tableau)
{
    viderEtapes();

    int n = tableau.getTaille();

    for (int i = 0; i < n - 1; i++)
    {
        bool echangeEffectue = false;

        for (int j = 0; j < n - i - 1; j++)
        {
            int valeur1 = tableau.obtenir(j);
            int valeur2 = tableau.obtenir(j + 1);

            bool doitEchanger = valeur1 > valeur2;

            if (doitEchanger)
            {
                tableau.echanger(j, j + 1);
                echangeEffectue = true;
            }

            // Save the complete array state after this comparison
            std::vector<int> etat;

            for (int k = 0; k < tableau.getTaille(); k++)
                etat.push_back(tableau.obtenir(k));

            // Record the execution step
            etapes.push_back({
                j,
                j + 1,
                valeur1,
                valeur2,
                doitEchanger,
                etat
            });
        }

        if (!echangeEffectue)
            break;
    }
}

const std::vector<EtapeExecution>& BubbleSort::getEtapes() const
{
    return etapes;
}

void BubbleSort::viderEtapes()
{
    etapes.clear();
}
