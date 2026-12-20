#include "dataviz/algorithms/GestionnaireAlgorithmes.h"

#include "dataviz/algorithms/BFS.h"
#include "dataviz/algorithms/BubbleSort.h"
#include "dataviz/algorithms/DFS.h"
#include "dataviz/algorithms/Dijkstra.h"
#include "dataviz/algorithms/RechercheArbre.h"

#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"

#include <memory>
#include <stdexcept>
#include <string>

namespace {

class ParcoursInfixe final : public Algorithme {
public:
    explicit ParcoursInfixe(const BinarySearchTree& arbre)
        : arbre(arbre) {
    }

    void executer() override {
        etapes.clear();

        const auto valeurs = arbre.parcoursInfixe();
        etapes.reserve(valeurs.size());

        for (int valeur : valeurs) {
            etapes.emplace_back(
                TypeEtape::VISITER,
                valeur,
                "Visite de " + std::to_string(valeur) + "."
            );
        }
    }

private:
    const BinarySearchTree& arbre;
};

} // namespace

void GestionnaireAlgorithmes::executer(
    const std::string& nom,
    StructureDonnees& structure
) {
    algorithmeCourant.reset();

    if (nom == "ParcoursInfixe") {
        const auto* arbre = dynamic_cast<const BinarySearchTree*>(&structure);

        if (!arbre) {
            throw std::invalid_argument(
                "ParcoursInfixe necessite un BinarySearchTree."
            );
        }

        algorithmeCourant = std::make_unique<ParcoursInfixe>(*arbre);
    }
    else if (nom == "BFS") {
        auto* graphe = dynamic_cast<Graph*>(&structure);

        if (!graphe) {
            throw std::invalid_argument("BFS necessite un Graph.");
        }

        algorithmeCourant = std::make_unique<BFS>(graphe);
    }
    else if (nom == "DFS") {
        auto* graphe = dynamic_cast<Graph*>(&structure);

        if (!graphe) {
            throw std::invalid_argument("DFS necessite un Graph.");
        }

        algorithmeCourant = std::make_unique<DFS>(graphe);
    }
    else if (nom == "Dijkstra") {
        auto* graphe = dynamic_cast<Graph*>(&structure);

        if (!graphe || graphe->estVide()) {
            throw std::invalid_argument(
                "Dijkstra necessite un Graph non vide."
            );
        }

        const int source = graphe->getSommets().front()->getId();
        algorithmeCourant = std::make_unique<Dijkstra>(graphe, source);
    }
    else if (nom == "BubbleSort") {
        auto* tableau = dynamic_cast<Array*>(&structure);

        if (!tableau) {
            throw std::invalid_argument("BubbleSort necessite un Array.");
        }

        algorithmeCourant = std::make_unique<BubbleSort>(tableau);
    }
    else {
        throw std::invalid_argument("Algorithme inconnu : " + nom);
    }

    algorithmeCourant->executer();
}

void GestionnaireAlgorithmes::executerRecherche(
    const BinarySearchTree& arbre,
    int valeur
) {
    algorithmeCourant = std::make_unique<RechercheArbre>(arbre, valeur);
    algorithmeCourant->executer();
}

const std::vector<EtapeAnimation>&
GestionnaireAlgorithmes::obtenirEtapes() const {
    if (!algorithmeCourant) {
        static const std::vector<EtapeAnimation> etapesVides;
        return etapesVides;
    }

    return algorithmeCourant->obtenirEtapes();
}

void GestionnaireAlgorithmes::reinitialiser() {
    algorithmeCourant.reset();
}