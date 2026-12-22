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
            // ---------- Application ----------
            {"app.sousTitre", {"VISUALISEUR DE STRUCTURES DE DONNÉES", "DATA STRUCTURES VISUALIZER"}},
            {"langue.bouton", {"Langue : FR", "Language: EN"}},
            {"theme.versClair", {"Thème clair", "Light theme"}},
            {"theme.versSombre", {"Thème sombre", "Dark theme"}},

            // ---------- Home page ----------
            {"accueil.sousTitre", {"Visualisez et animez les structures de données et les algorithmes",
                                   "Visualize and animate data structures and algorithms"}},
            {"accueil.accroche", {"Insérez, supprimez, recherchez, triez : tout se voit, étape par étape.",
                                  "Insert, delete, search, sort: watch everything happen, step by step."}},
            {"accueil.choisir", {"CHOISISSEZ UNE STRUCTURE", "CHOOSE A STRUCTURE"}},
            {"accueil.guide", {"Guide", "Guide"}},
            {"accueil.quitter", {"Quitter", "Quit"}},
            {"accueil.boutonCredits", {"Crédits", "Credits"}},

            {"credits.titre", {"Crédits", "Credits"}},
            {"credits.projet", {"Projet réalisé par le Groupe 5", "Project built by Group 5"}},
            {"credits.code", {"Code Apogée : {0}", "Apogée code: {0}"}},

            {"carte.array.desc", {"Cases numérotées : accès direct à chaque élément par son indice.",
                                  "Numbered slots: direct access to every element by its index."}},
            {"carte.array.algos", {"Tris : bulles, sélection, insertion, fusion, rapide  ·  Recherche : linéaire, dichotomique",
                                   "Sorting: bubble, selection, insertion, merge, quick  ·  Search: linear, binary"}},
            {"carte.liste.desc", {"Des nœuds reliés par des pointeurs : chaque nœud connaît le suivant.",
                                  "Nodes linked by pointers: every node knows the next one."}},
            {"carte.liste.algos", {"Milieu (deux pointeurs)  ·  Inversion  ·  Recherche",
                                   "Middle (two pointers)  ·  Reversal  ·  Search"}},
            {"carte.pile.desc", {"Dernier arrivé, premier sorti (LIFO) : comme une pile d'assiettes.",
                                 "Last in, first out (LIFO): like a pile of plates."}},
            {"carte.pile.algos", {"Empiler  ·  Dépiler  ·  Sommet", "Push  ·  Pop  ·  Peek"}},
            {"carte.file.desc", {"Premier arrivé, premier sorti (FIFO) : comme une file d'attente.",
                                 "First in, first out (FIFO): like a waiting line."}},
            {"carte.file.algos", {"Enfiler  ·  Défiler  ·  Premier", "Enqueue  ·  Dequeue  ·  Front"}},
            {"carte.arbre.desc", {"Arbre binaire de recherche : à gauche plus petit, à droite plus grand.",
                                  "Binary search tree: smaller on the left, larger on the right."}},
            {"carte.arbre.algos", {"Parcours : préfixe, infixe, suffixe, en largeur  ·  Min, max, hauteur",
                                   "Traversals: pre, in, post, level order  ·  Min, max, height"}},
            {"carte.graphe.desc", {"Sommets et arêtes pondérées (graphe orienté). Déplacez les sommets à la souris.",
                                   "Vertices and weighted edges (directed graph). Drag the vertices with the mouse."}},
            {"carte.graphe.algos", {"BFS  ·  DFS  ·  Dijkstra  ·  Tri topologique",
                                    "BFS  ·  DFS  ·  Dijkstra  ·  Topological sort"}},

            {"guide.1", {"Clic droit sur un élément ou sur le fond : un menu propose les actions (insérer, supprimer, rechercher...).",
                         "Right-click an element or the background: a menu offers the actions (insert, delete, search...)."}},
            {"guide.2", {"Clic gauche pour sélectionner un élément, puis la touche Suppr pour le supprimer.",
                         "Left-click to select an element, then press Delete to remove it."}},
            {"guide.7", {"Glissez un élément du tableau ou de la liste vers une autre place. Tirez le sommet de la pile ou le début de la file pour le retirer.",
                         "Drag an array or list element to another place. Pull out the top of the stack or the front of the queue to remove it."}},
            {"guide.3", {"Graphe : glissez les sommets, double-clic sur le fond pour ajouter un sommet, clic droit sur un sommet pour créer une arête.",
                         "Graph: drag vertices, double-click the background to add a vertex, right-click a vertex to create an edge."}},
            {"guide.4", {"Lancez un algorithme depuis le panneau de gauche : l'animation montre chaque étape avec une explication.",
                         "Start an algorithm from the left panel: the animation shows each step with an explanation."}},
            {"guide.5", {"Barre de lecture : pause, pas à pas, vitesse. Raccourcis : Espace, flèche gauche et droite.",
                         "Playback bar: pause, step by step, speed. Shortcuts: Space, left and right arrows."}},
            {"guide.6", {"Le bouton Langue (en haut à droite) bascule entre le français et l'anglais à tout moment.",
                         "The Language button (top right) switches between French and English at any time."}},
            {"guide.fermer", {"Cliquez n'importe où pour fermer", "Click anywhere to close"}},

            // ---------- Tabs and panel ----------
            {"onglet.array", {"Tableau", "Array"}},
            {"onglet.liste", {"Liste chaînée", "Linked List"}},
            {"onglet.pile", {"Pile", "Stack"}},
            {"onglet.file", {"File", "Queue"}},
            {"onglet.arbre", {"Arbre (ABR)", "BST"}},
            {"onglet.graphe", {"Graphe", "Graph"}},

            {"desc.array", {"Accès direct à chaque élément par son indice.", "Direct access to each element by its index."}},
            {"desc.liste", {"Chaque nœud contient une valeur et un pointeur vers le suivant.",
                            "Each node holds a value and a pointer to the next one."}},
            {"desc.pile", {"LIFO : le dernier empilé est le premier dépilé.", "LIFO: the last pushed is the first popped."}},
            {"desc.file", {"FIFO : le premier enfilé est le premier défilé.", "FIFO: the first enqueued is the first dequeued."}},
            {"desc.arbre", {"Gauche < nœud < droite pour chaque nœud.", "Left < node < right for every node."}},
            {"desc.graphe", {"Graphe orienté pondéré (poids ≥ 0).", "Directed weighted graph (weights ≥ 0)."}},

            {"section.operations", {"OPÉRATIONS", "OPERATIONS"}},
            {"section.outils", {"OUTILS", "TOOLS"}},
            {"section.sommets", {"SOMMETS", "VERTICES"}},
            {"section.aretes", {"ARÊTES", "EDGES"}},
            {"section.algorithmes", {"ALGORITHMES", "ALGORITHMS"}},
            {"section.tris", {"TRIS", "SORTING"}},
            {"section.recherches", {"RECHERCHES", "SEARCHING"}},
            {"section.parcours", {"PARCOURS ET ANALYSE", "TRAVERSALS & ANALYSIS"}},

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

            {"bouton.inserer", {"Insérer", "Insert"}},
            {"bouton.supprimer", {"Supprimer", "Delete"}},
            {"bouton.rechercher", {"Rechercher", "Search"}},
            {"bouton.lire", {"Lire", "Get"}},
            {"bouton.vider", {"Vider", "Clear"}},
            {"bouton.aleatoire", {"Aléatoire", "Random"}},
            {"bouton.insererTete", {"En tête", "At head"}},
            {"bouton.insererQueue", {"En queue", "At tail"}},
            {"bouton.insererPosition", {"À la position", "At position"}},
            {"bouton.empiler", {"Empiler", "Push"}},
            {"bouton.depiler", {"Dépiler", "Pop"}},
            {"bouton.sommetPile", {"Sommet", "Peek"}},
            {"bouton.enfiler", {"Enfiler", "Enqueue"}},
            {"bouton.defiler", {"Défiler", "Dequeue"}},
            {"bouton.premier", {"Premier", "Front"}},
            {"bouton.ajouter", {"Ajouter", "Add"}},
            {"bouton.cercle", {"Cercle", "Circle"}},
            {"bouton.valider", {"Valider", "OK"}},
            {"bouton.annuler", {"Annuler", "Cancel"}},

            // ---------- Algorithm names and complexities ----------
            {"algo.bulles", {"Tri à bulles", "Bubble sort"}},
            {"algo.selection", {"Tri par sélection", "Selection sort"}},
            {"algo.insertion", {"Tri par insertion", "Insertion sort"}},
            {"algo.fusion", {"Tri fusion", "Merge sort"}},
            {"algo.rapide", {"Tri rapide", "Quick sort"}},
            {"algo.lineaire", {"Recherche linéaire", "Linear search"}},
            {"algo.dichotomique", {"Dichotomique", "Binary search"}},
            {"algo.milieu", {"Milieu", "Middle node"}},
            {"algo.inverser", {"Inverser", "Reverse"}},
            {"algo.prefixe", {"Préfixe", "Preorder"}},
            {"algo.infixe", {"Infixe", "Inorder"}},
            {"algo.suffixe", {"Suffixe", "Postorder"}},
            {"algo.largeur", {"En largeur", "Level order"}},
            {"algo.minimum", {"Minimum", "Minimum"}},
            {"algo.maximum", {"Maximum", "Maximum"}},
            {"algo.hauteur", {"Hauteur", "Height"}},
            {"algo.bfs", {"BFS (largeur)", "BFS"}},
            {"algo.dfs", {"DFS (profondeur)", "DFS"}},
            {"algo.dijkstra", {"Dijkstra", "Dijkstra"}},
            {"algo.topologique", {"Tri topologique", "Topological sort"}},

            {"algo.bulles.o", {"O(n²)", "O(n²)"}},
            {"algo.selection.o", {"O(n²)", "O(n²)"}},
            {"algo.insertion.o", {"O(n²)", "O(n²)"}},
            {"algo.fusion.o", {"O(n log n)", "O(n log n)"}},
            {"algo.rapide.o", {"O(n log n) en moyenne", "O(n log n) on average"}},
            {"algo.lineaire.o", {"O(n)", "O(n)"}},
            {"algo.dichotomique.o", {"O(log n)", "O(log n)"}},
            {"algo.milieu.o", {"O(n)", "O(n)"}},
            {"algo.inverser.o", {"O(n)", "O(n)"}},
            {"algo.prefixe.o", {"O(n)", "O(n)"}},
            {"algo.infixe.o", {"O(n)", "O(n)"}},
            {"algo.suffixe.o", {"O(n)", "O(n)"}},
            {"algo.largeur.o", {"O(n)", "O(n)"}},
            {"algo.minimum.o", {"O(h)", "O(h)"}},
            {"algo.maximum.o", {"O(h)", "O(h)"}},
            {"algo.hauteur.o", {"O(n)", "O(n)"}},
            {"algo.bfs.o", {"O(V + E)", "O(V + E)"}},
            {"algo.dfs.o", {"O(V + E)", "O(V + E)"}},
            {"algo.dijkstra.o", {"O((V + E) log V)", "O((V + E) log V)"}},
            {"algo.topologique.o", {"O(V + E)", "O(V + E)"}},

            // ---------- Canvas ----------
            {"canvas.vide", {"Structure vide : faites un clic droit ici pour insérer un élément, ou utilisez le panneau de gauche.",
                             "Empty structure: right-click here to insert an element, or use the left panel."}},
            {"canvas.taille", {"Taille : {0}", "Size: {0}"}},
            {"canvas.graphe", {"Sommets : {0}   Arêtes : {1}", "Vertices: {0}   Edges: {1}"}},
            {"aide.clicDroit", {"Glisser : déplacer  ·  Clic droit : actions", "Drag: move  ·  Right-click: actions"}},
            {"aide.pile", {"Tirez le sommet pour dépiler  ·  Clic droit : actions", "Pull the top out to pop  ·  Right-click: actions"}},
            {"aide.file", {"Tirez le premier pour défiler  ·  Clic droit : actions", "Pull the front out to dequeue  ·  Right-click: actions"}},
            {"aide.arbre", {"Clic droit : actions", "Right-click: actions"}},
            {"aide.graphe", {"Clic droit : actions  ·  Double-clic : ajouter un sommet  ·  Glisser : déplacer",
                             "Right-click: actions  ·  Double-click: add a vertex  ·  Drag: move"}},
            {"legende.actif", {"Actif / inséré", "Active / inserted"}},
            {"legende.compare", {"Comparé", "Compared"}},
            {"legende.trouve", {"Trouvé / terminé", "Found / done"}},
            {"legende.supprime", {"Supprimé", "Removed"}},
            {"etiquette.sommet", {"SOMMET", "TOP"}},
            {"etiquette.tete", {"TÊTE", "HEAD"}},
            {"etiquette.debut", {"DÉBUT", "FRONT"}},
            {"etiquette.fin", {"FIN", "REAR"}},
            {"etiquette.racine", {"racine", "root"}},

            // ---------- Playback ----------
            {"lecture.vitesse", {"VITESSE", "SPEED"}},
            {"lecture.aucune", {"aucune animation", "no animation"}},

            // ---------- Context menus and dialogs ----------
            {"menu.titre.canvas", {"STRUCTURE", "STRUCTURE"}},
            {"menu.titre.element", {"Indice {0}  ·  valeur {1}", "Index {0}  ·  value {1}"}},
            {"menu.titre.noeudListe", {"Nœud {0}  ·  valeur {1}", "Node {0}  ·  value {1}"}},
            {"menu.titre.noeud", {"Nœud {0}", "Node {0}"}},
            {"menu.titre.sommet", {"Sommet {0}", "Vertex {0}"}},
            {"menu.titre.arete", {"Arête {0} → {1}  ·  poids {2}", "Edge {0} → {1}  ·  weight {2}"}},
            {"menu.insererAvant", {"Insérer avant...", "Insert before..."}},
            {"menu.insererApres", {"Insérer après...", "Insert after..."}},
            {"menu.insererDebut", {"Insérer au début...", "Insert at the start..."}},
            {"menu.insererFin", {"Insérer à la fin...", "Insert at the end..."}},
            {"menu.insererTete", {"Insérer en tête...", "Insert at the head..."}},
            {"menu.insererQueue", {"Insérer en queue...", "Insert at the tail..."}},
            {"menu.insererValeur", {"Insérer une valeur...", "Insert a value..."}},
            {"menu.rechercher", {"Rechercher une valeur...", "Search for a value..."}},
            {"menu.rechercherValeur", {"Rechercher {0}", "Search for {0}"}},
            {"menu.supprimerElement", {"Supprimer", "Delete"}},
            {"menu.empiler", {"Empiler...", "Push..."}},
            {"menu.depiler", {"Dépiler", "Pop"}},
            {"menu.sommetPile", {"Voir le sommet", "Peek at the top"}},
            {"menu.enfiler", {"Enfiler...", "Enqueue..."}},
            {"menu.defiler", {"Défiler", "Dequeue"}},
            {"menu.premier", {"Voir le premier", "Peek at the front"}},
            {"menu.aleatoire", {"Remplir au hasard", "Fill with random values"}},
            {"menu.vider", {"Tout vider", "Clear everything"}},
            {"menu.ajouterSommetIci", {"Ajouter un sommet ici...", "Add a vertex here..."}},
            {"menu.cercle", {"Disposer en cercle", "Arrange in a circle"}},
            {"menu.ajouterArete", {"Créer une arête depuis ce sommet", "Create an edge from this vertex"}},
            {"menu.lancerBFS", {"Lancer BFS d'ici", "Run BFS from here"}},
            {"menu.lancerDFS", {"Lancer DFS d'ici", "Run DFS from here"}},
            {"menu.lancerDijkstra", {"Lancer Dijkstra d'ici", "Run Dijkstra from here"}},
            {"menu.supprimerSommet", {"Supprimer le sommet", "Delete the vertex"}},
            {"menu.modifierPoids", {"Modifier le poids...", "Change the weight..."}},
            {"menu.supprimerArete", {"Supprimer l'arête", "Delete the edge"}},

            {"dialogue.insererIndice", {"Insérer à l'indice {0}", "Insert at index {0}"}},
            {"dialogue.insererPosition", {"Insérer à la position {0}", "Insert at position {0}"}},
            {"dialogue.insererFin", {"Insérer à la fin", "Insert at the end"}},
            {"dialogue.insererTete", {"Insérer en tête", "Insert at the head"}},
            {"dialogue.insererQueue", {"Insérer en queue", "Insert at the tail"}},
            {"dialogue.insererArbre", {"Insérer dans l'arbre", "Insert into the tree"}},
            {"dialogue.empiler", {"Empiler une valeur", "Push a value"}},
            {"dialogue.enfiler", {"Enfiler une valeur", "Enqueue a value"}},
            {"dialogue.rechercher", {"Rechercher une valeur", "Search for a value"}},
            {"dialogue.nouveauSommet", {"Nouveau sommet", "New vertex"}},
            {"dialogue.poids", {"Arête {0} → {1} : poids", "Edge {0} → {1}: weight"}},
            {"dialogue.modifierPoids", {"Arête {0} → {1} : nouveau poids", "Edge {0} → {1}: new weight"}},
            {"dialogue.champsManquants", {"Remplissez tous les champs.", "Please fill in every field."}},

            // ---------- Errors ----------
            {"err.champRequis", {"Remplissez le champ « {0} ».", "Fill in the \"{0}\" field."}},
            {"err.structureVide", {"La structure est vide.", "The structure is empty."}},
            {"err.incompatible", {"Cet algorithme ne s'applique pas à cette structure.", "This algorithm does not apply to this structure."}},
            {"err.plein", {"Limite atteinte : {0} éléments au maximum pour rester lisible.",
                           "Limit reached: at most {0} elements to stay readable."}},
            {"err.indice", {"Indice {0} invalide : il doit être entre 0 et {1}.", "Invalid index {0}: it must be between 0 and {1}."}},
            {"err.position", {"Position {0} invalide : elle doit être entre 0 et {1}.", "Invalid position {0}: it must be between 0 and {1}."}},
            {"err.nonTrie", {"La recherche dichotomique exige un tableau trié : triez-le d'abord.",
                             "Binary search needs a sorted array: sort it first."}},
            {"err.pileSommetSeulement", {"On ne peut dépiler que le sommet de la pile.", "Only the top of the stack can be popped."}},
            {"err.fileDebutSeulement", {"On ne peut défiler que le premier élément de la file.", "Only the front of the queue can be dequeued."}},
            {"err.arbreDoublon", {"La valeur {0} existe déjà dans l'arbre.", "Value {0} is already in the tree."}},
            {"err.arbreAbsent", {"La valeur {0} n'est pas dans l'arbre.", "Value {0} is not in the tree."}},
            {"err.sommetExiste", {"Le sommet {0} existe déjà.", "Vertex {0} already exists."}},
            {"err.sommetAbsent", {"Le sommet {0} n'existe pas.", "Vertex {0} does not exist."}},
            {"err.areteExiste", {"L'arête {0} → {1} existe déjà.", "Edge {0} → {1} already exists."}},
            {"err.areteAbsente", {"L'arête {0} → {1} n'existe pas.", "Edge {0} → {1} does not exist."}},
            {"err.boucle", {"Une arête doit relier deux sommets différents.", "An edge must connect two different vertices."}},
            {"err.poidsNegatif", {"Le poids doit être positif ou nul.", "The weight must be zero or positive."}},

            // ---------- Status messages ----------
            {"msg.pret", {"Prêt. Faites un clic droit sur la zone de dessin ou utilisez le panneau de gauche.",
                          "Ready. Right-click the drawing area or use the left panel."}},
            {"msg.selectionStructure", {"Structure : {0}.", "Structure: {0}."}},
            {"msg.vide", {"Structure vidée.", "Structure cleared."}},
            {"msg.aleatoire", {"Structure remplie avec des valeurs aléatoires.", "Structure filled with random values."}},
            {"msg.selLineaire", {"Élément sélectionné : indice {0}, valeur {1}.  Clic droit pour les actions, Suppr pour supprimer.",
                                 "Selected: index {0}, value {1}.  Right-click for actions, Delete to remove."}},
            {"msg.selArbre", {"Nœud {0} sélectionné.  Clic droit pour les actions, Suppr pour supprimer.",
                              "Node {0} selected.  Right-click for actions, Delete to remove."}},
            {"msg.selSommet", {"Sommet {0} sélectionné.  Glissez-le pour le déplacer, clic droit pour les actions.",
                               "Vertex {0} selected.  Drag it to move it, right-click for actions."}},

            {"msg.arrayInsere", {"Valeur {0} insérée à l'indice {1}.", "Value {0} inserted at index {1}."}},
            {"msg.arraySupprime", {"Valeur {0} supprimée de l'indice {1}.", "Value {0} removed from index {1}."}},
            {"msg.glisse", {"{0} : de la place {1} vers la place {2}. Relâchez pour déposer, Échap pour annuler.",
                            "{0}: from place {1} to place {2}. Release to drop, Esc to cancel."}},
            {"msg.glisseAnnulee", {"Aucun déplacement.", "Nothing moved."}},
            {"msg.deplace", {"{0} déplacé de l'indice {1} à l'indice {2}.", "{0} moved from index {1} to index {2}."}},
            {"msg.deplaceListe", {"Nœud {0} déplacé de la position {1} à la position {2} : seuls les pointeurs changent.",
                                  "Node {0} moved from position {1} to position {2}: only the pointers change."}},
            {"msg.glissePile", {"Tirez {0} hors de la pile pour le dépiler.", "Pull {0} out of the stack to pop it."}},
            {"msg.glisseDepiler", {"Relâchez pour dépiler {0}.", "Release to pop {0}."}},
            {"msg.glisseFile", {"Tirez {0} hors de la file pour le défiler.", "Pull {0} out of the queue to dequeue it."}},
            {"msg.glisseDefiler", {"Relâchez pour défiler {0}.", "Release to dequeue {0}."}},
            {"msg.glisseArbre", {"Le nœud {0} reste lié à son parent et à ses enfants.", "Node {0} stays linked to its parent and children."}},
            {"msg.arbreFixe", {"{0} revient à sa place : dans l'ordre infixe, il est entre {1} et {2}.",
                               "{0} goes back to its place: in sorted order it sits between {1} and {2}."}},

            {"msg.arrayLu", {"Élément à l'indice {0} : {1}.", "Element at index {0}: {1}."}},
            {"msg.introuvable", {"Valeur {0} introuvable après {1} comparaison(s).", "Value {0} not found after {1} comparison(s)."}},

            {"msg.listeTete", {"Valeur {0} insérée en tête de liste.", "Value {0} inserted at the head."}},
            {"msg.listeQueue", {"Valeur {0} insérée en queue de liste.", "Value {0} inserted at the tail."}},
            {"msg.listePosition", {"Valeur {0} insérée à la position {1}.", "Value {0} inserted at position {1}."}},
            {"msg.listeSupprime", {"Nœud {0} supprimé (position {1}).", "Node {0} removed (position {1})."}},

            {"msg.empile", {"{0} empilé au sommet.", "{0} pushed on top."}},
            {"msg.depile", {"{0} dépilé.", "{0} popped."}},
            {"msg.sommetPile", {"Sommet de la pile : {0}.", "Top of the stack: {0}."}},
            {"msg.enfile", {"{0} ajouté en fin de file.", "{0} added at the rear."}},
            {"msg.defile", {"{0} retiré du début de la file.", "{0} removed from the front."}},
            {"msg.premier", {"Premier élément de la file : {0}.", "Front of the queue: {0}."}},

            {"msg.arbreInsere", {"Valeur {0} insérée à la profondeur {1}.", "Value {0} inserted at depth {1}."}},
            {"msg.arbreSupprime", {"Valeur {0} supprimée de l'arbre.", "Value {0} deleted from the tree."}},
            {"msg.arbreTrouve", {"Valeur {0} trouvée après {1} comparaison(s).", "Value {0} found after {1} comparison(s)."}},

            {"msg.sommetAjoute", {"Sommet {0} ajouté.", "Vertex {0} added."}},
            {"msg.sommetSupprime", {"Sommet {0} et ses arêtes supprimés.", "Vertex {0} and its edges removed."}},
            {"msg.areteAjoutee", {"Arête {0} → {1} (poids {2}) ajoutée.", "Edge {0} → {1} (weight {2}) added."}},
            {"msg.areteSupprimee", {"Arête {0} → {1} supprimée.", "Edge {0} → {1} removed."}},
            {"msg.poidsModifie", {"Poids de l'arête {0} → {1} : {2}.", "Weight of edge {0} → {1}: {2}."}},
            {"msg.areteDebut", {"Arête depuis {0} : cliquez sur le sommet d'arrivée (Échap pour annuler).",
                                "Edge from {0}: click the destination vertex (Esc to cancel)."}},
            {"msg.areteAnnulee", {"Création d'arête annulée.", "Edge creation cancelled."}},
            {"msg.cercle", {"Sommets disposés en cercle.", "Vertices arranged in a circle."}},

            // ---------- Animation step explanations ----------
            {"mot.gauche", {"gauche", "left"}},
            {"mot.droite", {"droite", "right"}},

            {"anim.comparer", {"Comparaison de {0} et {1}.", "Comparing {0} and {1}."}},
            {"anim.echanger", {"Échange de {0} et {1}.", "Swapping {0} and {1}."}},

            {"anim.tri.debut", {"{0} : on commence.", "{0}: starting."}},
            {"anim.tri.fini", {"Tableau trié !", "Array sorted!"}},
            {"anim.tri.place", {"{0} est à sa place définitive.", "{0} is now in its final place."}},

            {"anim.selection.comparer", {"{0} est-il plus petit que le minimum actuel ({1}) ?", "Is {0} smaller than the current minimum ({1})?"}},
            {"anim.selection.nouveauMin", {"Nouveau minimum : {0}.", "New minimum: {0}."}},
            {"anim.insertion.cle", {"On insère {0} dans la partie déjà triée.", "Inserting {0} into the sorted part."}},

            {"anim.fusion.diviser", {"Division : [{0}..{1}] et [{2}..{3}].", "Splitting: [{0}..{1}] and [{2}..{3}]."}},
            {"anim.fusion.comparer", {"Fusion : {0} (gauche) contre {1} (droite).", "Merging: {0} (left) against {1} (right)."}},
            {"anim.fusion.ecrire", {"On écrit {0} à l'indice {1} (venu de la partie {2}).", "Writing {0} at index {1} (from the {2} part)."}},

            {"anim.rapide.pivot", {"Pivot choisi : {0}.", "Pivot chosen: {0}."}},
            {"anim.rapide.comparer", {"{0} est-il plus petit que le pivot ({1}) ?", "Is {0} smaller than the pivot ({1})?"}},
            {"anim.rapide.pivotPlace", {"Le pivot {0} prend sa place définitive (indice {1}).", "Pivot {0} goes to its final place (index {1})."}},

            {"anim.recherche.debut", {"Recherche de {0} : {1}.", "Looking for {0}: {1}."}},
            {"anim.recherche.comparer", {"{0} est-il égal à {1} ?", "Is {0} equal to {1}?"}},
            {"anim.recherche.trouve", {"Trouvé ! {0} est à l'indice {1}.", "Found! {0} is at index {1}."}},
            {"anim.recherche.absent", {"{0} n'est pas dans la structure.", "{0} is not in the structure."}},
            {"anim.dicho.comparer", {"Le milieu (indice {2}) vaut {0}. Comparé à {1}...", "The middle (index {2}) is {0}. Comparing with {1}..."}},
            {"anim.dicho.droite", {"{0} < {1} : on garde la moitié droite.", "{0} < {1}: keep the right half."}},
            {"anim.dicho.gauche", {"{0} > {1} : on garde la moitié gauche.", "{0} > {1}: keep the left half."}},

            {"anim.decalage.place", {"On fait de la place pour {0} : les éléments vont être décalés.", "Making room for {0}: elements will be shifted."}},
            {"anim.decalage.pas", {"On décale {0} de la case {1} à la case {2}.", "Shifting {0} from slot {1} to slot {2}."}},
            {"anim.decalage.libre", {"La case {0} est libre.", "Slot {0} is free."}},
            {"anim.supprimer.cible", {"On supprime {0} (indice {1}).", "Removing {0} (index {1})."}},
            {"anim.liste.parcours", {"On parcourt la liste : nœud {0} (valeur {1}).", "Walking the list: node {0} (value {1})."}},

            {"anim.milieu.debut", {"Milieu de la liste : un pointeur avance de 1, l'autre de 2.", "Middle of the list: one pointer moves by 1, the other by 2."}},
            {"anim.milieu.init", {"Les deux pointeurs partent de la tête.", "Both pointers start at the head."}},
            {"anim.milieu.avance", {"Le pointeur lent est en {0}, le rapide en {1}.", "Slow pointer at {0}, fast pointer at {1}."}},
            {"anim.milieu.resultat", {"Le rapide est au bout : le milieu est {0} (position {1}).", "The fast pointer reached the end: the middle is {0} (position {1})."}},
            {"anim.inverser.debut", {"Inversion de la liste : chaque pointeur va être retourné.", "Reversing the list: every pointer will be flipped."}},
            {"anim.inverser.pas", {"Le nœud {0} pointe maintenant vers le précédent.", "Node {0} now points to the previous one."}},
            {"anim.inverser.fini", {"Liste inversée !", "List reversed!"}},

            {"anim.arbre.gauche", {"{0} < {1} : on descend à gauche.", "{0} < {1}: go left."}},
            {"anim.arbre.droite", {"{0} > {1} : on descend à droite.", "{0} > {1}: go right."}},
            {"anim.arbre.egal", {"{0} = {1} : trouvé.", "{0} = {1}: found."}},
            {"anim.arbre.racine", {"L'arbre est vide : {0} devient la racine.", "The tree is empty: {0} becomes the root."}},
            {"anim.arbre.feuille", {"{0} est une feuille : on le retire simplement.", "{0} is a leaf: simply remove it."}},
            {"anim.arbre.unEnfant", {"{0} a un seul enfant : l'enfant prend sa place.", "{0} has one child: the child takes its place."}},
            {"anim.arbre.deuxEnfants", {"{0} a deux enfants : on le remplace par son successeur.", "{0} has two children: replace it with its successor."}},
            {"anim.arbre.successeur", {"Le successeur de {1} est {0} (le plus petit à droite).", "The successor of {1} is {0} (smallest on the right)."}},

            {"anim.parcours.debut", {"Parcours {0}.", "{0} traversal."}},
            {"anim.parcours.visiter", {"Visite de {0} (n°{1}).", "Visiting {0} (#{1})."}},
            {"anim.parcours.resultat", {"Résultat : {0}", "Result: {0}"}},
            {"anim.min.debut", {"Minimum : on descend toujours à gauche.", "Minimum: always go left."}},
            {"anim.min.gauche", {"{0} a un fils gauche : on continue à gauche.", "{0} has a left child: keep going left."}},
            {"anim.min.resultat", {"Plus de fils gauche : le minimum est {0}.", "No left child: the minimum is {0}."}},
            {"anim.max.debut", {"Maximum : on descend toujours à droite.", "Maximum: always go right."}},
            {"anim.max.droite", {"{0} a un fils droit : on continue à droite.", "{0} has a right child: keep going right."}},
            {"anim.max.resultat", {"Plus de fils droit : le maximum est {0}.", "No right child: the maximum is {0}."}},
            {"anim.hauteur.debut", {"Hauteur : longueur du plus long chemin de la racine à une feuille.", "Height: length of the longest path from the root to a leaf."}},
            {"anim.hauteur.pas", {"{0} est à la profondeur {1}.", "{0} is at depth {1}."}},
            {"anim.hauteur.resultat", {"La hauteur de l'arbre est {0}.", "The height of the tree is {0}."}},

            {"anim.bfs.debut", {"BFS depuis {0} : on explore niveau par niveau avec une file.", "BFS from {0}: exploring level by level with a queue."}},
            {"anim.bfs.visiter", {"On visite {0}. File d'attente : {1}", "Visiting {0}. Queue: {1}"}},
            {"anim.bfs.decouvert", {"{0} est découvert depuis {1} : il rejoint la file.", "{0} is discovered from {1}: it joins the queue."}},
            {"anim.dfs.debut", {"DFS depuis {0} : on va le plus loin possible avec une pile.", "DFS from {0}: going as deep as possible with a stack."}},
            {"anim.dfs.visiter", {"On visite {0}. Voisins empilés : {1}", "Visiting {0}. Neighbours pushed: {1}"}},

            {"anim.dijkstra.debut", {"Dijkstra depuis {0} : distance 0 pour lui, ∞ pour les autres.", "Dijkstra from {0}: distance 0 for it, ∞ for the others."}},
            {"anim.dijkstra.extraire", {"On prend {0}, le plus proche non terminé (distance {1}).", "Taking {0}, the closest unfinished vertex (distance {1})."}},
            {"anim.dijkstra.relacher", {"Chemin plus court vers {1} via {0} : distance {2}.", "Shorter path to {1} via {0}: distance {2}."}},
            {"anim.dijkstra.garde", {"Via {0} vers {1} : {2}, pas mieux que {3}.", "Via {0} to {1}: {2}, no better than {3}."}},
            {"anim.dijkstra.fini", {"Plus courts chemins depuis {0} calculés (flèches vertes = arbre des chemins).", "Shortest paths from {0} computed (green arrows = path tree)."}},

            {"anim.topo.debut", {"Tri topologique : on part des sommets sans prédécesseur {0}.", "Topological sort: starting from vertices with no incoming edge {0}."}},
            {"anim.topo.sortir", {"On place {0} dans l'ordre.", "Placing {0} in the order."}},
            {"anim.topo.retirer", {"On retire l'arête {0} → {1} : {1} a encore {2} prédécesseur(s).", "Removing edge {0} → {1}: {1} still has {2} incoming edge(s)."}},
            {"anim.topo.cycle", {"Cycle détecté : le tri topologique est impossible (sommets en rouge).", "Cycle detected: topological sort is impossible (red vertices)."}},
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
