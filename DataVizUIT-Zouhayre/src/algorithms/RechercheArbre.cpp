#include "dataviz/algorithms/RechercheArbre.h"

#include <string>

RechercheArbre::RechercheArbre(const BinarySearchTree& arbre, int cible)
    : arbre(arbre), cible(cible) {
}

void RechercheArbre::executer() {
    etapes.clear();

    const auto chemin = arbre.cheminRecherche(cible);
    const std::string texteCible = std::to_string(cible);

    for (std::size_t i = 0; i < chemin.size(); ++i) {
        const int valeur = chemin[i];
        const std::string texteValeur = std::to_string(valeur);

        if (valeur == cible) {
            etapes.emplace_back(
                TypeEtape::VISITER,
                valeur,
                texteCible + " trouvé."
            );
            return;
        }

        const bool allerAGauche = cible < valeur;
        const std::string comparaison =
            texteCible + (allerAGauche ? " < " : " > ") + texteValeur;

        std::string description;

        if (i + 1 == chemin.size()) {
            description = comparaison
                + (allerAGauche ? " : branche gauche vide. " : " : branche droite vide. ")
                + texteCible + " absent.";
        } else {
            description = comparaison
                + (allerAGauche ? " : aller à gauche." : " : aller à droite.");
        }

        etapes.emplace_back(TypeEtape::COMPARER, valeur, description);
    }
}