#include "dataviz/algorithms/AlgorithmesGraphe.h"

#include <algorithm>
#include <limits>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>

namespace
{
    std::string s(int valeur)
    {
        return std::to_string(valeur);
    }

    std::string listeVue(const std::vector<int>& valeurs)
    {
        return "[" + joindreValeurs(valeurs, ", ") + "]";
    }

    std::vector<int> contenu(std::queue<int> file)
    {
        std::vector<int> valeurs;

        while (!file.empty())
        {
            valeurs.push_back(file.front());
            file.pop();
        }

        return valeurs;
    }
}

AlgorithmeGraphe::AlgorithmeGraphe(const Graph& graphe, int depart)
    : graphe(graphe), base(Instantane::depuis(TypeStructure::Graph, graphe)), depart(depart)
{
}

// ==========================================
// BFS
// ==========================================

void ParcoursLargeur::executer()
{
    std::queue<int> file;
    std::set<int> decouverts;
    std::vector<int> ordre;
    Surbrillance traite;

    file.push(depart);
    decouverts.insert(depart);

    {
        Surbrillance surbrillance;
        surbrillance.elements[depart] = EtatVisuel::Compare;
        ajouter(TypeEtape::Initial, base, surbrillance, "anim.bfs.debut", {s(depart)});
    }

    while (!file.empty())
    {
        const int courant = file.front();
        file.pop();
        ordre.push_back(courant);

        traite.elements[courant] = EtatVisuel::Trouve;
        traite.etiquettes[courant] = "#" + s(static_cast<int>(ordre.size()));

        Surbrillance surbrillance = traite;
        for (int attente : contenu(file))
            surbrillance.elements[attente] = EtatVisuel::Compare;
        surbrillance.elements[courant] = EtatVisuel::Actif;

        ajouter(TypeEtape::Visiter, base, surbrillance, "anim.bfs.visiter",
                {s(courant), listeVue(contenu(file))}, TypeMessage::Info, 1.f);

        for (const auto& [voisin, poids] : graphe.obtenirVoisins(courant))
        {
            (void)poids;

            if (!decouverts.insert(voisin).second)
                continue;

            file.push(voisin);
            traite.aretes.insert({courant, voisin});

            Surbrillance decouverte = traite;
            for (int attente : contenu(file))
                decouverte.elements[attente] = EtatVisuel::Compare;
            decouverte.elements[courant] = EtatVisuel::Actif;

            ajouter(TypeEtape::Comparer, base, decouverte, "anim.bfs.decouvert",
                    {s(voisin), s(courant)}, TypeMessage::Info, 0.8f);
        }
    }

    ajouter(TypeEtape::Terminer, base, traite, "anim.parcours.resultat",
            {joindreValeurs(ordre, " → ")}, TypeMessage::Succes, 1.6f);
}

// ==========================================
// DFS
// ==========================================

void ParcoursProfondeur::executer()
{
    std::stack<std::pair<int, int>> pile;   // (vertex, parent)
    std::set<int> visites;
    std::vector<int> ordre;
    Surbrillance traite;

    pile.push({depart, depart});

    {
        Surbrillance surbrillance;
        surbrillance.elements[depart] = EtatVisuel::Compare;
        ajouter(TypeEtape::Initial, base, surbrillance, "anim.dfs.debut", {s(depart)});
    }

    while (!pile.empty())
    {
        const auto [courant, parent] = pile.top();
        pile.pop();

        if (!visites.insert(courant).second)
            continue;

        ordre.push_back(courant);
        traite.elements[courant] = EtatVisuel::Trouve;
        traite.etiquettes[courant] = "#" + s(static_cast<int>(ordre.size()));

        if (courant != depart)
            traite.aretes.insert({parent, courant});

        auto voisins = graphe.obtenirVoisins(courant);
        std::vector<int> aEmpiler;

        for (auto it = voisins.rbegin(); it != voisins.rend(); ++it)
        {
            if (!visites.count(it->first))
            {
                pile.push({it->first, courant});
                aEmpiler.push_back(it->first);
            }
        }

        std::reverse(aEmpiler.begin(), aEmpiler.end());

        Surbrillance surbrillance = traite;
        for (int attente : aEmpiler)
            surbrillance.elements[attente] = EtatVisuel::Compare;
        surbrillance.elements[courant] = EtatVisuel::Actif;

        ajouter(TypeEtape::Visiter, base, surbrillance, "anim.dfs.visiter",
                {s(courant), listeVue(aEmpiler)}, TypeMessage::Info, 1.f);
    }

    ajouter(TypeEtape::Terminer, base, traite, "anim.parcours.resultat",
            {joindreValeurs(ordre, " → ")}, TypeMessage::Succes, 1.6f);
}

// ==========================================
// DIJKSTRA
// ==========================================

void PlusCourtChemin::executer()
{
    const int INFINI = std::numeric_limits<int>::max();

    std::map<int, int> distance;
    std::map<int, int> predecesseur;
    std::set<int> definitifs;

    for (const auto& sommet : base.sommets)
        distance[sommet.id] = INFINI;

    distance[depart] = 0;

    std::set<std::pair<int, int>> file;   // (distance, vertex)
    file.insert({0, depart});

    auto etiquettes = [&]()
    {
        Surbrillance surbrillance;

        for (const auto& [id, d] : distance)
            surbrillance.etiquettes[id] = (d == INFINI) ? "∞" : "d=" + s(d);

        for (int id : definitifs)
            surbrillance.elements[id] = EtatVisuel::Trouve;

        for (int id : definitifs)
        {
            auto it = predecesseur.find(id);
            if (it != predecesseur.end())
                surbrillance.aretes.insert({it->second, id});
        }

        return surbrillance;
    };

    {
        Surbrillance surbrillance = etiquettes();
        surbrillance.elements[depart] = EtatVisuel::Actif;
        ajouter(TypeEtape::Initial, base, surbrillance, "anim.dijkstra.debut", {s(depart)});
    }

    while (!file.empty())
    {
        const auto [d, courant] = *file.begin();
        file.erase(file.begin());

        if (definitifs.count(courant))
            continue;

        definitifs.insert(courant);

        {
            Surbrillance surbrillance = etiquettes();
            surbrillance.elements[courant] = EtatVisuel::Actif;
            ajouter(TypeEtape::Visiter, base, surbrillance, "anim.dijkstra.extraire",
                    {s(courant), s(d)}, TypeMessage::Info, 1.f);
        }

        for (const auto& [voisin, poids] : graphe.obtenirVoisins(courant))
        {
            if (definitifs.count(voisin))
                continue;

            const int nouvelle = d + poids;
            Surbrillance surbrillance = etiquettes();
            surbrillance.elements[courant] = EtatVisuel::Actif;
            surbrillance.elements[voisin] = EtatVisuel::Compare;
            surbrillance.aretes.insert({courant, voisin});

            if (nouvelle < distance[voisin])
            {
                distance[voisin] = nouvelle;
                predecesseur[voisin] = courant;
                file.insert({nouvelle, voisin});

                surbrillance.etiquettes[voisin] = "d=" + s(nouvelle);
                ajouter(TypeEtape::Comparer, base, surbrillance, "anim.dijkstra.relacher",
                        {s(courant), s(voisin), s(nouvelle)}, TypeMessage::Info, 0.9f);
            }
            else
            {
                ajouter(TypeEtape::Comparer, base, surbrillance, "anim.dijkstra.garde",
                        {s(courant), s(voisin), s(nouvelle), distance[voisin] == INFINI ? "∞" : s(distance[voisin])},
                        TypeMessage::Info, 0.7f);
            }
        }
    }

    ajouter(TypeEtape::Terminer, base, etiquettes(), "anim.dijkstra.fini", {s(depart)}, TypeMessage::Succes, 1.6f);
}

// ==========================================
// TOPOLOGICAL SORT (Kahn)
// ==========================================

TriTopologique::TriTopologique(const Graph& graphe)
    : AlgorithmeGraphe(graphe, graphe.getSommets().empty() ? 0 : graphe.getSommets().front()->id)
{
}

void TriTopologique::executer()
{
    std::map<int, int> entrants;

    for (const auto& sommet : base.sommets)
        entrants[sommet.id] = 0;

    for (const auto& arete : base.aretes)
        entrants[arete.destination]++;

    std::queue<int> file;
    std::vector<int> ordre;
    std::set<int> traites;

    auto etiquettes = [&]()
    {
        Surbrillance surbrillance;

        for (const auto& [id, nombre] : entrants)
        {
            if (!traites.count(id))
                surbrillance.etiquettes[id] = "in:" + s(nombre);
        }

        for (std::size_t k = 0; k < ordre.size(); k++)
        {
            surbrillance.etiquettes[ordre[k]] = "#" + s(static_cast<int>(k) + 1);
            surbrillance.elements[ordre[k]] = EtatVisuel::Trouve;
        }

        return surbrillance;
    };

    for (const auto& [id, nombre] : entrants)
    {
        if (nombre == 0)
            file.push(id);
    }

    {
        Surbrillance surbrillance = etiquettes();
        for (int id : contenu(file))
            surbrillance.elements[id] = EtatVisuel::Compare;
        ajouter(TypeEtape::Initial, base, surbrillance, "anim.topo.debut", {listeVue(contenu(file))});
    }

    while (!file.empty())
    {
        const int courant = file.front();
        file.pop();
        ordre.push_back(courant);
        traites.insert(courant);

        Surbrillance surbrillance = etiquettes();
        surbrillance.elements[courant] = EtatVisuel::Actif;
        for (int id : contenu(file))
            surbrillance.elements[id] = EtatVisuel::Compare;
        ajouter(TypeEtape::Visiter, base, surbrillance, "anim.topo.sortir", {s(courant)}, TypeMessage::Info, 1.f);

        for (const auto& [voisin, poids] : graphe.obtenirVoisins(courant))
        {
            (void)poids;
            entrants[voisin]--;

            if (entrants[voisin] == 0)
                file.push(voisin);

            Surbrillance retrait = etiquettes();
            retrait.elements[courant] = EtatVisuel::Actif;
            retrait.aretes.insert({courant, voisin});
            for (int id : contenu(file))
                retrait.elements[id] = EtatVisuel::Compare;

            ajouter(TypeEtape::Comparer, base, retrait, "anim.topo.retirer", {s(courant), s(voisin), s(entrants[voisin])},
                    TypeMessage::Info, 0.8f);
        }
    }

    if (ordre.size() < base.sommets.size())
    {
        Surbrillance cycle = etiquettes();
        for (const auto& sommet : base.sommets)
        {
            if (!traites.count(sommet.id))
                cycle.elements[sommet.id] = EtatVisuel::Supprime;
        }

        ajouter(TypeEtape::Terminer, base, cycle, "anim.topo.cycle", {}, TypeMessage::Erreur, 1.6f);
        return;
    }

    ajouter(TypeEtape::Terminer, base, etiquettes(), "anim.parcours.resultat",
            {joindreValeurs(ordre, " → ")}, TypeMessage::Succes, 1.6f);
}
