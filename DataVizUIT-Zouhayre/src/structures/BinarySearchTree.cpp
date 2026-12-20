#include "dataviz/structures/BinarySearchTree.h"

#include <utility>

// =====================================================
// 1. Recherche du lien vers un noeud
// =====================================================

std::unique_ptr<NoeudArbre>&
BinarySearchTree::trouverLien(int valeur) {

    auto* lien = &racine;

    while (*lien && (*lien)->valeur != valeur) {

        if (valeur < (*lien)->valeur) {
            lien = &(*lien)->gauche;
        }
        else {
            lien = &(*lien)->droite;
        }
    }

    return *lien;
}

// =====================================================
// 2. Insertion
// =====================================================

bool BinarySearchTree::inserer(int valeur) {

    auto& lien = trouverLien(valeur);

    // Refuser les doublons
    if (lien) {
        return false;
    }

    // Creation du nouveau noeud
    lien = std::make_unique<NoeudArbre>(valeur);

    ++taille;

    return true;
}

// =====================================================
// 3. Suppression
// =====================================================

bool BinarySearchTree::supprimer(int valeur) {

    auto& lien = trouverLien(valeur);

    // Valeur inexistante
    if (!lien) {
        return false;
    }

    // Cas 1 : noeud avec deux enfants
    if (lien->gauche && lien->droite) {

        // Chercher le minimum du sous-arbre droit
        auto* suivant = &lien->droite;

        while ((*suivant)->gauche) {
            suivant = &(*suivant)->gauche;
        }

        // Recuperer le successeur
        auto ancien = std::move(*suivant);

        // Remplacer la valeur du noeud
        lien->valeur = ancien->valeur;

        // Reconnecter le sous-arbre droit du successeur
        *suivant = std::move(ancien->droite);
    }

    // Cas 2 et 3 : feuille ou noeud avec un seul enfant
    else {

        auto ancien = std::move(lien);

        if (ancien->gauche) {
            lien = std::move(ancien->gauche);
        }
        else {
            lien = std::move(ancien->droite);
        }
    }

    --taille;

    return true;
}

// =====================================================
// 4. Recherche d'une valeur
// =====================================================

bool BinarySearchTree::rechercher(int valeur) const {

    const auto* noeud = getRacine();

    while (noeud) {

        if (valeur == noeud->valeur) {
            return true;
        }

        if (valeur < noeud->valeur) {
            noeud = noeud->getGauche();
        }
        else {
            noeud = noeud->getDroite();
        }
    }

    return false;
}

// =====================================================
// 5. Chemin de recherche pour la visualisation
// =====================================================

std::vector<int>
BinarySearchTree::cheminRecherche(int valeur) const {

    std::vector<int> chemin;

    const auto* noeud = getRacine();

    while (noeud) {

        chemin.push_back(noeud->valeur);

        if (valeur == noeud->valeur) {
            break;
        }

        if (valeur < noeud->valeur) {
            noeud = noeud->getGauche();
        }
        else {
            noeud = noeud->getDroite();
        }
    }

    return chemin;
}

// =====================================================
// 6. Methode recursive des parcours
// =====================================================

void BinarySearchTree::parcourir(
    const NoeudArbre* noeud,
    Ordre ordre,
    std::vector<int>& resultat
) {

    if (!noeud) {
        return;
    }

    // Prefixe : racine, gauche, droite
    if (ordre == Ordre::Prefixe) {
        resultat.push_back(noeud->valeur);
    }

    // Parcourir le sous-arbre gauche
    parcourir(
        noeud->getGauche(),
        ordre,
        resultat
    );

    // Infixe : gauche, racine, droite
    if (ordre == Ordre::Infixe) {
        resultat.push_back(noeud->valeur);
    }

    // Parcourir le sous-arbre droit
    parcourir(
        noeud->getDroite(),
        ordre,
        resultat
    );

    // Postfixe : gauche, droite, racine
    if (ordre == Ordre::Postfixe) {
        resultat.push_back(noeud->valeur);
    }
}

// =====================================================
// 7. Parcours infixe
// =====================================================

std::vector<int>
BinarySearchTree::parcoursInfixe() const {

    std::vector<int> resultat;

    parcourir(
        getRacine(),
        Ordre::Infixe,
        resultat
    );

    return resultat;
}

// =====================================================
// 8. Parcours prefixe
// =====================================================

std::vector<int>
BinarySearchTree::parcoursPrefixe() const {

    std::vector<int> resultat;

    parcourir(
        getRacine(),
        Ordre::Prefixe,
        resultat
    );

    return resultat;
}

// =====================================================
// 9. Parcours postfixe
// =====================================================

std::vector<int>
BinarySearchTree::parcoursPostfixe() const {

    std::vector<int> resultat;

    parcourir(
        getRacine(),
        Ordre::Postfixe,
        resultat
    );

    return resultat;
}

// =====================================================
// 10. Acces a la racine
// =====================================================

const NoeudArbre*
BinarySearchTree::getRacine() const {

    return racine.get();
}

// =====================================================
// 11. Vider l'arbre
// =====================================================

void BinarySearchTree::vider() {

    racine.reset();

    taille = 0;
}