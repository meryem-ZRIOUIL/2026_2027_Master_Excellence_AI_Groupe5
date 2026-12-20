#include "dataviz/algorithms/BubbleSort.h"

#include <iostream>

int main()
{
    Array tableau;

    tableau.inserer(0, 5);
    tableau.inserer(1, 3);
    tableau.inserer(2, 8);
    tableau.inserer(3, 1);

    std::cout << "\n===== BUBBLE SORT TEST =====\n";

    std::cout << "Initial array: ";
    tableau.afficher();

    BubbleSort tri;
    tri.trier(tableau);

    std::cout << "\n===== EXECUTION STEPS =====\n";

    int numero = 1;

    for (const auto& etape : tri.getEtapes())
    {
        std::cout << "Step " << numero++
                  << ": Compare " << etape.valeur1
                  << " and " << etape.valeur2;

        if (etape.echange)
            std::cout << " -> SWAP";
        else
            std::cout << " -> NO SWAP";

        std::cout << '\n';
    }

    std::cout << "\n===== FINAL RESULT =====\n";
    tableau.afficher();

    std::cout << "\nTotal steps: " << tri.getEtapes().size() << '\n';

    return 0;
}
