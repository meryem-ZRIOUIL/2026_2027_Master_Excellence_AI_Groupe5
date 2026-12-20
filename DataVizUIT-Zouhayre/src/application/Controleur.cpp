#include "dataviz/application/Controleur.h"

#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"

#include <stdexcept>
#include <utility>

// =====================================================
// 1. Gestion de la structure active
// =====================================================

void Controleur::definirStructure(
    std::unique_ptr<StructureDonnees> structure
) {

    if (!structure) {
        throw std::invalid_argument(
            "La structure ne peut pas etre nulle."
        );
    }

    reinitialiserApresModification();

    structureActive = std::move(structure);
}

const StructureDonnees*
Controleur::obtenirStructure() const {

    return structureActive.get();
}

// =====================================================
// 2. Reinitialisation apres modification
// =====================================================

void Controleur::reinitialiserApresModification() {

    moteurAnimation.chargerEtapes({});

    gestionnaireAlgorithmes.reinitialiser();

    afficherEtapeCourante = false;

    visualiseur.reinitialiserSurlignage();
}

// =====================================================
// 3. Insertion dans l'arbre
// =====================================================

bool Controleur::insererDansArbre(int valeur) {

    auto* arbre = dynamic_cast<BinarySearchTree*>(
        structureActive.get()
    );

    if (!arbre || !arbre->inserer(valeur)) {
        return false;
    }

    reinitialiserApresModification();

    return true;
}

// =====================================================
// 4. Suppression dans l'arbre
// =====================================================

bool Controleur::supprimerDansArbre(int valeur) {

    auto* arbre = dynamic_cast<BinarySearchTree*>(
        structureActive.get()
    );

    if (!arbre || !arbre->supprimer(valeur)) {
        return false;
    }

    reinitialiserApresModification();

    return true;
}

// =====================================================
// 5. Recherche animee dans l'arbre
// =====================================================

bool Controleur::rechercherDansArbre(int valeur) {

    const auto* arbre =
        dynamic_cast<const BinarySearchTree*>(
            structureActive.get()
        );

    if (!arbre) {
        return false;
    }

    // Generer les etapes de recherche
    // meme lorsque la valeur est absente

    gestionnaireAlgorithmes.executerRecherche(
        *arbre,
        valeur
    );

    chargerAnimationCourante();

    return true;
}

// =====================================================
// 6. Parcours infixe
// =====================================================

std::vector<int>
Controleur::obtenirParcoursInfixe() const {

    const auto* arbre =
        dynamic_cast<const BinarySearchTree*>(
            structureActive.get()
        );

    if (!arbre) {
        return {};
    }

    return arbre->parcoursInfixe();
}

// =====================================================
// 7. Parcours prefixe
// =====================================================

std::vector<int>
Controleur::obtenirParcoursPrefixe() const {

    const auto* arbre =
        dynamic_cast<const BinarySearchTree*>(
            structureActive.get()
        );

    if (!arbre) {
        return {};
    }

    return arbre->parcoursPrefixe();
}

// =====================================================
// 8. Parcours postfixe
// =====================================================

std::vector<int>
Controleur::obtenirParcoursPostfixe() const {

    const auto* arbre =
        dynamic_cast<const BinarySearchTree*>(
            structureActive.get()
        );

    if (!arbre) {
        return {};
    }

    return arbre->parcoursPostfixe();
}

// =====================================================
// 9. Ajout d'un sommet
// =====================================================

bool Controleur::ajouterSommet(
    int id,
    const std::string& nom
) {

    auto* graphe = dynamic_cast<Graph*>(
        structureActive.get()
    );

    if (!graphe || !graphe->ajouterSommet(id, nom)) {
        return false;
    }

    reinitialiserApresModification();

    return true;
}

// =====================================================
// 10. Suppression d'un sommet
// =====================================================

bool Controleur::supprimerSommet(int id) {

    auto* graphe = dynamic_cast<Graph*>(
        structureActive.get()
    );

    if (!graphe || !graphe->supprimerSommet(id)) {
        return false;
    }

    reinitialiserApresModification();

    return true;
}

// =====================================================
// 11. Ajout d'une arete
// =====================================================

bool Controleur::ajouterArete(
    int source,
    int destination,
    float poids
) {

    auto* graphe = dynamic_cast<Graph*>(
        structureActive.get()
    );

    if (!graphe ||
        !graphe->ajouterArete(
            source,
            destination,
            poids
        )) {

        return false;
    }

    reinitialiserApresModification();

    return true;
}

// =====================================================
// 12. Suppression d'une arete
// =====================================================

bool Controleur::supprimerArete(
    int source,
    int destination
) {

    auto* graphe = dynamic_cast<Graph*>(
        structureActive.get()
    );

    if (!graphe ||
        !graphe->supprimerArete(
            source,
            destination
        )) {

        return false;
    }

    reinitialiserApresModification();

    return true;
}

// =====================================================
// 13. Execution d'un algorithme
// =====================================================

void Controleur::executerAlgorithme(
    const std::string& nom
) {

    if (!structureActive) {

        throw std::logic_error(
            "Aucune structure active."
        );
    }

    reinitialiserApresModification();

    gestionnaireAlgorithmes.executer(
        nom,
        *structureActive
    );

    chargerAnimationCourante();
}

// =====================================================
// 14. Chargement des etapes d'animation
// =====================================================

void Controleur::chargerAnimationCourante() {

    visualiseur.reinitialiserSurlignage();

    moteurAnimation.chargerEtapes(
        gestionnaireAlgorithmes.obtenirEtapes()
    );

    const auto* etape =
        moteurAnimation.obtenirEtapeCourante();

    afficherEtapeCourante = (etape != nullptr);

    if (etape) {
        etape->appliquer(visualiseur);
    }
}

// =====================================================
// 15. Demarrage de l'animation
// =====================================================

void Controleur::demarrerAnimation() {

    if (moteurAnimation.obtenirEtapeCourante()) {
        afficherEtapeCourante = true;
    }

    moteurAnimation.demarrer();
}

// =====================================================
// 16. Pause
// =====================================================

void Controleur::mettreEnPause() {

    moteurAnimation.mettreEnPause();
}

// =====================================================
// 17. Etape suivante
// =====================================================

void Controleur::etapeSuivante() {

    if (!afficherEtapeCourante) {
        return;
    }

    moteurAnimation.etapeSuivante();

    const auto* etape =
        moteurAnimation.obtenirEtapeCourante();

    if (etape) {

        etape->appliquer(visualiseur);
    }
    else {

        afficherEtapeCourante = false;

        visualiseur.reinitialiserSurlignage();
    }
}

// =====================================================
// 18. Arret de l'animation
// =====================================================

void Controleur::arreterAnimation() {

    moteurAnimation.arreter();

    afficherEtapeCourante = false;

    visualiseur.reinitialiserSurlignage();
}

// =====================================================
// 19. Reglage de la vitesse
// =====================================================

void Controleur::reglerVitesse(float vitesse) {

    moteurAnimation.reglerVitesse(vitesse);
}

// =====================================================
// 20. Actualisation de l'animation
// =====================================================

void Controleur::actualiser(float deltaTemps) {

    moteurAnimation.actualiser(deltaTemps);

    visualiseur.actualiser(deltaTemps);

    if (!afficherEtapeCourante) {
        return;
    }

    const auto* etape =
        moteurAnimation.obtenirEtapeCourante();

    if (etape) {

        etape->appliquer(visualiseur);
    }
    else {

        afficherEtapeCourante = false;

        visualiseur.reinitialiserSurlignage();
    }
}

// =====================================================
// 21. Dessin de la structure active
// =====================================================

void Controleur::dessinerDansVue(
    sf::RenderTarget& cible
) {

    if (const auto* arbre =
        dynamic_cast<const BinarySearchTree*>(
            structureActive.get()
        )) {

        visualiseur.dessinerArbre(
            cible,
            *arbre
        );
    }

    else if (const auto* graphe =
        dynamic_cast<const Graph*>(
            structureActive.get()
        )) {

        visualiseur.dessinerGraphe(
            cible,
            *graphe
        );
    }
}

// =====================================================
// 22. Gestion de la zone de dessin
// =====================================================

void Controleur::dessiner(
    sf::RenderTarget& cible
) {

    if (!structureActive) {
        return;
    }

    const auto dimensions = cible.getSize();

    const float largeur =
        static_cast<float>(dimensions.x);

    const float hauteur =
        static_cast<float>(dimensions.y);

    const float x = 275.0f;
    const float y = 170.0f;

    const float largeurZone =
        largeur - x - 305.0f;

    const float hauteurZone =
        hauteur - y - 181.0f;

    if (largeurZone <= 0.0f ||
        hauteurZone <= 0.0f) {

        return;
    }

    const sf::View ancienneVue = cible.getView();

    sf::View vue(
        sf::FloatRect(
            {0.0f, 0.0f},
            {largeur, hauteur}
        )
    );

    vue.setViewport(
        sf::FloatRect(
            {
                x / largeur,
                y / hauteur
            },
            {
                largeurZone / largeur,
                hauteurZone / hauteur
            }
        )
    );

    cible.setView(vue);

    dessinerDansVue(cible);

    cible.setView(ancienneVue);
}

// =====================================================
// 23. Acces au visualiseur
// =====================================================

Visualiseur& Controleur::obtenirVisualiseur() {

    return visualiseur;
}

// =====================================================
// 24. Acces au moteur d'animation
// =====================================================

MoteurAnimation& Controleur::obtenirMoteurAnimation() {

    return moteurAnimation;
}