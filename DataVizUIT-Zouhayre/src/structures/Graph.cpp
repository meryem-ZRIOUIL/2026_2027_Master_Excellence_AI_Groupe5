#include "dataviz/structures/Graph.h"

#include <algorithm>
#include <cmath>

// =====================================================
// 1. Ajouter un sommet avec un nom personnalise
// =====================================================

bool Graph::ajouterSommet(
    int id,
    const std::string& nom,
    float x,
    float y
) {

    // Refuser les identifiants dupliques
    if (rechercherSommet(id) != nullptr) {
        return false;
    }

    // Creation du sommet
    sommets.push_back(
        std::make_unique<Sommet>(
            id,
            nom,
            x,
            y
        )
    );

    ++taille;

    return true;
}

// =====================================================
// 2. Ajouter un sommet avec un nom automatique
// =====================================================

bool Graph::ajouterSommet(
    int id,
    float x,
    float y
) {

    return ajouterSommet(
        id,
        std::to_string(id),
        x,
        y
    );
}

// =====================================================
// 3. Recherche d'un sommet
// =====================================================

Sommet* Graph::rechercherSommet(int id) {

    for (auto& sommet : sommets) {

        if (sommet->getId() == id) {
            return sommet.get();
        }
    }

    return nullptr;
}

// =====================================================
// 4. Recherche en lecture seule
// =====================================================

const Sommet* Graph::rechercherSommet(int id) const {

    for (const auto& sommet : sommets) {

        if (sommet->getId() == id) {
            return sommet.get();
        }
    }

    return nullptr;
}

// =====================================================
// 5. Deplacement d'un sommet
// =====================================================

bool Graph::deplacerSommet(
    int id,
    float x,
    float y
) {

    Sommet* sommet = rechercherSommet(id);

    // Verifier l'existence du sommet
    // et la validite des coordonnees
    if (!sommet ||
        !std::isfinite(x) ||
        !std::isfinite(y)) {

        return false;
    }

    sommet->setPosition(x, y);

    return true;
}

// =====================================================
// 6. Suppression d'un sommet
// =====================================================

bool Graph::supprimerSommet(int id) {

    auto sommet = std::find_if(

        sommets.begin(),
        sommets.end(),

        [id](const std::unique_ptr<Sommet>& s) {
            return s->getId() == id;
        }
    );

    // Sommet inexistant
    if (sommet == sommets.end()) {
        return false;
    }

    Sommet* cible = sommet->get();

    // Supprimer toutes les aretes incidentes
    aretes.erase(

        std::remove_if(

            aretes.begin(),
            aretes.end(),

            [cible](const std::unique_ptr<Arete>& arete) {

                return arete->getSource() == cible ||
                       arete->getDestination() == cible;
            }
        ),

        aretes.end()
    );

    // Supprimer ensuite le sommet
    sommets.erase(sommet);

    --taille;

    return true;
}

// =====================================================
// 7. Ajout d'une arete
// =====================================================

bool Graph::ajouterArete(
    int idSource,
    int idDestination,
    float poids
) {

    // Refuser les poids invalides
    if (!std::isfinite(poids) || poids < 0.0f) {
        return false;
    }

    // Rechercher les deux sommets
    Sommet* source =
        rechercherSommet(idSource);

    Sommet* destination =
        rechercherSommet(idDestination);

    // Les deux sommets doivent exister
    if (!source || !destination) {
        return false;
    }

    // Refuser les aretes dupliquees
    for (const auto& arete : aretes) {

        if (arete->getSource() == source &&
            arete->getDestination() == destination) {

            return false;
        }
    }

    // Creation de la nouvelle arete
    aretes.push_back(

        std::make_unique<Arete>(
            source,
            destination,
            poids
        )
    );

    return true;
}

// =====================================================
// 8. Suppression d'une arete
// =====================================================

bool Graph::supprimerArete(
    int idSource,
    int idDestination
) {

    Sommet* source =
        rechercherSommet(idSource);

    Sommet* destination =
        rechercherSommet(idDestination);

    // Verifier les sommets
    if (!source || !destination) {
        return false;
    }

    // Rechercher l'arete
    auto arete = std::find_if(

        aretes.begin(),
        aretes.end(),

        [source, destination](
            const std::unique_ptr<Arete>& a
        ) {

            return a->getSource() == source &&
                   a->getDestination() == destination;
        }
    );

    // Arete inexistante
    if (arete == aretes.end()) {
        return false;
    }

    aretes.erase(arete);

    return true;
}

// =====================================================
// 9. Recuperation des voisins sortants
// =====================================================

std::vector<Sommet*>
Graph::obtenirVoisins(int id) const {

    std::vector<Sommet*> voisins;

    const Sommet* sommet =
        rechercherSommet(id);

    // Retourner une liste vide si le sommet
    // n'existe pas
    if (!sommet) {
        return voisins;
    }

    // Recuperer les destinations des aretes sortantes
    for (const auto& arete : aretes) {

        if (arete->getSource() == sommet) {

            voisins.push_back(
                arete->getDestination()
            );
        }
    }

    return voisins;
}

// =====================================================
// 10. Recuperation des sommets
// =====================================================

const std::vector<std::unique_ptr<Sommet>>&
Graph::getSommets() const {

    return sommets;
}

// =====================================================
// 11. Recuperation des aretes
// =====================================================

const std::vector<std::unique_ptr<Arete>>&
Graph::getAretes() const {

    return aretes;
}

// =====================================================
// 12. Nombre d'aretes
// =====================================================

int Graph::getNombreAretes() const {

    return static_cast<int>(
        aretes.size()
    );
}

// =====================================================
// 13. Reinitialisation du graphe
// =====================================================

void Graph::vider() {

    // Liberer les aretes avant les sommets
    aretes.clear();

    sommets.clear();

    taille = 0;
}