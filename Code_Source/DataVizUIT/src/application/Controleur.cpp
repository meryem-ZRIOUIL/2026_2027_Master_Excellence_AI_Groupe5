#include "dataviz/application/Controleur.h"

#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/LinkedList.h"
#include "dataviz/structures/Queue.h"
#include "dataviz/structures/Stack.h"

#include <algorithm>
#include <cmath>

namespace
{
    std::unique_ptr<StructureDonnees> creerStructure(TypeStructure type)
    {
        switch (type)
        {
            case TypeStructure::Array:            return std::make_unique<Array>();
            case TypeStructure::LinkedList:       return std::make_unique<LinkedList>();
            case TypeStructure::Stack:            return std::make_unique<Stack>();
            case TypeStructure::Queue:            return std::make_unique<Queue>();
            case TypeStructure::BinarySearchTree: return std::make_unique<BinarySearchTree>();
            case TypeStructure::Graph:            return std::make_unique<Graph>();
        }
        return nullptr;
    }

    const char* cleNom(TypeStructure type)
    {
        switch (type)
        {
            case TypeStructure::Array:            return "@onglet.array";
            case TypeStructure::LinkedList:       return "@onglet.liste";
            case TypeStructure::Stack:            return "@onglet.pile";
            case TypeStructure::Queue:            return "@onglet.file";
            case TypeStructure::BinarySearchTree: return "@onglet.arbre";
            case TypeStructure::Graph:            return "@onglet.graphe";
        }
        return "";
    }

    std::string joindre(const std::vector<int>& valeurs, const std::string& separateur)
    {
        std::string resultat;

        for (std::size_t i = 0; i < valeurs.size(); i++)
        {
            if (i > 0)
                resultat += separateur;
            resultat += std::to_string(valeurs[i]);
        }

        return resultat;
    }

    std::string texte(int valeur)
    {
        return std::to_string(valeur);
    }
}

Controleur::Controleur(const sf::Font& police, sf::Vector2u tailleFenetre)
    : structureActive(creerStructure(TypeStructure::Array)),
      visualiseur(police, traduction),
      interface(police, traduction, *this),
      generateur(std::random_device{}())
{
    redimensionner(tailleFenetre);
    interface.construirePanneau();
}

// ==========================================
// GENERAL
// ==========================================

template <typename T>
T& Controleur::structure()
{
    return dynamic_cast<T&>(*structureActive);
}

void Controleur::succes(const std::string& cle, std::vector<std::string> arguments)
{
    message = {cle, std::move(arguments), TypeMessage::Succes};
}

void Controleur::erreur(const std::string& cle, std::vector<std::string> arguments)
{
    message = {cle, std::move(arguments), TypeMessage::Erreur};
}

void Controleur::information(const std::string& cle, std::vector<std::string> arguments)
{
    message = {cle, std::move(arguments), TypeMessage::Info};
}

void Controleur::preparerOperation()
{
    surbrillance.effacer();
}

int Controleur::aleatoire(int minimum, int maximum)
{
    return std::uniform_int_distribution<int>(minimum, maximum)(generateur);
}

void Controleur::gererEvenement(const sf::Event& evenement)
{
    interface.gererEvenement(evenement);

    if (typeActif == TypeStructure::Graph)
        gererDeplacementSommet(evenement);
}

void Controleur::redimensionner(sf::Vector2u taille)
{
    interface.disposer(sf::Vector2f(taille));
    visualiseur.setZone(interface.getZoneCanvas());
}

void Controleur::actualiserAffichage(sf::RenderTarget& cible) const
{
    visualiseur.dessiner(cible, *structureActive, surbrillance);
    interface.dessiner(cible);
}

void Controleur::selectionnerStructure(TypeStructure type)
{
    if (type == typeActif)
        return;

    structuresEnAttente[typeActif] = std::move(structureActive);

    auto it = structuresEnAttente.find(type);
    if (it != structuresEnAttente.end() && it->second)
    {
        structureActive = std::move(it->second);
        structuresEnAttente.erase(it);
    }
    else
    {
        structureActive = creerStructure(type);
    }

    typeActif = type;
    sommetDeplace.reset();
    surbrillance.effacer();
    information("msg.selection", {cleNom(type)});
    interface.demanderReconstruction();
}

TypeStructure Controleur::getTypeActif() const
{
    return typeActif;
}

const Message& Controleur::getMessage() const
{
    return message;
}

const StructureDonnees& Controleur::getStructureActive() const
{
    return *structureActive;
}

Traduction& Controleur::getTraduction()
{
    return traduction;
}

void Controleur::champManquant(const std::string& cleChamp)
{
    erreur("err.champRequis", {"@" + cleChamp});
}

void Controleur::vider()
{
    preparerOperation();
    structureActive->vider();
    succes("msg.vide");
}

void Controleur::remplirAleatoirement()
{
    preparerOperation();
    structureActive->vider();

    switch (typeActif)
    {
        case TypeStructure::Array:
        {
            auto& tableau = structure<Array>();
            for (int i = 0; i < 8; i++)
                tableau.inserer(i, aleatoire(1, 99));
            break;
        }

        case TypeStructure::LinkedList:
        {
            auto& liste = structure<LinkedList>();
            for (int i = 0; i < 5; i++)
                liste.insererFin(aleatoire(1, 99));
            break;
        }

        case TypeStructure::Stack:
        {
            auto& pile = structure<Stack>();
            for (int i = 0; i < 5; i++)
                pile.push(aleatoire(1, 99));
            break;
        }

        case TypeStructure::Queue:
        {
            auto& file = structure<Queue>();
            for (int i = 0; i < 6; i++)
                file.enqueue(aleatoire(1, 99));
            break;
        }

        case TypeStructure::BinarySearchTree:
        {
            auto& arbre = structure<BinarySearchTree>();
            while (arbre.getTaille() < 10)
                arbre.inserer(aleatoire(1, 99));
            break;
        }

        case TypeStructure::Graph:
        {
            auto& graphe = structure<Graph>();
            const int n = 6;

            for (int id = 1; id <= n; id++)
                graphe.ajouterSommet(id);

            // A cycle keeps every vertex reachable, then a few random shortcuts.
            for (int id = 1; id <= n; id++)
                graphe.ajouterArete(id, id % n + 1, aleatoire(1, 15));

            for (int k = 0; k < 4; k++)
                graphe.ajouterArete(aleatoire(1, n), aleatoire(1, n), aleatoire(1, 15));

            grapheDisposerEnCercle();
            break;
        }
    }

    succes("msg.aleatoire");
}

// ==========================================
// ARRAY
// ==========================================

bool Controleur::arrayInserer(std::optional<int> indice, int valeur)
{
    preparerOperation();
    auto& tableau = structure<Array>();
    const int position = indice.value_or(tableau.getTaille());

    if (position < 0 || position > tableau.getTaille())
    {
        erreur("err.indice", {texte(position), texte(tableau.getTaille())});
        return false;
    }

    tableau.inserer(position, valeur);
    surbrillance.elements[position] = EtatVisuel::Actif;
    succes("msg.arrayInsere", {texte(valeur), texte(position)});
    return true;
}

bool Controleur::arraySupprimer(int indice)
{
    preparerOperation();
    auto& tableau = structure<Array>();

    if (tableau.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    if (indice < 0 || indice >= tableau.getTaille())
    {
        erreur("err.indice", {texte(indice), texte(tableau.getTaille() - 1)});
        return false;
    }

    const int valeur = tableau.obtenir(indice);
    tableau.supprimer(indice);
    succes("msg.arraySupprime", {texte(valeur), texte(indice)});
    return true;
}

bool Controleur::arrayRechercher(int valeur)
{
    preparerOperation();
    auto& tableau = structure<Array>();

    if (tableau.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    // Linear search: every index before the match was compared.
    const int indice = tableau.rechercher(valeur);
    const int comparaisons = indice == -1 ? tableau.getTaille() : indice + 1;

    for (int i = 0; i < comparaisons; i++)
        surbrillance.elements[i] = EtatVisuel::Compare;

    if (indice == -1)
    {
        information("msg.introuvable", {texte(valeur), texte(comparaisons)});
        return false;
    }

    surbrillance.elements[indice] = EtatVisuel::Trouve;
    succes("msg.trouveIndice", {texte(valeur), texte(indice), texte(comparaisons)});
    return true;
}

bool Controleur::arrayLire(int indice)
{
    preparerOperation();
    auto& tableau = structure<Array>();

    if (tableau.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    if (indice < 0 || indice >= tableau.getTaille())
    {
        erreur("err.indice", {texte(indice), texte(tableau.getTaille() - 1)});
        return false;
    }

    surbrillance.elements[indice] = EtatVisuel::Trouve;
    succes("msg.arrayLu", {texte(indice), texte(tableau.obtenir(indice))});
    return true;
}

// ==========================================
// LINKED LIST
// ==========================================

bool Controleur::listeInsererTete(int valeur)
{
    preparerOperation();
    structure<LinkedList>().insererDebut(valeur);
    surbrillance.elements[0] = EtatVisuel::Actif;
    succes("msg.listeTete", {texte(valeur)});
    return true;
}

bool Controleur::listeInsererQueue(int valeur)
{
    preparerOperation();
    auto& liste = structure<LinkedList>();
    liste.insererFin(valeur);
    surbrillance.elements[liste.getTaille() - 1] = EtatVisuel::Actif;
    succes("msg.listeQueue", {texte(valeur)});
    return true;
}

bool Controleur::listeSupprimer(int position)
{
    preparerOperation();
    auto& liste = structure<LinkedList>();

    if (liste.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    if (position < 0 || position >= liste.getTaille())
    {
        erreur("err.position", {texte(position), texte(liste.getTaille() - 1)});
        return false;
    }

    const int valeur = liste.obtenir(position);
    liste.supprimer(position);
    succes("msg.listeSupprime", {texte(valeur), texte(position)});
    return true;
}

bool Controleur::listeRechercher(int valeur)
{
    preparerOperation();
    auto& liste = structure<LinkedList>();

    if (liste.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    const int position = liste.rechercher(valeur);
    const int comparaisons = position == -1 ? liste.getTaille() : position + 1;

    for (int i = 0; i < comparaisons; i++)
        surbrillance.elements[i] = EtatVisuel::Compare;

    if (position == -1)
    {
        information("msg.introuvable", {texte(valeur), texte(comparaisons)});
        return false;
    }

    surbrillance.elements[position] = EtatVisuel::Trouve;
    succes("msg.trouvePosition", {texte(valeur), texte(position), texte(comparaisons)});
    return true;
}

// ==========================================
// STACK
// ==========================================

bool Controleur::pileEmpiler(int valeur)
{
    preparerOperation();
    auto& pile = structure<Stack>();
    pile.push(valeur);
    surbrillance.elements[pile.getTaille() - 1] = EtatVisuel::Actif;
    succes("msg.empile", {texte(valeur)});
    return true;
}

bool Controleur::pileDepiler()
{
    preparerOperation();
    auto& pile = structure<Stack>();

    if (pile.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    const int valeur = pile.peek();
    pile.pop();
    succes("msg.depile", {texte(valeur)});
    return true;
}

bool Controleur::pileSommet()
{
    preparerOperation();
    auto& pile = structure<Stack>();

    if (pile.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    surbrillance.elements[pile.getTaille() - 1] = EtatVisuel::Trouve;
    succes("msg.sommetPile", {texte(pile.peek())});
    return true;
}

// ==========================================
// QUEUE
// ==========================================

bool Controleur::fileEnfiler(int valeur)
{
    preparerOperation();
    auto& file = structure<Queue>();
    file.enqueue(valeur);
    surbrillance.elements[file.getTaille() - 1] = EtatVisuel::Actif;
    succes("msg.enfile", {texte(valeur)});
    return true;
}

bool Controleur::fileDefiler()
{
    preparerOperation();
    auto& file = structure<Queue>();

    if (file.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    const int valeur = file.front();
    file.dequeue();
    succes("msg.defile", {texte(valeur)});
    return true;
}

bool Controleur::filePremier()
{
    preparerOperation();
    auto& file = structure<Queue>();

    if (file.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    surbrillance.elements[0] = EtatVisuel::Trouve;
    succes("msg.premier", {texte(file.front())});
    return true;
}

// ==========================================
// BINARY SEARCH TREE
// ==========================================

bool Controleur::arbreInserer(int valeur)
{
    preparerOperation();
    auto& arbre = structure<BinarySearchTree>();

    if (arbre.rechercher(valeur))
    {
        for (int v : arbre.cheminRecherche(valeur))
            surbrillance.elements[v] = EtatVisuel::Compare;
        surbrillance.elements[valeur] = EtatVisuel::Trouve;

        erreur("err.arbreDoublon", {texte(valeur)});
        return false;
    }

    arbre.inserer(valeur);

    const std::vector<int> chemin = arbre.cheminRecherche(valeur);
    for (int v : chemin)
        surbrillance.elements[v] = EtatVisuel::Compare;
    surbrillance.elements[valeur] = EtatVisuel::Actif;

    succes("msg.arbreInsere", {texte(valeur), texte(static_cast<int>(chemin.size()) - 1)});
    return true;
}

bool Controleur::arbreSupprimer(int valeur)
{
    preparerOperation();
    auto& arbre = structure<BinarySearchTree>();

    if (!arbre.supprimer(valeur))
    {
        erreur("err.arbreAbsent", {texte(valeur)});
        return false;
    }

    succes("msg.arbreSupprime", {texte(valeur)});
    return true;
}

bool Controleur::arbreRechercher(int valeur)
{
    preparerOperation();
    auto& arbre = structure<BinarySearchTree>();

    if (arbre.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    const std::vector<int> chemin = arbre.cheminRecherche(valeur);
    const int comparaisons = static_cast<int>(chemin.size());

    for (int v : chemin)
        surbrillance.elements[v] = EtatVisuel::Compare;

    if (chemin.empty() || chemin.back() != valeur)
    {
        information("msg.introuvable", {texte(valeur), texte(comparaisons)});
        return false;
    }

    surbrillance.elements[valeur] = EtatVisuel::Trouve;
    succes("msg.arbreTrouve", {texte(valeur), texte(comparaisons)});
    return true;
}

bool Controleur::arbreParcoursInfixe()
{
    preparerOperation();
    auto& arbre = structure<BinarySearchTree>();

    if (arbre.estVide())
    {
        erreur("err.structureVide");
        return false;
    }

    const std::vector<int> ordre = arbre.parcoursInfixe();

    for (std::size_t i = 0; i < ordre.size(); i++)
    {
        surbrillance.elements[ordre[i]] = EtatVisuel::Trouve;
        surbrillance.etiquettes[ordre[i]] = std::to_string(i + 1);
    }

    succes("msg.infixe", {joindre(ordre, " ")});
    return true;
}

// ==========================================
// GRAPH
// ==========================================

sf::Vector2f Controleur::positionLibre(const Graph& graphe) const
{
    const sf::Vector2f taille = visualiseur.getZone().size;
    const sf::Vector2f centre(taille.x / 2.f, taille.y / 2.f + 4.f);
    const float rayonMax = std::max(60.f, std::min(taille.x - 140.f, taille.y - 170.f) / 2.f);
    const float distanceMin = Visualiseur::RAYON_SOMMET * 3.f;

    auto estLibre = [&](sf::Vector2f p)
    {
        for (const auto& sommet : graphe.getSommets())
        {
            const sf::Vector2f autre = visualiseur.limiterAuCanvas({sommet->x, sommet->y});
            if (std::hypot(p.x - autre.x, p.y - autre.y) < distanceMin)
                return false;
        }
        return true;
    };

    // Try slots on concentric rings first, so new vertices land in a tidy pattern.
    const std::pair<float, int> anneaux[] = {{1.f, 12}, {0.55f, 8}, {0.f, 1}};
    const float pi = 3.14159265f;

    for (const auto& [facteur, emplacements] : anneaux)
    {
        for (int k = 0; k < emplacements; k++)
        {
            const float angle = -pi / 2.f + 2.f * pi * static_cast<float>(k) / static_cast<float>(emplacements);
            const sf::Vector2f p = visualiseur.limiterAuCanvas(
                {centre.x + rayonMax * facteur * std::cos(angle),
                 centre.y + rayonMax * facteur * std::sin(angle)});

            if (estLibre(p))
                return p;
        }
    }

    for (int essai = 0; essai < 300; essai++)
    {
        std::uniform_real_distribution<float> x(0.f, taille.x);
        std::uniform_real_distribution<float> y(0.f, taille.y);
        std::mt19937 copie(static_cast<unsigned int>(essai * 7919 + graphe.getTaille()));
        const sf::Vector2f p = visualiseur.limiterAuCanvas({x(copie), y(copie)});

        if (estLibre(p))
            return p;
    }

    return centre;
}

bool Controleur::grapheAjouterSommet(int id)
{
    preparerOperation();
    auto& graphe = structure<Graph>();

    if (graphe.contientSommet(id))
    {
        surbrillance.elements[id] = EtatVisuel::Trouve;
        erreur("err.sommetExiste", {texte(id)});
        return false;
    }

    const sf::Vector2f position = positionLibre(graphe);
    graphe.ajouterSommet(id, position.x, position.y);
    surbrillance.elements[id] = EtatVisuel::Actif;
    succes("msg.sommetAjoute", {texte(id)});
    return true;
}

bool Controleur::grapheSupprimerSommet(int id)
{
    preparerOperation();

    if (!structure<Graph>().supprimerSommet(id))
    {
        erreur("err.sommetAbsent", {texte(id)});
        return false;
    }

    succes("msg.sommetSupprime", {texte(id)});
    return true;
}

bool Controleur::grapheAjouterArete(int source, int destination, int poids)
{
    preparerOperation();
    auto& graphe = structure<Graph>();

    if (!graphe.contientSommet(source))
    {
        erreur("err.sommetAbsent", {texte(source)});
        return false;
    }

    if (!graphe.contientSommet(destination))
    {
        erreur("err.sommetAbsent", {texte(destination)});
        return false;
    }

    if (source == destination)
    {
        erreur("err.boucle");
        return false;
    }

    if (poids < 0)
    {
        erreur("err.poidsNegatif");
        return false;
    }

    if (graphe.contientArete(source, destination))
    {
        surbrillance.aretes.insert({source, destination});
        erreur("err.areteExiste", {texte(source), texte(destination)});
        return false;
    }

    graphe.ajouterArete(source, destination, poids);
    surbrillance.aretes.insert({source, destination});
    surbrillance.elements[source] = EtatVisuel::Actif;
    surbrillance.elements[destination] = EtatVisuel::Actif;
    succes("msg.areteAjoutee", {texte(source), texte(destination), texte(poids)});
    return true;
}

bool Controleur::grapheSupprimerArete(int source, int destination)
{
    preparerOperation();

    if (!structure<Graph>().supprimerArete(source, destination))
    {
        erreur("err.areteAbsente", {texte(source), texte(destination)});
        return false;
    }

    succes("msg.areteSupprimee", {texte(source), texte(destination)});
    return true;
}

bool Controleur::grapheBFS(int depart)
{
    preparerOperation();
    auto& graphe = structure<Graph>();

    if (!graphe.contientSommet(depart))
    {
        erreur("err.sommetAbsent", {texte(depart)});
        return false;
    }

    const ResultatParcours resultat = graphe.BFS(depart);

    for (std::size_t i = 0; i < resultat.ordre.size(); i++)
    {
        surbrillance.elements[resultat.ordre[i]] = EtatVisuel::Trouve;
        surbrillance.etiquettes[resultat.ordre[i]] = "#" + std::to_string(i + 1);
    }

    surbrillance.elements[depart] = EtatVisuel::Actif;
    surbrillance.aretes.insert(resultat.aretesArbre.begin(), resultat.aretesArbre.end());
    succes("msg.bfs", {texte(depart), joindre(resultat.ordre, " → ")});
    return true;
}

bool Controleur::grapheDFS(int depart)
{
    preparerOperation();
    auto& graphe = structure<Graph>();

    if (!graphe.contientSommet(depart))
    {
        erreur("err.sommetAbsent", {texte(depart)});
        return false;
    }

    const ResultatParcours resultat = graphe.DFS(depart);

    for (std::size_t i = 0; i < resultat.ordre.size(); i++)
    {
        surbrillance.elements[resultat.ordre[i]] = EtatVisuel::Trouve;
        surbrillance.etiquettes[resultat.ordre[i]] = "#" + std::to_string(i + 1);
    }

    surbrillance.elements[depart] = EtatVisuel::Actif;
    surbrillance.aretes.insert(resultat.aretesArbre.begin(), resultat.aretesArbre.end());
    succes("msg.dfs", {texte(depart), joindre(resultat.ordre, " → ")});
    return true;
}

bool Controleur::grapheDijkstra(int depart)
{
    preparerOperation();
    auto& graphe = structure<Graph>();

    if (!graphe.contientSommet(depart))
    {
        erreur("err.sommetAbsent", {texte(depart)});
        return false;
    }

    const ResultatDijkstra resultat = graphe.Dijkstra(depart);

    for (const auto& sommet : graphe.getSommets())
    {
        auto it = resultat.distances.find(sommet->id);

        if (it == resultat.distances.end())
        {
            surbrillance.etiquettes[sommet->id] = "∞";
        }
        else
        {
            surbrillance.elements[sommet->id] = EtatVisuel::Trouve;
            surbrillance.etiquettes[sommet->id] = "d = " + std::to_string(it->second);
        }
    }

    surbrillance.elements[depart] = EtatVisuel::Actif;
    surbrillance.aretes.insert(resultat.aretesArbre.begin(), resultat.aretesArbre.end());
    succes("msg.dijkstra", {texte(depart)});
    return true;
}

void Controleur::grapheDisposerEnCercle()
{
    auto& graphe = structure<Graph>();

    std::vector<int> ids;
    for (const auto& sommet : graphe.getSommets())
        ids.push_back(sommet->id);

    std::sort(ids.begin(), ids.end());

    const sf::Vector2f taille = visualiseur.getZone().size;
    const sf::Vector2f centre(taille.x / 2.f, taille.y / 2.f + 4.f);
    const float rayon = std::max(60.f, std::min(taille.x - 140.f, taille.y - 170.f) / 2.f);
    const float pi = 3.14159265f;
    const std::size_t n = ids.size();

    for (std::size_t i = 0; i < n; i++)
    {
        const float angle = -pi / 2.f + 2.f * pi * static_cast<float>(i) / static_cast<float>(n);
        const sf::Vector2f p = n == 1
            ? centre
            : sf::Vector2f(centre.x + rayon * std::cos(angle), centre.y + rayon * std::sin(angle));
        const sf::Vector2f limite = visualiseur.limiterAuCanvas(p);
        graphe.deplacerSommet(ids[i], limite.x, limite.y);
    }

    information("msg.cercle");
}

void Controleur::gererDeplacementSommet(const sf::Event& evenement)
{
    auto& graphe = structure<Graph>();

    if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
    {
        const sf::Vector2f point(clic->position);

        if (clic->button != sf::Mouse::Button::Left || !visualiseur.getZone().contains(point))
            return;

        sommetDeplace = visualiseur.sommetALaPosition(graphe, point);

        if (sommetDeplace)
        {
            const Sommet* sommet = graphe.rechercherSommet(*sommetDeplace);
            const sf::Vector2f centre = visualiseur.limiterAuCanvas({sommet->x, sommet->y});
            decalageDeplacement = visualiseur.versLocal(point) - centre;
        }
    }
    else if (const auto* mouvement = evenement.getIf<sf::Event::MouseMoved>())
    {
        if (!sommetDeplace)
            return;

        const sf::Vector2f local = visualiseur.limiterAuCanvas(
            visualiseur.versLocal(sf::Vector2f(mouvement->position)) - decalageDeplacement);
        graphe.deplacerSommet(*sommetDeplace, local.x, local.y);
    }
    else if (evenement.is<sf::Event::MouseButtonReleased>())
    {
        sommetDeplace.reset();
    }
}
