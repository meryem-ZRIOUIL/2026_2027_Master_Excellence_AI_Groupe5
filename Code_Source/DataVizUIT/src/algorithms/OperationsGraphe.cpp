#include "dataviz/algorithms/OperationsGraphe.h"

#include "dataviz/pedagogie/Traceur.h"

#include <algorithm>
#include <queue>
#include <set>
#include <stack>

OperationGraphe::OperationGraphe(const Graph& graphe, int depart)
    : graphe(graphe), depart(depart)
{
}

Instantane OperationGraphe::capturer(const Traceur&)
{
    return Instantane::depuis(TypeStructure::Graph, graphe);
}

std::vector<int> OperationGraphe::sommets() const
{
    std::vector<int> ids;

    for (const auto& sommet : graphe.getSommets())
        ids.push_back(sommet->id);

    std::sort(ids.begin(), ids.end());
    return ids;
}

std::vector<Voisin> OperationGraphe::voisins(int sommet) const
{
    std::vector<Voisin> resultatVoisins;

    for (const auto& [destination, poids] : graphe.obtenirVoisins(sommet))
        resultatVoisins.push_back({destination, poids});

    return resultatVoisins;
}

// ==========================================
// BFS
// ==========================================

const char* GrapheBFS::source() const
{
    return R"(
void BFS(int depart)
{
    std::queue<int> file;
    std::set<int> vus;

    file.push(depart);
    vus.insert(depart);

    while (!file.empty())
    {
        int courant = file.front();
        file.pop();
        resultat.push_back(courant);

        for (Voisin v : voisins(courant))
        {
            if (vus.count(v.sommet) == 0)
            {
                vus.insert(v.sommet);
                file.push(v.sommet);
            }
        }
    }
}
)";
}

void GrapheBFS::derouler(Traceur& t)
{
    Traceur::Cadre cadre(t, "BFS(" + t.s(depart) + ")");
    OBSERVER(Sommet, depart);
    OBSERVER(Valeur, resultat);

    t.pas("void BFS(int depart)",
          E("On explore à partir de {0}, d'abord les voisins directs, puis les voisins des voisins.",
            "We explore from {0}: first its direct neighbours, then the neighbours of those.", {t.s(depart)}));
    DECL_VIDE(E("La file donne l'ordre de visite : premier découvert, premier visité.",
                "The queue sets the visiting order: first discovered, first visited."),
              file, std::queue<int>);
    DECL_VIDE(E("vus empêche de traiter deux fois le même sommet.", "vus prevents a vertex from being handled twice."),
              vus, std::set<int>);
    INSTR(E("{0} attend d'être visité.", "{0} is waiting to be visited.", {t.s(depart)}), file.push(depart););
    INSTR(E("On note que {0} est déjà découvert.", "We note that {0} is already discovered.", {t.s(depart)}),
          vus.insert(depart););

    while (TEST(E("Il reste des sommets à visiter.", "There are vertices left to visit."),
                E("La file est vide : tout ce qui était accessible a été visité.",
                  "The queue is empty: everything reachable has been visited."),
                !file.empty()))
    {
        DECL(Sommet, E("On prend le sommet qui attend depuis le plus longtemps : {0}.",
                       "We take the vertex that has waited the longest: {0}.", {t.s(courant)}),
             int, courant, file.front());
        INSTR(E("{0} quitte la file.", "{0} leaves the queue.", {t.s(courant)}), file.pop(););
        t.marquer(courant, EtatVisuel::Trouve);
        t.etiqueter(courant, "#" + t.s(resultat.size() + 1));
        INSTR(E("{0} est visité.", "{0} is visited.", {t.s(courant)}), resultat.push_back(courant););

        POUR_CHAQUE(Sommet, E("On regarde l'arête {0} → {1}.", "We look at the edge {0} → {1}.",
                              {t.s(courant), t.s(v.sommet)}),
                    Voisin, v, voisins(courant))
        {
            if (SI(E("{0} n'a jamais été vu.", "{0} has never been seen.", {t.s(v.sommet)}),
                   E("{0} est déjà découvert : on l'ignore. Sinon, un cycle bouclerait sans fin.",
                     "{0} is already discovered: we ignore it. Otherwise a cycle would loop forever.",
                     {t.s(v.sommet)}),
                   vus.count(v.sommet), ==, 0))
            {
                t.relier(courant, v.sommet);
                INSTR(E("On note {0} dès sa découverte, pour ne pas l'ajouter deux fois à la file.",
                        "We note {0} as soon as it is discovered, so it is not queued twice.", {t.s(v.sommet)}),
                      vus.insert(v.sommet););
                INSTR(E("{0} se place à la fin de la file.", "{0} goes to the rear of the queue.", {t.s(v.sommet)}),
                      file.push(v.sommet););
            }
        }
    }
}

// ==========================================
// DFS
// ==========================================

const char* GrapheDFS::source() const
{
    return R"(
void DFS(int courant)
{
    vus.insert(courant);
    resultat.push_back(courant);

    for (Voisin v : voisins(courant))
    {
        if (vus.count(v.sommet) == 0)
            DFS(v.sommet);
    }
}
)";
}

void GrapheDFS::derouler(Traceur& t)
{
    std::set<int> vus;

    // Recursive lambda named like the displayed function.
    std::function<void(int)> DFS = [&](int courant)
    {
        Traceur::Cadre cadre(t, "DFS(" + t.s(courant) + ")");
        OBSERVER(Sommet, courant);
        OBSERVER(Valeur, vus);
        OBSERVER(Valeur, resultat);

        t.pas("void DFS(int courant)",
              E("Nouvel appel : on entre dans {0}. On ira le plus loin possible avant de revenir.",
                "New call: we enter {0}. We will go as far as possible before coming back.", {t.s(courant)}));
        INSTR(E("On note {0} pour ne pas y revenir.", "We note {0} so that we do not come back to it.",
                {t.s(courant)}),
              vus.insert(courant););
        t.marquer(courant, EtatVisuel::Trouve);
        t.etiqueter(courant, "#" + t.s(resultat.size() + 1));
        INSTR(E("{0} est visité.", "{0} is visited.", {t.s(courant)}), resultat.push_back(courant););

        POUR_CHAQUE(Sommet, E("On regarde l'arête {0} → {1}.", "We look at the edge {0} → {1}.",
                              {t.s(courant), t.s(v.sommet)}),
                    Voisin, v, voisins(courant))
        {
            if (SI(E("{0} n'a pas encore été visité.", "{0} has not been visited yet.", {t.s(v.sommet)}),
                   E("{0} est déjà visité : on l'ignore.", "{0} is already visited: we ignore it.", {t.s(v.sommet)}),
                   vus.count(v.sommet), ==, 0))
            {
                t.relier(courant, v.sommet);
                APPEL(E("On plonge tout de suite dans {0}. L'appel sur {1} attend dans la pile.",
                        "We dive into {0} right away. The call for {1} waits on the stack.",
                        {t.s(v.sommet), t.s(courant)}),
                      E("Tout ce qui était accessible par {0} est visité : on revient à {1}.",
                        "Everything reachable through {0} has been visited: we are back at {1}.",
                        {t.s(v.sommet), t.s(courant)}),
                      DFS(v.sommet););
            }
        }
    };

    DFS(depart);
}

// ==========================================
// DIJKSTRA
// ==========================================

const char* GrapheDijkstra::source() const
{
    return R"(
void dijkstra(int depart)
{
    std::map<int, int> distance;
    std::set<int> finis;

    for (int s : sommets())
        distance[s] = INFINI;
    distance[depart] = 0;

    while (finis.size() < sommets().size())
    {
        // Le plus proche non terminé|Closest unfinished one
        int courant = plusProche(distance, finis);

        if (distance[courant] == INFINI)
            break;

        finis.insert(courant);

        for (Voisin v : voisins(courant))
        {
            int total = distance[courant] + v.poids;

            if (total < distance[v.sommet])
                distance[v.sommet] = total;
        }
    }
}
)";
}

void GrapheDijkstra::derouler(Traceur& t)
{
    std::map<int, int> origine;     // only used to draw the paths

    auto plusProche = [](const std::map<int, int>& distance, const std::set<int>& finis)
    {
        int meilleur = -1;

        for (const auto& [sommet, d] : distance)
        {
            if (!finis.count(sommet) && (meilleur == -1 || d < distance.at(meilleur)))
                meilleur = sommet;
        }

        return meilleur;
    };

    Traceur::Cadre cadre(t, "dijkstra(" + t.s(depart) + ")");
    OBSERVER(Sommet, depart);

    t.pas("void dijkstra(int depart)",
          E("On cherche le chemin le plus court de {0} vers chaque sommet, en additionnant les poids.",
            "We look for the shortest path from {0} to every vertex, adding up the weights.", {t.s(depart)}));
    DECL_VIDE(E("Pour chaque sommet : la meilleure distance connue jusqu'ici.",
                "For each vertex: the best distance known so far."),
              distance, std::map<int, int>);
    DECL_VIDE(E("Les sommets dont la distance ne changera plus.", "The vertices whose distance will not change any more."),
              finis, std::set<int>);

    POUR_CHAQUE(Sommet, E("Sommet {0}.", "Vertex {0}.", {t.s(s)}), int, s, sommets())
    {
        t.etiqueter(s, "∞");
        INSTR(E("Aucun chemin vers {0} n'est encore connu.", "No path to {0} is known yet.", {t.s(s)}),
              distance[s] = INFINI;);
    }

    t.etiqueter(depart, "0");
    INSTR(E("On est déjà en {0} : la distance est 0.", "We are already at {0}: the distance is 0.", {t.s(depart)}),
          distance[depart] = 0;);

    while (SI(E("Il reste des sommets à traiter.", "There are vertices left to handle."),
              E("Tous les sommets sont terminés.", "Every vertex is finished."),
              finis.size(), <, sommets().size()))
    {
        DECL(Sommet, E("Parmi les sommets non terminés, {0} est le plus proche.",
                       "Among the unfinished vertices, {0} is the closest.", {t.s(courant)}),
             int, courant, plusProche(distance, finis));

        if (SI(E("Les sommets restants sont inaccessibles.", "The remaining vertices are unreachable."),
               E("{0} est accessible, à une distance de {1}.", "{0} is reachable, at a distance of {1}.",
                 {t.s(courant), t.s(distance[courant])}),
               distance[courant], ==, INFINI))
        {
            SORTIR(E("Inutile de continuer.", "There is no point in going on."), break;);
        }

        t.marquer(courant, EtatVisuel::Trouve);
        INSTR(E("La distance de {0} est définitive : tout autre chemin passerait par un sommet plus éloigné.",
                "The distance of {0} is final: any other path would go through a vertex further away.",
                {t.s(courant)}),
              finis.insert(courant););

        POUR_CHAQUE(Sommet, E("On regarde l'arête {0} → {1}, de poids {2}.",
                              "We look at the edge {0} → {1}, of weight {2}.",
                              {t.s(courant), t.s(v.sommet), t.s(v.poids)}),
                    Voisin, v, voisins(courant))
        {
            DECL(Valeur, E("Aller en {0} en passant par {1} coûterait {2} + {3} = {4}.",
                           "Going to {0} through {1} would cost {2} + {3} = {4}.",
                           {t.s(v.sommet), t.s(courant), t.s(distance[courant]), t.s(v.poids), t.s(total)}),
                 int, total, distance[courant] + v.poids);

            if (SI(E("{0} est mieux que {1}.", "{0} is better than {1}.", {t.s(total), t.s(distance[v.sommet])}),
                   E("{0} n'est pas mieux que {1} : on garde l'ancien chemin.",
                     "{0} is no better than {1}: we keep the old path.", {t.s(total), t.s(distance[v.sommet])}),
                   total, <, distance[v.sommet]))
            {
                if (origine.count(v.sommet))
                    t.delier(origine[v.sommet], v.sommet);
                origine[v.sommet] = courant;
                t.relier(courant, v.sommet);
                t.etiqueter(v.sommet, t.s(total));

                INSTR(E("Le meilleur chemin connu vers {0} passe maintenant par {1}.",
                        "The best known path to {0} now goes through {1}.", {t.s(v.sommet), t.s(courant)}),
                      distance[v.sommet] = total;);
            }
        }
    }

    for (const auto& [sommet, d] : distance)
    {
        if (d != INFINI)
            distancesFinales[sommet] = d;
    }
}

// ==========================================
// TOPOLOGICAL SORT (Kahn)
// ==========================================

const char* GrapheTriTopologique::source() const
{
    return R"(
bool triTopologique()
{
    // Nombre d'arêtes entrantes|Number of incoming edges
    auto entrants = compterEntrants();
    std::queue<int> file;

    for (int s : sommets())
    {
        if (entrants[s] == 0)
            file.push(s);
    }

    while (!file.empty())
    {
        int courant = file.front();
        file.pop();
        resultat.push_back(courant);

        for (Voisin v : voisins(courant))
        {
            entrants[v.sommet]--;

            if (entrants[v.sommet] == 0)
                file.push(v.sommet);
        }
    }

    return resultat.size() == sommets().size();
}
)";
}

void GrapheTriTopologique::derouler(Traceur& t)
{
    auto compterEntrants = [&]()
    {
        std::map<int, int> nombres;

        for (int s : sommets())
            nombres[s] = 0;
        for (const auto& arete : graphe.getAretes())
            nombres[arete->destination->id]++;
        for (const auto& [s, nombre] : nombres)
            t.etiqueter(s, "in " + t.s(nombre));

        return nombres;
    };

    Traceur::Cadre cadre(t, "triTopologique()");
    OBSERVER(Valeur, resultat);

    t.pas("bool triTopologique()",
          E("On cherche un ordre où chaque sommet passe avant ceux vers lesquels il pointe, comme des cours et leurs prérequis.",
            "We look for an order where each vertex comes before those it points to, like courses and their prerequisites."));

    auto executer = [&]() -> bool
    {
        DECL(Valeur, E("Un sommet avec 0 arête entrante n'attend personne.",
                       "A vertex with 0 incoming edges is waiting for no one."),
             auto, entrants, compterEntrants());
        DECL_VIDE(E("La file contiendra les sommets prêts à être placés.",
                    "The queue will hold the vertices ready to be placed."),
                  file, std::queue<int>);

        POUR_CHAQUE(Sommet, E("On examine {0}.", "We examine {0}.", {t.s(s)}), int, s, sommets())
        {
            if (SI(E("Rien ne pointe vers {0} : il est prêt.", "Nothing points to {0}: it is ready.", {t.s(s)}),
                   E("{0} doit attendre {1} sommet(s).", "{0} must wait for {1} vertex(es).",
                     {t.s(s), t.s(entrants[s])}),
                   entrants[s], ==, 0))
            {
                INSTR(E("{0} entre dans la file.", "{0} enters the queue.", {t.s(s)}), file.push(s););
            }
        }

        while (TEST(E("Un sommet est prêt.", "A vertex is ready."),
                    E("Plus aucun sommet n'est prêt.", "No vertex is ready any more."), !file.empty()))
        {
            DECL(Sommet, E("On prend {0}.", "We take {0}.", {t.s(courant)}), int, courant, file.front());
            INSTR(E("{0} quitte la file.", "{0} leaves the queue.", {t.s(courant)}), file.pop(););
            t.marquer(courant, EtatVisuel::Trouve);
            t.etiqueter(courant, "#" + t.s(resultat.size() + 1));
            INSTR(E("{0} est placé dans l'ordre final.", "{0} is placed in the final order.", {t.s(courant)}),
                  resultat.push_back(courant););

            POUR_CHAQUE(Sommet, E("{0} attendait {1}.", "{0} was waiting for {1}.", {t.s(v.sommet), t.s(courant)}),
                        Voisin, v, voisins(courant))
            {
                t.relier(courant, v.sommet);
                t.etiqueter(v.sommet, "in " + t.s(entrants[v.sommet] - 1));
                INSTR(E("Il ne reste que {0} sommet(s) avant {1}.", "Only {0} vertex(es) left before {1}.",
                        {t.s(entrants[v.sommet]), t.s(v.sommet)}),
                      entrants[v.sommet]--;);

                if (SI(E("{0} n'attend plus personne.", "{0} is no longer waiting.", {t.s(v.sommet)}),
                       E("{0} doit encore attendre.", "{0} still has to wait.", {t.s(v.sommet)}),
                       entrants[v.sommet], ==, 0))
                {
                    INSTR(E("{0} entre dans la file.", "{0} enters the queue.", {t.s(v.sommet)}),
                          file.push(v.sommet););
                }
            }
        }

        const bool complet = resultat.size() == sommets().size();

        if (!complet)
        {
            issue = TypeMessage::Erreur;

            for (int s : sommets())
            {
                if (std::find(resultat.begin(), resultat.end(), s) == resultat.end())
                    t.marquer(s, EtatVisuel::Supprime);
            }
        }

        SORTIR(complet ? E("Tous les sommets sont placés : l'ordre est valide.",
                           "Every vertex is placed: the order is valid.")
                       : E("Des sommets s'attendent mutuellement : il y a un cycle, aucun ordre n'est possible.",
                           "Some vertices wait for each other: there is a cycle, no order is possible."),
               return resultat.size() == sommets().size(););
    };

    retour = executer();
}
