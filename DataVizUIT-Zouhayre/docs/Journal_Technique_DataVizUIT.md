# DataVizUIT --- Journal technique des problèmes rencontrés et des solutions

**Projet :** DataVizUIT --- Visualisation et animation des structures de
données\
**Nature du document :** Journal de suivi technique et de validation\
**Date de mise à jour :** 4 décembre 2026\
**Environnement :** Windows, Visual Studio Code, PowerShell, GCC 16.2.0,
CMake 4.4.3, SFML 3.0.2\
**Langage :** C++17

------------------------------------------------------------------------

## 1. Objectif du document

Ce document conserve une trace des difficultés techniques rencontrées
pendant le développement de DataVizUIT, des analyses effectuées, des
corrections apportées et des tests réalisés.

Il sert à : - expliquer les décisions techniques prises pendant le
développement ; - faciliter la maintenance et la reprise du travail ; -
distinguer les problèmes résolus de ceux qui restent à vérifier ; -
montrer une démarche de développement fondée sur l'analyse, la
correction et la validation, et non sur la simple insertion de code.

Chaque problème est présenté selon la même démarche : **symptôme →
analyse → solution → validation**.

## 2. Environnement et organisation du travail

Le projet est développé sous Windows dans Visual Studio Code. Les
commandes de configuration, de compilation et de test sont exécutées
depuis PowerShell.

Outils et versions utilisés : - C++17 ; - GCC/G++ 16.2.0 ; - CMake 4.4.3
; - SFML 3.0.2 ; - générateur CMake : MinGW Makefiles.

La méthode de travail adoptée est progressive : 1. examiner les
interfaces et les responsabilités des classes ; 2. modifier uniquement
les fichiers concernés ; 3. compiler le projet ; 4. exécuter
l'application ou le test concerné ; 5. vérifier le résultat avant de
passer à l'étape suivante.

## 3. Journal des problèmes

### Problème 1 --- Fichier exécutable verrouillé pendant la compilation

**Fichier / zone concernée :** `build/DataVizUIT.exe`\
**Symptôme observé :**

Lors de l'exécution de `cmake --build build`, l'éditeur de liens a
retourné :

``` text
cannot open output file DataVizUIT.exe: Permission denied
```

**Analyse :**

Le système Windows empêchait la création ou le remplacement de
`DataVizUIT.exe`. La cause probable était que l'application était encore
en cours d'exécution et que le processus conservait un verrou sur le
fichier.

**Solution appliquée :**

1.  fermer la fenêtre de l'application si elle est ouverte ;
2.  rechercher le processus :

``` powershell
Get-Process DataVizUIT -ErrorAction SilentlyContinue
```

3.  si le processus existe encore, l'arrêter :

``` powershell
Stop-Process -Name DataVizUIT -Force
```

4.  relancer la compilation :

``` powershell
cmake --build build
```

**Validation :** la compilation a ensuite abouti et l'application a pu
être relancée.

**Statut :** Résolu.

------------------------------------------------------------------------

### Problème 2 --- Les raccourcis clavier semblaient ne pas fonctionner

**Fichier concerné :** `src/application/Application.cpp`\
**Symptôme observé :**

L'utilisateur voyait le graphe, mais ne remarquait pas de boutons
visibles intitulés `Space`, `P` ou `R`.

**Analyse :**

Ces commandes ne sont pas des boutons graphiques. Elles sont traitées
comme des raccourcis clavier dans `traiterEvenements()`. De plus, une
fenêtre SFML doit recevoir le focus clavier pour recevoir les événements
de touches.

**Solution / clarification :**

Cliquer d'abord dans la fenêtre de l'application, puis utiliser les
touches suivantes :

  Touche     Action
  ---------- -------------------------------------
  `Space`    Démarrer l'animation
  `P`        Mettre l'animation en pause
  `Right`    Passer à l'étape suivante
  `R`        Arrêter / réinitialiser l'animation
  `Escape`   Fermer la fenêtre

**Validation :** après avoir sélectionné la fenêtre, l'appui sur `Space`
a déclenché l'animation et les sommets visités ont changé de couleur.

**Statut :** Fonctionnement vérifié. L'ajout de commandes visibles dans
l'interface peut être envisagé dans une évolution ultérieure.

------------------------------------------------------------------------

### Problème 3 --- L'application affichait une structure de démonstration, mais l'animation d'algorithme n'était pas encore intégrée à ce scénario

**Fichier concerné :** `src/application/Application.cpp`\
**Symptôme observé :**

L'application affichait initialement un arbre binaire de recherche. Pour
vérifier les algorithmes de parcours de graphe, il fallait disposer d'un
graphe de démonstration et charger explicitement l'algorithme à
exécuter.

**Analyse :**

L'affichage d'une structure et l'exécution d'un algorithme sont deux
opérations distinctes. L'application doit : 1. construire la structure ;
2. la transmettre au contrôleur ; 3. demander au gestionnaire d'exécuter
l'algorithme ; 4. charger les étapes produites dans le moteur
d'animation.

**Solution appliquée pour le scénario de démonstration :**

Un graphe de cinq sommets nommés A, B, C, D et E a été créé. Les arêtes
de démonstration sont :

-   A → B ;
-   A → C ;
-   B → D ;
-   B → E ;
-   C → E.

Le graphe est activé avec `controleur.definirStructure(...)`, puis
l'algorithme est préparé avec `controleur.executerAlgorithme(...)`.

Le nom de l'algorithme utilisé dans cette dernière instruction a été
changé temporairement pour tester séparément BFS, DFS et Dijkstra.

**Validation :** les animations BFS, DFS et Dijkstra ont été exécutées
dans la fenêtre et le changement de couleur des sommets a été observé.

**Statut :** Scénario de démonstration vérifié. Le choix de l'algorithme
reste actuellement configuré dans le code ; un sélecteur dans
l'interface constitue une amélioration possible.

------------------------------------------------------------------------

### Problème 4 --- Le graphe était mal réparti lorsque la fenêtre était agrandie

**Fichier principalement concerné :**
`src/visualization/Visualiseur.cpp`\
**Fichier concerné par le traitement des événements :**
`src/application/Application.cpp`

**Symptôme observé :**

Après agrandissement de la fenêtre, le graphe apparaissait décalé vers
la droite et certains sommets ou segments semblaient trop éloignés ou
proches des limites de la fenêtre.

**Analyse :**

Le rendu dépend des dimensions de la fenêtre et de la vue SFML
(`sf::View`). Lorsqu'une fenêtre est redimensionnée, la vue doit être
adaptée à la nouvelle taille. Par ailleurs, la gestion des positions
automatiques, du rayon des sommets et des espacements doit rester
cohérente avec la zone de dessin.

Dans `Visualiseur.cpp`, les sommets dont les coordonnées sont `(0, 0)`
reçoivent une position calculée automatiquement à partir des dimensions
de la cible. Les dimensions et la vue doivent donc être cohérentes.

**Correction proposée :**

Un traitement de l'événement `sf::Event::Resized` a été ajouté dans
`Application::traiterEvenements()`. Il crée une nouvelle `sf::View`
basée sur la nouvelle largeur et la nouvelle hauteur, puis l'applique à
la fenêtre avec `fenetre.setView(...)`.

Extrait de la correction :

``` cpp
if (const auto* redimensionnement =
        evenement->getIf<sf::Event::Resized>()) {

    sf::View nouvelleVue(
        sf::FloatRect(
            {0.0f, 0.0f},
            {
                static_cast<float>(redimensionnement->size.x),
                static_cast<float>(redimensionnement->size.y)
            }
        )
    );

    fenetre.setView(nouvelleVue);
}
```

**Validation nécessaire :**

-   compiler le projet après l'ajout de l'événement `Resized` ;
-   lancer l'application ;
-   comparer l'affichage en taille normale et en mode agrandi ;
-   vérifier que tous les sommets et les arêtes restent visibles.

**Statut :** Correction intégrée au code proposé ; validation après
redimensionnement encore à confirmer. Le réglage responsive du rayon des
sommets et des espacements reste une amélioration distincte si le
problème persiste.

------------------------------------------------------------------------

### Problème 5 --- Un fichier de test était vide

**Fichier concerné :** `tests/test_compilateur.cpp`\
**Symptôme observé :**

Le fichier a été vérifié et ne contenait aucun code de test.

**Analyse :**

Un fichier vide ne permet pas de valider le comportement du projet. Il
ne faut donc pas le présenter comme un test exécuté ou réussi.

**Décision prise :**

Ne pas inclure ce fichier vide dans les validations annoncées. Les tests
doivent être réalisés à partir de fichiers de test contenant des
scénarios et des vérifications réelles.

**Statut :** À compléter ou à supprimer du périmètre des tests après
décision de l'équipe. Aucun résultat de test ne lui est attribué.

------------------------------------------------------------------------

## 4. Tests fonctionnels déjà réalisés

Les résultats ci-dessous correspondent aux sorties de tests et aux
vérifications rapportées pendant le développement.

  -----------------------------------------------------------------------
  Élément vérifié         Résultat observé        Statut
  ----------------------- ----------------------- -----------------------
  Arbre binaire de        Insertion, recherche,   Réussi
  recherche (BST)         parcours infixe,        
                          suppression et vidage   

  Graphe                  Ajout de sommets, refus Réussi
                          des doublons, gestion   
                          des arêtes, suppression 
                          et vidage               

  BFS                     Ordre de parcours : 1,  Réussi
                          2, 3, 4, 5, 6, 7        

  DFS                     Ordre de parcours : 1,  Réussi
                          2, 4, 5, 3, 6, 7        

  Dijkstra                Distances minimales et  Réussi
                          cas d'erreur testés     

  Bubble Sort             Tableau trié : 1, 2, 4, Réussi
                          5, 8 ; étapes de        
                          comparaison et          
                          d'échange enregistrées  

  Gestionnaire            Exécution BFS, DFS,     Réussi
  d'algorithmes           Dijkstra et Bubble Sort 
                          ; vérification du type  
                          de structure            

  Moteur d'animation      Chargement, démarrage,  Réussi
                          pause, reprise, étape   
                          suivante, arrêt et      
                          vitesse                 

  Affichage graphique     Arbre puis graphe       Réussi
                          affichés dans la        
                          fenêtre SFML            

  Animation BFS / DFS /   Changement de couleur   Réussi
  Dijkstra                des sommets observé     
                          dans l'application      

  Redimensionnement de la Correction ajoutée,     En attente
  fenêtre                 test visuel final à     
                          confirmer               
  -----------------------------------------------------------------------

**Remarque :** un test réussi dans le terminal et une vérification
visuelle dans l'application ne sont pas la même chose. Les deux types de
validation sont distingués dans ce tableau.

## 5. Améliorations et vérifications restantes

Les points suivants sont à traiter ou à confirmer avant de considérer
l'interface comme finalisée :

1.  **Responsive layout :** confirmer le comportement du graphe après
    redimensionnement ; ajuster si nécessaire le rayon des sommets, les
    espacements et le centrage.
2.  **Visualisation de l'arbre :** vérifier le rendu de l'arbre en
    petite fenêtre et en mode agrandi.
3.  **Choix de l'algorithme :** remplacer, à terme, le nom codé en dur
    dans `Application.cpp` par un choix accessible depuis l'interface.
4.  **Commandes visibles :** afficher une aide clavier ou ajouter des
    contrôles graphiques pour rendre les raccourcis plus faciles à
    découvrir.
5.  **Tests automatisés :** compléter les tests manquants et intégrer
    les exécutables de test dans une configuration CMake dédiée si
    nécessaire.

## 6. Conclusion

Le développement de DataVizUIT suit une démarche de réalisation
progressive : les structures de données et les algorithmes sont d'abord
vérifiés indépendamment, puis intégrés au contrôleur, au moteur
d'animation et au visualiseur SFML.

Les problèmes rencontrés sont consignés avec leurs symptômes, leur
analyse, les corrections réalisées et leur état de validation. Cette
traçabilité permet de comprendre les choix techniques, de reproduire les
corrections et d'identifier clairement les tâches qui restent à
terminer.

**Règle de suivi :** toute nouvelle difficulté importante doit être
ajoutée à ce journal avec sa date, le fichier concerné, le message
d'erreur ou le comportement observé, la cause identifiée, la correction
et le résultat du test.
