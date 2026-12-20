#include "dataviz/visualization/Traduction.h"

#include <unordered_map>

namespace
{
    struct Entree
    {
        const char* francais;
        const char* anglais;
    };

    const std::unordered_map<std::string, Entree>& table()
    {
        static const std::unordered_map<std::string, Entree> entrees = {
            // Top bar
            {"app.sousTitre", {"Visualiseur de structures", "Data structures visualizer"}},
            {"langue.bouton", {"Langue : FR", "Language: EN"}},

            {"onglet.array", {"Tableau", "Array"}},
            {"onglet.liste", {"Liste chaînée", "Linked List"}},
            {"onglet.pile", {"Pile", "Stack"}},
            {"onglet.file", {"File", "Queue"}},
            {"onglet.arbre", {"Arbre (ABR)", "BST"}},
            {"onglet.graphe", {"Graphe", "Graph"}},

            // Panel descriptions
            {"desc.array", {"Tableau dynamique : accès direct à chaque élément par son indice.",
                            "Dynamic array: direct access to each element by its index."}},
            {"desc.liste", {"Chaque nœud contient une valeur et un pointeur vers le nœud suivant.",
                            "Each node holds a value and a pointer to the next node."}},
            {"desc.pile", {"LIFO : le dernier élément empilé est le premier dépilé.",
                           "LIFO: the last element pushed is the first one popped."}},
            {"desc.file", {"FIFO : le premier élément enfilé est le premier défilé.",
                           "FIFO: the first element enqueued is the first one dequeued."}},
            {"desc.arbre", {"Arbre binaire de recherche : gauche < nœud < droite.",
                            "Binary search tree: left < node < right."}},
            {"desc.graphe", {"Graphe orienté et pondéré (poids ≥ 0).",
                             "Directed weighted graph (weights ≥ 0)."}},

            // Panel sections
            {"section.operations", {"Opérations", "Operations"}},
            {"section.outils", {"Outils", "Tools"}},
            {"section.sommets", {"Sommets", "Vertices"}},
            {"section.aretes", {"Arêtes", "Edges"}},
            {"section.algorithmes", {"Algorithmes", "Algorithms"}},

            // Fields
            {"champ.valeur", {"Valeur", "Value"}},
            {"champ.indice", {"Indice", "Index"}},
            {"champ.position", {"Position", "Position"}},
            {"champ.sommet", {"Sommet", "Vertex"}},
            {"champ.source", {"Source", "Source"}},
            {"champ.destination", {"Dest.", "Dest."}},
            {"champ.poids", {"Poids", "Weight"}},

            {"exemple.valeur", {"ex. 42", "e.g. 42"}},
            {"exemple.fin", {"vide = fin", "empty = end"}},
            {"exemple.zero", {"ex. 0", "e.g. 0"}},
            {"exemple.un", {"1", "1"}},

            {"aide.depart", {"Le départ est le sommet du champ Source.",
                             "The start vertex is taken from the Source field."}},
            {"aide.entree", {"Entrée : action principale   Tab : champ suivant",
                             "Enter: main action   Tab: next field"}},
            {"aide.glisser", {"Glissez les sommets avec la souris", "Drag vertices with the mouse"}},

            // Buttons
            {"bouton.inserer", {"Insérer", "Insert"}},
            {"bouton.supprimer", {"Supprimer", "Delete"}},
            {"bouton.rechercher", {"Rechercher", "Search"}},
            {"bouton.lire", {"Lire", "Get"}},
            {"bouton.vider", {"Vider", "Clear"}},
            {"bouton.aleatoire", {"Aléatoire", "Random"}},
            {"bouton.insererTete", {"Insérer tête", "Insert head"}},
            {"bouton.insererQueue", {"Insérer queue", "Insert tail"}},
            {"bouton.empiler", {"Empiler", "Push"}},
            {"bouton.depiler", {"Dépiler", "Pop"}},
            {"bouton.sommetPile", {"Sommet", "Peek"}},
            {"bouton.enfiler", {"Enfiler", "Enqueue"}},
            {"bouton.defiler", {"Défiler", "Dequeue"}},
            {"bouton.premier", {"Premier", "Front"}},
            {"bouton.infixe", {"Parcours infixe", "Inorder"}},
            {"bouton.ajouter", {"Ajouter", "Add"}},
            {"bouton.bfs", {"BFS", "BFS"}},
            {"bouton.dfs", {"DFS", "DFS"}},
            {"bouton.dijkstra", {"Dijkstra", "Dijkstra"}},
            {"bouton.cercle", {"Cercle", "Circle"}},

            // Canvas
            {"canvas.vide", {"Structure vide : utilisez le panneau de gauche pour ajouter des éléments.",
                             "Empty structure: use the left panel to add elements."}},
            {"canvas.taille", {"Taille : {0}", "Size: {0}"}},
            {"canvas.graphe", {"Sommets : {0}    Arêtes : {1}", "Vertices: {0}    Edges: {1}"}},
            {"legende.actif", {"Inséré / actif", "Inserted / active"}},
            {"legende.trouve", {"Trouvé / visité", "Found / visited"}},
            {"legende.compare", {"Comparé", "Compared"}},
            {"etiquette.sommet", {"SOMMET", "TOP"}},
            {"etiquette.tete", {"TÊTE", "HEAD"}},
            {"etiquette.debut", {"DÉBUT", "FRONT"}},
            {"etiquette.fin", {"FIN", "REAR"}},
            {"etiquette.racine", {"racine", "root"}},

            // Status messages
            {"msg.pret", {"Prêt. Choisissez une structure et une opération.",
                          "Ready. Pick a structure and an operation."}},
            {"msg.selection", {"Structure sélectionnée : {0}.", "Selected structure: {0}."}},
            {"msg.vide", {"Structure vidée.", "Structure cleared."}},
            {"msg.aleatoire", {"Structure remplie avec des valeurs aléatoires.",
                               "Structure filled with random values."}},

            {"err.champRequis", {"Remplissez le champ « {0} ».", "Fill in the \"{0}\" field."}},
            {"err.structureVide", {"La structure est vide.", "The structure is empty."}},
            {"err.indice", {"Indice {0} invalide : il doit être entre 0 et {1}.",
                            "Invalid index {0}: it must be between 0 and {1}."}},
            {"err.position", {"Position {0} invalide : elle doit être entre 0 et {1}.",
                              "Invalid position {0}: it must be between 0 and {1}."}},

            {"msg.arrayInsere", {"Valeur {0} insérée à l'indice {1}.", "Value {0} inserted at index {1}."}},
            {"msg.arraySupprime", {"Valeur {0} supprimée de l'indice {1}.", "Value {0} removed from index {1}."}},
            {"msg.arrayLu", {"Élément à l'indice {0} : {1}.", "Element at index {0}: {1}."}},
            {"msg.trouveIndice", {"Valeur {0} trouvée à l'indice {1} après {2} comparaison(s).",
                                  "Value {0} found at index {1} after {2} comparison(s)."}},
            {"msg.trouvePosition", {"Valeur {0} trouvée à la position {1} après {2} comparaison(s).",
                                    "Value {0} found at position {1} after {2} comparison(s)."}},
            {"msg.introuvable", {"Valeur {0} introuvable après {1} comparaison(s).",
                                 "Value {0} not found after {1} comparison(s)."}},

            {"msg.listeTete", {"Valeur {0} insérée en tête de liste.", "Value {0} inserted at the head."}},
            {"msg.listeQueue", {"Valeur {0} insérée en queue de liste.", "Value {0} inserted at the tail."}},
            {"msg.listeSupprime", {"Nœud {0} supprimé (position {1}).", "Node {0} removed (position {1})."}},

            {"msg.empile", {"{0} empilé au sommet.", "{0} pushed on top."}},
            {"msg.depile", {"{0} dépilé.", "{0} popped."}},
            {"msg.sommetPile", {"Sommet de la pile : {0}.", "Top of the stack: {0}."}},

            {"msg.enfile", {"{0} ajouté en fin de file.", "{0} added at the rear."}},
            {"msg.defile", {"{0} retiré du début de la file.", "{0} removed from the front."}},
            {"msg.premier", {"Premier élément de la file : {0}.", "Front of the queue: {0}."}},

            {"msg.arbreInsere", {"Valeur {0} insérée à la profondeur {1}.", "Value {0} inserted at depth {1}."}},
            {"err.arbreDoublon", {"La valeur {0} existe déjà dans l'arbre.", "Value {0} is already in the tree."}},
            {"msg.arbreSupprime", {"Valeur {0} supprimée de l'arbre.", "Value {0} deleted from the tree."}},
            {"err.arbreAbsent", {"La valeur {0} n'est pas dans l'arbre.", "Value {0} is not in the tree."}},
            {"msg.arbreTrouve", {"Valeur {0} trouvée après {1} comparaison(s).",
                                 "Value {0} found after {1} comparison(s)."}},
            {"msg.infixe", {"Parcours infixe (ordre croissant) : {0}", "Inorder traversal (sorted): {0}"}},

            {"msg.sommetAjoute", {"Sommet {0} ajouté.", "Vertex {0} added."}},
            {"err.sommetExiste", {"Le sommet {0} existe déjà.", "Vertex {0} already exists."}},
            {"msg.sommetSupprime", {"Sommet {0} et ses arêtes supprimés.", "Vertex {0} and its edges removed."}},
            {"err.sommetAbsent", {"Le sommet {0} n'existe pas.", "Vertex {0} does not exist."}},
            {"msg.areteAjoutee", {"Arête {0} → {1} (poids {2}) ajoutée.", "Edge {0} → {1} (weight {2}) added."}},
            {"err.areteExiste", {"L'arête {0} → {1} existe déjà.", "Edge {0} → {1} already exists."}},
            {"err.boucle", {"Une arête doit relier deux sommets différents.",
                            "An edge must connect two different vertices."}},
            {"err.poidsNegatif", {"Le poids doit être positif ou nul.", "The weight must be zero or positive."}},
            {"msg.areteSupprimee", {"Arête {0} → {1} supprimée.", "Edge {0} → {1} removed."}},
            {"err.areteAbsente", {"L'arête {0} → {1} n'existe pas.", "Edge {0} → {1} does not exist."}},
            {"msg.bfs", {"BFS depuis {0} : {1}", "BFS from {0}: {1}"}},
            {"msg.dfs", {"DFS depuis {0} : {1}", "DFS from {0}: {1}"}},
            {"msg.dijkstra", {"Dijkstra depuis {0} : distance minimale affichée sous chaque sommet (∞ = inaccessible).",
                              "Dijkstra from {0}: shortest distance shown under each vertex (∞ = unreachable)."}},
            {"msg.cercle", {"Sommets disposés en cercle.", "Vertices arranged in a circle."}},
        };

        return entrees;
    }
}

Langue Traduction::getLangue() const
{
    return langue;
}

void Traduction::setLangue(Langue nouvelleLangue)
{
    langue = nouvelleLangue;
}

void Traduction::basculer()
{
    langue = (langue == Langue::Francais) ? Langue::Anglais : Langue::Francais;
}

std::string Traduction::brut(const std::string& cle) const
{
    const auto& entrees = table();
    auto it = entrees.find(cle);

    if (it == entrees.end())
        return cle;

    return langue == Langue::Francais ? it->second.francais : it->second.anglais;
}

sf::String Traduction::texte(const std::string& cle) const
{
    return depuisUtf8(brut(cle));
}

sf::String Traduction::formater(const std::string& cle,
                                const std::vector<std::string>& arguments) const
{
    std::string resultat = brut(cle);

    for (std::size_t i = 0; i < arguments.size(); i++)
    {
        const std::string marqueur = "{" + std::to_string(i) + "}";
        std::string valeur = arguments[i];

        if (!valeur.empty() && valeur[0] == '@')
            valeur = brut(valeur.substr(1));

        std::size_t position = resultat.find(marqueur);

        while (position != std::string::npos)
        {
            resultat.replace(position, marqueur.size(), valeur);
            position = resultat.find(marqueur, position + valeur.size());
        }
    }

    return depuisUtf8(resultat);
}

sf::String Traduction::depuisUtf8(const std::string& texte)
{
    return sf::String::fromUtf8(texte.begin(), texte.end());
}
