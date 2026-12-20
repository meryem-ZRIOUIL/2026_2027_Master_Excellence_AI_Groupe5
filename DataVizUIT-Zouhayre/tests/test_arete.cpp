
#include <iostream>
#include <stdexcept>
#include "dataviz/structures/Arete.h"

int main() {
    Sommet A(1, "A");
    Sommet B(2, "B");

    std::cout << "===== TEST 1 : CONSTRUCTEUR =====\n";

    try {
        Arete arete(&A, &B, 5.0f);

        std::cout << "Creation avec poids 5 : OK\n";
        std::cout << "Poids : " << arete.getPoids() << '\n';

    } catch (const std::invalid_argument& e) {
        std::cout << "Erreur : " << e.what() << '\n';
    }

    try {
        Arete areteNegative(&A, &B, -5.0f);
        std::cout << "Creation avec poids negatif : ACCEPTE\n";

    } catch (const std::invalid_argument& e) {
        std::cout << "Creation avec poids negatif : REFUSE\n";
    }

    std::cout << "\n===== TEST 2 : SETPOIDS =====\n";

    Arete arete(&A, &B, 2.0f);

    try {
        arete.setPoids(10.0f);
        std::cout << "Modification vers 10 : OK\n";
        std::cout << "Nouveau poids : " << arete.getPoids() << '\n';

    } catch (const std::invalid_argument& e) {
        std::cout << "Erreur : " << e.what() << '\n';
    }

    try {
        arete.setPoids(-3.0f);
        std::cout << "Modification vers -3 : ACCEPTEE\n";

    } catch (const std::invalid_argument& e) {
        std::cout << "Modification vers -3 : REFUSEE\n";
    }

    std::cout << "Poids final : " << arete.getPoids() << '\n';

    return 0;
}
