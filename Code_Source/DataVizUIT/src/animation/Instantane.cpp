#include "dataviz/animation/Instantane.h"

#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/LinkedList.h"
#include "dataviz/structures/Queue.h"
#include "dataviz/structures/Stack.h"

#include <algorithm>
#include <functional>
#include <tuple>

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
            instantane.noeuds.push_back({noeud->valeur, -1, -1, noeud->valeur});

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
    return valeurs.empty() && chaine.empty() && noeuds.empty() && sommets.empty();
}

int Instantane::taille() const
{
    switch (type)
    {
        case TypeStructure::BinarySearchTree: return static_cast<int>(noeuds.size());
        case TypeStructure::Graph:            return static_cast<int>(sommets.size());
        case TypeStructure::LinkedList:       return static_cast<int>(chainee ? chaine.size() : valeurs.size());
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

std::vector<int> Instantane::clesOrdonnees() const
{
    std::vector<int> cles;

    if (type == TypeStructure::BinarySearchTree)
    {
        std::vector<NoeudVue> tries = noeuds;
        std::stable_sort(tries.begin(), tries.end(),
                         [](const NoeudVue& a, const NoeudVue& b) { return a.valeur < b.valeur; });

        for (const NoeudVue& n : tries)
            cles.push_back(n.cle);
    }
    else if (chainee)
    {
        for (int cle = tete; cle != -1 && cles.size() < chaine.size();)
        {
            auto it = std::find_if(chaine.begin(), chaine.end(), [cle](const auto& n) { return n.cle == cle; });
            if (it == chaine.end())
                break;

            cles.push_back(cle);
            cle = it->suivant;
        }

        for (const auto& n : chaine)
        {
            if (std::find(cles.begin(), cles.end(), n.cle) == cles.end())
                cles.push_back(n.cle);
        }
    }
    else
    {
        for (std::size_t i = 0; i < valeurs.size(); i++)
            cles.push_back(static_cast<int>(i));
    }

    return cles;
}

bool operator==(const Instantane& a, const Instantane& b)
{
    auto pareils = [](const auto& x, const auto& y, auto champs)
    {
        return std::equal(x.begin(), x.end(), y.begin(), y.end(),
                          [&](const auto& i, const auto& j) { return champs(i) == champs(j); });
    };

    return a.type == b.type && a.valeurs == b.valeurs && a.tete == b.tete && a.racine == b.racine &&
           pareils(a.chaine, b.chaine, [](const NoeudListeVue& n) { return std::make_tuple(n.cle, n.valeur, n.suivant); }) &&
           pareils(a.noeuds, b.noeuds, [](const NoeudVue& n) { return std::make_tuple(n.cle, n.valeur, n.gauche, n.droite); }) &&
           pareils(a.sommets, b.sommets, [](const SommetVue& n) { return n.id; }) &&
           pareils(a.aretes, b.aretes, [](const AreteVue& n) { return std::make_tuple(n.source, n.destination, n.poids); });
}

Surbrillance traduireCles(const Surbrillance& surbrillance, const Instantane& trace, const Instantane& vivant)
{
    Surbrillance resultat;
    resultat.aretes = surbrillance.aretes;

    if (trace.type != TypeStructure::BinarySearchTree && !trace.chainee)
    {
        resultat.elements = surbrillance.elements;
        resultat.etiquettes = surbrillance.etiquettes;
        return resultat;
    }

    const std::vector<int> avant = trace.clesOrdonnees();
    const std::vector<int> apres = vivant.clesOrdonnees();

    for (std::size_t i = 0; i < avant.size() && i < apres.size(); i++)
    {
        auto etat = surbrillance.elements.find(avant[i]);
        if (etat != surbrillance.elements.end())
            resultat.elements[apres[i]] = etat->second;

        auto etiquette = surbrillance.etiquettes.find(avant[i]);
        if (etiquette != surbrillance.etiquettes.end())
            resultat.etiquettes[apres[i]] = etiquette->second;
    }

    return resultat;
}