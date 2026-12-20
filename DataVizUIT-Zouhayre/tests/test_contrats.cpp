#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/Sommet.h"
#include "dataviz/structures/Arete.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

int nombreTests = 0;
int nombreErreurs = 0;

// =====================================================
// Fonction de verification
// =====================================================

void verifier(bool condition, const std::string& message) {

    ++nombreTests;

    if (condition) {
        std::cout << "[PASS] " << message << '\n';
    }
    else {
        std::cout << "[FAIL] " << message << '\n';
        ++nombreErreurs;
    }
}

// =====================================================
// Programme principal
// =====================================================

int main() {

    // =================================================
    // TEST 1 : Retour des operations de l'ABR
    // =================================================

    std::cout << "\n===== TEST 1 : ABR =====\n";

    BinarySearchTree arbre;

    verifier(
        arbre.inserer(50),
        "Insertion de 50"
    );

    verifier(
        arbre.inserer(30),
        "Insertion de 30"
    );

    verifier(
        arbre.inserer(70),
        "Insertion de 70"
    );

    verifier(
        !arbre.inserer(30),
        "Refus du doublon 30"
    );

    verifier(
        arbre.getTaille() == 3,
        "Taille correcte apres doublon"
    );

    verifier(
        !arbre.supprimer(100),
        "Refus suppression valeur inexistante"
    );

    verifier(
        arbre.supprimer(50),
        "Suppression de la racine"
    );

    verifier(
        arbre.getTaille() == 2,
        "Taille apres suppression"
    );

    verifier(
        arbre.parcoursInfixe() ==
        std::vector<int>{30, 70},
        "Parcours infixe apres suppression"
    );

    // =================================================
    // TEST 2 : Creation automatique des sommets
    // =================================================

    std::cout
        << "\n===== TEST 2 : CREATION SOMMETS =====\n";

    Graph graphe;

    verifier(
        graphe.ajouterSommet(1),
        "Creation sommet avec ID uniquement"
    );

    verifier(
        graphe.ajouterSommet(2, "B", 100, 200),
        "Creation sommet avec nom personnalise"
    );

    verifier(
        graphe.ajouterSommet(3, "C"),
        "Creation sommet C"
    );

    const Sommet* sommet1 =
        graphe.rechercherSommet(1);

    verifier(
        sommet1 != nullptr &&
        sommet1->getNom() == "1",
        "Generation automatique du nom"
    );

    verifier(
        !graphe.ajouterSommet(1),
        "Refus identifiant duplique"
    );

    // =================================================
    // TEST 3 : Deplacement des sommets
    // =================================================

    std::cout
        << "\n===== TEST 3 : DEPLACEMENT =====\n";

    verifier(
        graphe.deplacerSommet(1, 350, 450),
        "Deplacement du sommet 1"
    );

    verifier(
        sommet1 != nullptr &&
        sommet1->getX() == 350 &&
        sommet1->getY() == 450,
        "Verification des nouvelles coordonnees"
    );

    verifier(
        !graphe.deplacerSommet(99, 200, 300),
        "Refus deplacement sommet inexistant"
    );

    verifier(
        !graphe.deplacerSommet(
            1,
            std::numeric_limits<float>::infinity(),
            200
        ),
        "Refus coordonnee Infinity"
    );

    verifier(
        !graphe.deplacerSommet(
            1,
            100,
            std::numeric_limits<float>::quiet_NaN()
        ),
        "Refus coordonnee NaN"
    );

    verifier(
        sommet1 != nullptr &&
        sommet1->getX() == 350 &&
        sommet1->getY() == 450,
        "Position conservee apres erreur"
    );

    // =================================================
    // TEST 4 : Poids decimaux
    // =================================================

    std::cout
        << "\n===== TEST 4 : POIDS DECIMAUX =====\n";

    verifier(
        graphe.ajouterArete(1, 2, 2.5f),
        "Ajout arete avec poids 2.5"
    );

    verifier(
        !graphe.getAretes().empty() &&
        graphe.getAretes()[0]->getPoids() == 2.5f,
        "Conservation du poids decimal"
    );

    verifier(
        graphe.ajouterArete(2, 3, 0.0f),
        "Acceptation du poids zero"
    );

    verifier(
        !graphe.ajouterArete(3, 1, -1.5f),
        "Refus poids decimal negatif"
    );

    // =================================================
    // TEST 5 : Pointeurs nuls
    // =================================================

    std::cout
        << "\n===== TEST 5 : POINTEURS NULS =====\n";

    Sommet a(10, "A");
    Sommet b(20, "B");

    bool sourceNulleRefusee = false;

    try {
        Arete arete(nullptr, &b, 5.0f);
    }
    catch (const std::invalid_argument&) {
        sourceNulleRefusee = true;
    }

    verifier(
        sourceNulleRefusee,
        "Refus source nulle"
    );

    bool destinationNulleRefusee = false;

    try {
        Arete arete(&a, nullptr, 5.0f);
    }
    catch (const std::invalid_argument&) {
        destinationNulleRefusee = true;
    }

    verifier(
        destinationNulleRefusee,
        "Refus destination nulle"
    );

    // =================================================
    // TEST 6 : Sommet isole
    // =================================================

    std::cout
        << "\n===== TEST 6 : SOMMET ISOLE =====\n";

    verifier(
        graphe.ajouterSommet(4, "D"),
        "Creation du sommet isole D"
    );

    verifier(
        graphe.obtenirVoisins(4).empty(),
        "Sommet isole sans voisins"
    );

    verifier(
        graphe.supprimerSommet(4),
        "Suppression du sommet isole"
    );

    verifier(
        graphe.getNombreAretes() == 2,
        "Conservation des autres aretes"
    );

    // =================================================
    // TEST 7 : Lecture seule
    // =================================================

    std::cout
        << "\n===== TEST 7 : LECTURE SEULE =====\n";

    const Graph& grapheConst = graphe;

    static_assert(
        std::is_same_v<
            decltype(grapheConst.rechercherSommet(1)),
            const Sommet*
        >,
        "La recherche const doit retourner const Sommet*"
    );

    verifier(
        grapheConst.rechercherSommet(1) != nullptr,
        "Recherche dans un graphe constant"
    );

    verifier(
        grapheConst.rechercherSommet(99) == nullptr,
        "Recherche sommet inexistant"
    );

    // =================================================
    // TEST 8 : Reutilisation apres vider
    // =================================================

    std::cout
        << "\n===== TEST 8 : REINITIALISATION =====\n";

    arbre.vider();
    graphe.vider();

    verifier(
        arbre.estVide(),
        "Arbre vide"
    );

    verifier(
        graphe.estVide(),
        "Graphe vide"
    );

    verifier(
        graphe.getNombreAretes() == 0,
        "Toutes les aretes supprimees"
    );

    verifier(
        arbre.inserer(100),
        "Reutilisation de l'arbre"
    );

    verifier(
        graphe.ajouterSommet(1, "Nouveau"),
        "Reutilisation du graphe"
    );

    // =================================================
    // RESULTAT FINAL
    // =================================================

    std::cout
        << "\n=====================================\n";

    std::cout
        << "       RESULTAT FINAL DES TESTS\n";

    std::cout
        << "=====================================\n";

    std::cout
        << "Total   : " << nombreTests << '\n';

    std::cout
        << "Reussis : "
        << nombreTests - nombreErreurs << '\n';

    std::cout
        << "Echecs  : " << nombreErreurs << '\n';

    if (nombreErreurs == 0) {

        std::cout
            << "\nTous les tests sont passes !\n";

        return 0;
    }

    std::cout
        << "\nDes erreurs ont ete detectees.\n";

    return 1;
}