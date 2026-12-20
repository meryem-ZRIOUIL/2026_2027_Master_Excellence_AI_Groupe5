#include "dataviz/structures/BinarySearchTree.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

void verifier(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "[FAIL] " << message << '\n';
        std::exit(EXIT_FAILURE);
    }

    std::cout << "[PASS] " << message << '\n';
}

void afficherRecherche(const BinarySearchTree& arbre, int valeur) {
    const std::vector<int> chemin = arbre.cheminRecherche(valeur);

    std::cout << "Recherche de " << valeur << " : ";

    for (std::size_t i = 0; i < chemin.size(); ++i) {
        if (i > 0) {
            std::cout << " -> ";
        }
        std::cout << chemin[i];
    }

    std::cout << (arbre.rechercher(valeur) ? " (trouve)\n" : " (absent)\n");
}

int main() {
    BinarySearchTree arbre;

    std::cout << "\n===== TEST 1 : ARBRE VIDE =====\n";

    verifier(arbre.estVide(), "Arbre vide");
    verifier(arbre.getTaille() == 0, "Taille initiale = 0");
    verifier(!arbre.rechercher(10), "Recherche dans un arbre vide");
    verifier(arbre.cheminRecherche(10).empty(), "Chemin vide sans racine");

    std::cout << "\n===== TEST 2 : INSERTION =====\n";

    for (int valeur : {50, 30, 70, 20, 40, 60, 80}) {
        arbre.inserer(valeur);
    }

    verifier(arbre.getTaille() == 7, "Insertion de 7 elements");

    arbre.inserer(30);
    verifier(arbre.getTaille() == 7, "Refus du doublon 30");

    std::cout << "\n===== TEST 3 : RECHERCHE ET CHEMIN =====\n";

    verifier(arbre.rechercher(40), "40 existe");
    verifier(!arbre.rechercher(45), "45 est absent");
    verifier(!arbre.rechercher(99), "99 est absent");

    verifier(
        arbre.cheminRecherche(50) == std::vector<int>{50},
        "Recherche de la racine en une comparaison"
    );

    const std::vector<int> cheminAttendu = {50, 30, 40};

    verifier(arbre.cheminRecherche(40) == cheminAttendu, "Chemin vers 40");
    verifier(arbre.cheminRecherche(45) == cheminAttendu, "Chemin vers 45");

    afficherRecherche(arbre, 40);
    afficherRecherche(arbre, 45);

    std::cout << "\n===== TEST 4 : PARCOURS =====\n";

    verifier(
        arbre.parcoursInfixe() == std::vector<int>{20, 30, 40, 50, 60, 70, 80},
        "Parcours infixe"
    );

    verifier(
        arbre.parcoursPrefixe() == std::vector<int>{50, 30, 20, 40, 70, 60, 80},
        "Parcours prefixe"
    );

    verifier(
        arbre.parcoursPostfixe() == std::vector<int>{20, 40, 30, 60, 80, 70, 50},
        "Parcours postfixe"
    );

    std::cout << "\n===== TEST 5 : SUPPRESSION =====\n";

    arbre.supprimer(20);
    verifier(!arbre.rechercher(20), "Suppression d'une feuille");

    arbre.supprimer(30);
    verifier(!arbre.rechercher(30), "Suppression d'un noeud");

    arbre.supprimer(50);
    verifier(!arbre.rechercher(50), "Suppression de la racine");
    verifier(arbre.getTaille() == 4, "Taille apres suppressions");

    std::cout << "\n===== TEST 6 : SUPPRESSION INEXISTANTE =====\n";

    arbre.supprimer(999);
    verifier(arbre.getTaille() == 4, "Taille inchangee");

    std::cout << "\n===== TEST 7 : VIDER =====\n";

    arbre.vider();
    verifier(arbre.estVide(), "Arbre vide apres vider");
    verifier(arbre.getTaille() == 0, "Taille apres vider");

    std::cout << "\n===== TEST 8 : ENFANT DROIT =====\n";

    for (int valeur : {50, 30, 40}) {
        arbre.inserer(valeur);
    }

    arbre.supprimer(30);
    verifier(
        arbre.parcoursInfixe() == std::vector<int>{40, 50},
        "Suppression avec un enfant droit"
    );

    std::cout << "\n===== TEST 9 : ENFANT GAUCHE =====\n";

    arbre.vider();

    for (int valeur : {50, 70, 60}) {
        arbre.inserer(valeur);
    }

    arbre.supprimer(70);
    verifier(
        arbre.parcoursInfixe() == std::vector<int>{50, 60},
        "Suppression avec un enfant gauche"
    );

    std::cout << "\n===== TEST 10 : DEUX ENFANTS =====\n";

    arbre.vider();

    for (int valeur : {50, 30, 70, 20, 40, 60, 80}) {
        arbre.inserer(valeur);
    }

    arbre.supprimer(30);
    verifier(
        arbre.parcoursInfixe() == std::vector<int>{20, 40, 50, 60, 70, 80},
        "Suppression d'un noeud avec deux enfants"
    );

    std::cout << "\nTous les tests sont passes.\n";
    return 0;
}