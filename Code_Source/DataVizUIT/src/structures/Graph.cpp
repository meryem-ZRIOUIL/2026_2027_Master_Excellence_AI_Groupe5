#include "dataviz/structures/Graph.h"

#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <set>
#include <stack>

bool Graph::ajouterSommet(int id, float x, float y)
{
    if (contientSommet(id))
        return false;

    sommets.push_back(std::make_unique<Sommet>(id, x, y));
    taille++;

    return true;
}

bool Graph::supprimerSommet(int id)
{
    auto it = std::find_if(sommets.begin(), sommets.end(),
        [id](const auto& sommet) { return sommet->id == id; });

    if (it == sommets.end())
        return false;

    // Edges first: they hold non-owning pointers to the vertex.
    aretes.erase(
        std::remove_if(aretes.begin(), aretes.end(),
            [id](const auto& arete)
            {
                return arete->source->id == id || arete->destination->id == id;
            }),
        aretes.end());

    sommets.erase(it);
    taille--;

    return true;
}

bool Graph::ajouterArete(int source, int destination, int poids)
{
    if (poids < 0 || source == destination)
        return false;

    Sommet* s = rechercherSommet(source);
    Sommet* d = rechercherSommet(destination);

    if (s == nullptr || d == nullptr || contientArete(source, destination))
        return false;

    aretes.push_back(std::make_unique<Arete>(s, d, poids));
    return true;
}

bool Graph::supprimerArete(int source, int destination)
{
    auto it = std::find_if(aretes.begin(), aretes.end(),
        [source, destination](const auto& arete)
        {
            return arete->source->id == source && arete->destination->id == destination;
        });

    if (it == aretes.end())
        return false;

    aretes.erase(it);
    return true;
}

bool Graph::contientSommet(int id) const
{
    return rechercherSommet(id) != nullptr;
}

bool Graph::contientArete(int source, int destination) const
{
    return std::any_of(aretes.begin(), aretes.end(),
        [source, destination](const auto& arete)
        {
            return arete->source->id == source && arete->destination->id == destination;
        });
}

Sommet* Graph::rechercherSommet(int id)
{
    for (auto& sommet : sommets)
    {
        if (sommet->id == id)
            return sommet.get();
    }

    return nullptr;
}

const Sommet* Graph::rechercherSommet(int id) const
{
    for (const auto& sommet : sommets)
    {
        if (sommet->id == id)
            return sommet.get();
    }

    return nullptr;
}

bool Graph::deplacerSommet(int id, float x, float y)
{
    Sommet* sommet = rechercherSommet(id);

    if (sommet == nullptr)
        return false;

    sommet->x = x;
    sommet->y = y;

    return true;
}

const std::vector<std::unique_ptr<Sommet>>& Graph::getSommets() const
{
    return sommets;
}

const std::vector<std::unique_ptr<Arete>>& Graph::getAretes() const
{
    return aretes;
}

int Graph::getNombreAretes() const
{
    return static_cast<int>(aretes.size());
}

std::vector<std::pair<int, int>> Graph::obtenirVoisins(int id) const
{
    std::vector<std::pair<int, int>> voisins;

    for (const auto& arete : aretes)
    {
        if (arete->source->id == id)
            voisins.push_back({arete->destination->id, arete->poids});
    }

    std::sort(voisins.begin(), voisins.end());
    return voisins;
}

ResultatParcours Graph::BFS(int depart) const
{
    ResultatParcours resultat;

    if (!contientSommet(depart))
        return resultat;

    std::queue<int> file;
    std::set<int> visites;

    file.push(depart);
    visites.insert(depart);

    while (!file.empty())
    {
        int courant = file.front();
        file.pop();

        resultat.ordre.push_back(courant);

        for (const auto& voisin : obtenirVoisins(courant))
        {
            if (visites.insert(voisin.first).second)
            {
                resultat.aretesArbre.push_back({courant, voisin.first});
                file.push(voisin.first);
            }
        }
    }

    return resultat;
}

ResultatParcours Graph::DFS(int depart) const
{
    ResultatParcours resultat;

    if (!contientSommet(depart))
        return resultat;

    // (vertex, parent); parent is meaningless for the start vertex.
    std::stack<std::pair<int, int>> pile;
    std::set<int> visites;

    pile.push({depart, depart});

    while (!pile.empty())
    {
        auto [courant, parent] = pile.top();
        pile.pop();

        if (!visites.insert(courant).second)
            continue;

        resultat.ordre.push_back(courant);

        if (courant != depart)
            resultat.aretesArbre.push_back({parent, courant});

        auto voisins = obtenirVoisins(courant);

        // Pushed in reverse so the smallest neighbour is explored first.
        for (auto it = voisins.rbegin(); it != voisins.rend(); ++it)
        {
            if (visites.find(it->first) == visites.end())
                pile.push({it->first, courant});
        }
    }

    return resultat;
}

ResultatDijkstra Graph::Dijkstra(int depart) const
{
    ResultatDijkstra resultat;

    if (!contientSommet(depart))
        return resultat;

    const int INFINI = std::numeric_limits<int>::max();

    std::map<int, int> distances;
    std::map<int, int> predecesseurs;

    for (const auto& sommet : sommets)
        distances[sommet->id] = INFINI;

    distances[depart] = 0;

    using Element = std::pair<int, int>;
    std::priority_queue<Element, std::vector<Element>, std::greater<Element>> file;

    file.push({0, depart});

    while (!file.empty())
    {
        auto [distance, courant] = file.top();
        file.pop();

        if (distance != distances[courant])
            continue;

        for (const auto& [destination, poids] : obtenirVoisins(courant))
        {
            if (distance <= INFINI - poids && distance + poids < distances[destination])
            {
                distances[destination] = distance + poids;
                predecesseurs[destination] = courant;
                file.push({distances[destination], destination});
            }
        }
    }

    for (const auto& [sommet, distance] : distances)
    {
        if (distance != INFINI)
            resultat.distances[sommet] = distance;
    }

    for (const auto& [sommet, predecesseur] : predecesseurs)
        resultat.aretesArbre.push_back({predecesseur, sommet});

    return resultat;
}

void Graph::afficher() const
{
    if (estVide())
    {
        std::cout << "Graph is empty.\n";
        return;
    }

    std::vector<int> ids;

    for (const auto& sommet : sommets)
        ids.push_back(sommet->id);

    std::sort(ids.begin(), ids.end());

    for (int id : ids)
    {
        std::cout << id << " -> ";

        for (const auto& [destination, poids] : obtenirVoisins(id))
            std::cout << "(" << destination << ", poids: " << poids << ") ";

        std::cout << '\n';
    }
}

void Graph::vider()
{
    aretes.clear();
    sommets.clear();
    taille = 0;
}
