#include "dataviz/animation/Instantane.h"

#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/LinkedList.h"
#include "dataviz/structures/Queue.h"
#include "dataviz/structures/Stack.h"

#include <functional>

Instantane Instantane::lineaire(TypeStructure type, std::vector<int> valeurs)
{
    Instantane instantane;
    instantane.type = type;
    instantane.valeurs = std::move(valeurs);
    return instantane;
}

Instantane Instantane::depuis(TypeStructure type, const StructureDonnees& structure)
{
    Instantane instantane;
    instantane.type = type;

    if (const auto* tableau = dynamic_cast<const Array*>(&structure))
    {
        instantane.valeurs = tableau->getElements();
    }
    else if (const auto* liste = dynamic_cast<const LinkedList*>(&structure))
    {
        for (const NoeudListe* n = liste->getTete(); n != nullptr; n = n->suivant)
            instantane.valeurs.push_back(n->valeur);
    }
    else if (const auto* pile = dynamic_cast<const Stack*>(&structure))
    {
        instantane.valeurs = pile->getElements();
    }
    else if (const auto* file = dynamic_cast<const Queue*>(&structure))
    {
        instantane.valeurs.assign(file->getElements().begin(), file->getElements().end());
    }
    else if (const auto* arbre = dynamic_cast<const BinarySearchTree*>(&structure))
    {
        std::function<int(const NoeudArbre*)> copier = [&](const NoeudArbre* noeud) -> int
        {
            if (noeud == nullptr)
                return -1;

            const int indice = static_cast<int>(instantane.noeuds.size());
            instantane.noeuds.push_back({noeud->valeur, -1, -1});

            const int gauche = copier(noeud->gauche);
            const int droite = copier(noeud->droite);
            instantane.noeuds[indice].gauche = gauche;
            instantane.noeuds[indice].droite = droite;
            return indice;
        };

        copier(arbre->getRacine());
    }
    else if (const auto* graphe = dynamic_cast<const Graph*>(&structure))
    {
        for (const auto& sommet : graphe->getSommets())
            instantane.sommets.push_back({sommet->id, sommet->x, sommet->y});

        for (const auto& arete : graphe->getAretes())
            instantane.aretes.push_back({arete->source->id, arete->destination->id, arete->poids});
    }

    return instantane;
}

bool Instantane::estVide() const
{
    return valeurs.empty() && noeuds.empty() && sommets.empty();
}

int Instantane::taille() const
{
    switch (type)
    {
        case TypeStructure::BinarySearchTree: return static_cast<int>(noeuds.size());
        case TypeStructure::Graph:            return static_cast<int>(sommets.size());
        default:                              return static_cast<int>(valeurs.size());
    }
}

int Instantane::indiceNoeud(int valeur) const
{
    for (std::size_t i = 0; i < noeuds.size(); i++)
    {
        if (noeuds[i].valeur == valeur)
            return static_cast<int>(i);
    }

    return -1;
}

const SommetVue* Instantane::sommet(int id) const
{
    for (const auto& s : sommets)
    {
        if (s.id == id)
            return &s;
    }

    return nullptr;
}
