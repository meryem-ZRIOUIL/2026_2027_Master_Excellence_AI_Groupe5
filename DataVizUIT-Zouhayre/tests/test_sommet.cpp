
#include <iostream>
#include "dataviz/structures/Sommet.h"

int main() {
    Sommet sommet(1, "Kenitra", 100.0f, 200.0f);

    std::cout << "ID : " << sommet.getId() << '\n';
    std::cout << "Nom : " << sommet.getNom() << '\n';
    std::cout << "Position X : " << sommet.getX() << '\n';
    std::cout << "Position Y : " << sommet.getY() << '\n';

    sommet.setNom("Rabat");
    sommet.setPosition(150.0f, 250.0f);

    std::cout << "\nApres modification :\n";
    std::cout << "Nom : " << sommet.getNom() << '\n';
    std::cout << "Position X : " << sommet.getX() << '\n';
    std::cout << "Position Y : " << sommet.getY() << '\n';

    return 0;
}
