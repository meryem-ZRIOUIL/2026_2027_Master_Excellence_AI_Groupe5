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
            {"guide.8", {"Chaque opération ouvre une leçon : le code C++ exécuté, ses variables et une explication, ligne par ligne. Activez les prédictions pour deviner la suite.",
                         "Every operation opens a lesson: the C++ code that runs, its variables and an explanation, line by line. Turn predictions on to guess what comes next."}},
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
            {"algo.dijkstra.o", {"O(V² + E)", "O(V² + E)"}},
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

            // ---------- Lessons ----------
            {"etiquette.detache", {"non relié", "not linked"}},
            {"section.mode", {"MODE", "MODE"}},
            {"mode.apprentissage", {"Apprentissage", "Learning"}},
            {"mode.libre", {"Animation seule", "Animation only"}},
            {"msg.modeApprentissage", {"Mode apprentissage : chaque opération montre son code, ligne par ligne.",
                                       "Learning mode: every operation shows its code, line by line."}},
            {"msg.modeLibre", {"Animation seule : les opérations sont jouées sans le code.",
                               "Animation only: operations are played without the code."}},

            {"lecon.fermer", {"Fermer", "Close"}},
            {"lecon.detail.instructions", {"Détail : ligne par ligne", "Detail: line by line"}},
            {"lecon.detail.operations", {"Détail : étapes clés", "Detail: key steps"}},
            {"lecon.prediction.oui", {"Prédictions : oui", "Predictions: on"}},
            {"lecon.prediction.non", {"Prédictions : non", "Predictions: off"}},
            {"lecon.variables", {"VARIABLES", "VARIABLES"}},
            {"lecon.libere", {"mémoire libérée", "freed memory"}},
            {"lecon.pile", {"PILE D'APPELS", "CALL STACK"}},
            {"lecon.badgeVrai", {"vrai", "true"}},
            {"lecon.badgeFaux", {"faux", "false"}},
            {"lecon.vrai", {"Vraie", "True"}},
            {"lecon.faux", {"Fausse", "False"}},
            {"lecon.nul", {"nullptr", "nullptr"}},
            {"lecon.passer", {"Voir la réponse", "Show the answer"}},
            {"lecon.reessayer", {"Pas tout à fait. Regardez les variables et réessayez.",
                                 "Not quite. Look at the variables and try again."}},
            {"lecon.score", {"Prédictions justes : {0} / {1}", "Correct predictions: {0} / {1}"}},
            {"lecon.question.condition", {"La condition « {0} » sera-t-elle vraie ou fausse ?",
                                          "Will the condition \"{0}\" be true or false?"}},
            {"lecon.question.ligne", {"Quelle ligne va s'exécuter maintenant ? Cliquez-la dans le code.",
                                      "Which line will run now? Click it in the code."}},
            {"lecon.question.cible", {"Quel élément « {0} » va-t-il désigner ? Cliquez-le dans le dessin.",
                                      "Which element will \"{0}\" designate? Click it in the drawing."}},
            {"lecon.aide", {"La ligne en couleur vient d'être exécutée.  Flèches : avancer, reculer.  Espace : lecture.  Échap : fermer.",
                            "The coloured line has just run.  Arrows: forward, back.  Space: play.  Esc: close."}},

            {"op.inserer", {"Insertion", "Insertion"}},
            {"op.insererTete", {"Insertion en tête", "Insert at head"}},
            {"op.insererQueue", {"Insertion en queue", "Insert at tail"}},
            {"op.insererPosition", {"Insertion", "Insertion"}},
            {"op.supprimer", {"Suppression", "Deletion"}},
            {"op.rechercher", {"Recherche", "Search"}},
            {"op.lire", {"Lecture", "Read"}},
            {"op.empiler", {"Empiler", "Push"}},
            {"op.depiler", {"Dépiler", "Pop"}},
            {"op.sommetPile", {"Sommet", "Peek"}},
            {"op.enfiler", {"Enfiler", "Enqueue"}},
            {"op.defiler", {"Défiler", "Dequeue"}},
            {"op.premier", {"Premier", "Front"}},
            {"op.arbreInserer", {"Insertion", "Insertion"}},
            {"op.arbreSupprimer", {"Suppression", "Deletion"}},
            {"op.arbreInserer.o", {"O(h)", "O(h)"}},
            {"op.arbreSupprimer.o", {"O(h)", "O(h)"}},
            {"op.inserer.o", {"O(n)", "O(n)"}},
            {"op.insererTete.o", {"O(1)", "O(1)"}},
            {"op.insererQueue.o", {"O(n)", "O(n)"}},
            {"op.insererPosition.o", {"O(n)", "O(n)"}},
            {"op.supprimer.o", {"O(n)", "O(n)"}},
            {"op.rechercher.o", {"O(h)", "O(h)"}},
            {"op.lire.o", {"O(1)", "O(1)"}},
            {"op.empiler.o", {"O(1)", "O(1)"}},
            {"op.depiler.o", {"O(1)", "O(1)"}},
            {"op.sommetPile.o", {"O(1)", "O(1)"}},
            {"op.enfiler.o", {"O(1)", "O(1)"}},
            {"op.defiler.o", {"O(1)", "O(1)"}},
            {"op.premier.o", {"O(1)", "O(1)"}},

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



            {"msg.depile", {"{0} dépilé.", "{0} popped."}},
            {"msg.defile", {"{0} retiré du début de la file.", "{0} removed from the front."}},


            {"msg.sommetAjoute", {"Sommet {0} ajouté.", "Vertex {0} added."}},
            {"msg.sommetSupprime", {"Sommet {0} et ses arêtes supprimés.", "Vertex {0} and its edges removed."}},
            {"msg.areteAjoutee", {"Arête {0} → {1} (poids {2}) ajoutée.", "Edge {0} → {1} (weight {2}) added."}},
            {"msg.areteSupprimee", {"Arête {0} → {1} supprimée.", "Edge {0} → {1} removed."}},
            {"msg.poidsModifie", {"Poids de l'arête {0} → {1} : {2}.", "Weight of edge {0} → {1}: {2}."}},
            {"msg.areteDebut", {"Arête depuis {0} : cliquez sur le sommet d'arrivée (Échap pour annuler).",
                                "Edge from {0}: click the destination vertex (Esc to cancel)."}},
            {"msg.areteAnnulee", {"Création d'arête annulée.", "Edge creation cancelled."}},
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
    return remplacer(brut(cle), arguments);
}

sf::String Traduction::formater(const TexteBilingue& texte) const
{
    return remplacer(langue == Langue::Francais ? texte.francais : texte.anglais, texte.arguments);
}

sf::String Traduction::formater(const Message& message) const
{
    return message.texte ? formater(*message.texte) : formater(message.cle, message.arguments);
}

sf::String Traduction::remplacer(std::string resultat, const std::vector<std::string>& arguments) const
{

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
