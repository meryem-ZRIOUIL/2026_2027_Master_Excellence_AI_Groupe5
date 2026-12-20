<div align="center">

# DataVizUIT

### Visualisation interactive des structures de données et des algorithmes

![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![SFML](https://img.shields.io/badge/SFML-3.0.2-8CC445?style=for-the-badge&logo=sfml&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D4?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-En_développement-16A085?style=for-the-badge)

**Comprendre les algorithmes en observant leur exécution.**

Université Ibn Tofaïl — Kénitra  
Master Intelligence Artificielle et Objets Connectés  
Année universitaire 2026–2027

</div>

---

## Table des matières

- [1. Présentation](#1-présentation)
- [2. Objectifs du projet](#2-objectifs-du-projet)
- [3. Fonctionnalités](#3-fonctionnalités)
- [4. Technologies utilisées](#4-technologies-utilisées)
- [5. Architecture logicielle](#5-architecture-logicielle)
- [6. Organisation du projet](#6-organisation-du-projet)
- [7. Structures de données](#7-structures-de-données)
- [8. Algorithmes](#8-algorithmes)
- [9. Complexité algorithmique](#9-complexité-algorithmique)
- [10. Interface graphique et animations](#10-interface-graphique-et-animations)
- [11. Installation et compilation](#11-installation-et-compilation)
- [12. Guide d'utilisation](#12-guide-dutilisation)
- [13. Tests et validation](#13-tests-et-validation)
- [14. Gestion de la mémoire](#14-gestion-de-la-mémoire)
- [15. Répartition des responsabilités](#15-répartition-des-responsabilités)
- [16. Perspectives d'amélioration](#16-perspectives-damélioration)
- [17. Contribution](#17-contribution)
- [18. Cadre académique](#18-cadre-académique)

---

## 1. Présentation

**DataVizUIT** est une application graphique interactive développée en
C++17 avec la bibliothèque SFML.

Elle permet de représenter visuellement des structures de données et
d'observer le déroulement des algorithmes à travers des animations
progressives et des explications pédagogiques.

L'utilisateur peut manipuler les structures, effectuer différentes
opérations et suivre les étapes d'exécution directement depuis une
interface graphique en français.

Le projet repose sur une architecture orientée objet qui sépare la
gestion des données, les traitements algorithmiques, la visualisation
et le moteur d'animation.

### État de la version actuelle

Cette version couvre principalement les arbres binaires de recherche,
les graphes orientés pondérés et leurs algorithmes associés.

Les structures linéaires et les algorithmes de tri font également partie
du périmètre global du projet. Leur intégration graphique complète reste
à finaliser avec l'équipe.

---

## 2. Objectifs du projet

### Objectifs pédagogiques

- Faciliter la compréhension des structures de données.
- Illustrer le fonctionnement interne des algorithmes.
- Observer les modifications d'une structure en temps réel.
- Comprendre les différents parcours d'arbres et de graphes.
- Comparer les stratégies de recherche et de parcours.
- Développer une compréhension de la complexité algorithmique.

### Objectifs techniques

- Appliquer les principes de la programmation orientée objet.
- Concevoir une architecture modulaire et évolutive.
- Utiliser les fonctionnalités modernes du C++.
- Assurer une gestion explicite de la mémoire.
- Développer une interface graphique avec SFML.
- Automatiser la compilation et les tests avec CMake et CTest.
- Faciliter le travail collaboratif avec Git et GitHub.

---

## 3. Fonctionnalités

### 3.1. Arbre binaire de recherche

| Fonctionnalité                            | État |
| ----------------------------------------- | :--: |
| Création d'un arbre                       |  ✅  |
| Insertion animée                          |  ✅  |
| Suppression animée                        |  ✅  |
| Recherche animée                          |  ✅  |
| Parcours infixe                           |  ✅  |
| Parcours préfixe                          |  ✅  |
| Parcours postfixe                         |  ✅  |
| Gestion des doublons                      |  ✅  |
| Calcul automatique de la taille           |  ✅  |
| Visualisation du chemin de recherche      |  ✅  |
| Gestion des différents cas de suppression |  ✅  |

### 3.2. Graphe orienté pondéré

| Fonctionnalité                               |   État   |
| -------------------------------------------- | :------: |
| Ajout d'un sommet                            |    ✅    |
| Suppression d'un sommet                      |    ✅    |
| Recherche par identifiant ou par nom         |    ✅    |
| Ajout d'une arête orientée                   |    ✅    |
| Suppression d'une arête                      |    ✅    |
| Gestion des poids décimaux                   |    ✅    |
| Validation des poids                         |    ✅    |
| Gestion des sommets isolés                   |    ✅    |
| Détection des doublons                       |    ✅    |
| Suppression des arêtes incidentes            |    ✅    |
| Affichage des poids dans des cercles colorés |    ✅    |
| Réduction automatique des croisements        |    ✅    |
| Modification des coordonnées dans le modèle  |    ✅    |
| Déplacement interactif à la souris           | 🔄 Prévu |

### 3.3. Algorithmes et animations

| Fonctionnalité                       |   État   |
| ------------------------------------ | :------: |
| BFS — Parcours en largeur            |    ✅    |
| DFS — Parcours en profondeur         |    ✅    |
| Dijkstra — Plus courts chemins       |    ✅    |
| Recherche dans un arbre              |    ✅    |
| Animation des trois parcours d'arbre |    ✅    |
| Lecture automatique                  |    ✅    |
| Mise en pause                        |    ✅    |
| Exécution pas à pas                  |    ✅    |
| Arrêt de l'animation                 |    ✅    |
| Affichage de la progression          |    ✅    |
| Description des étapes               |    ✅    |
| Contrôle graphique de la vitesse     | 🔄 Prévu |

### 3.4. Périmètre complémentaire

Les composants suivants sont prévus dans l'architecture globale du projet.

| Composant                              | Description            | État d'intégration      |
| -------------------------------------- | ---------------------- | ----------------------- |
| Array                                  | Tableau dynamique      | Implémentation présente |
| LinkedList                             | Liste chaînée          | Implémentation présente |
| Stack                                  | Pile LIFO              | À intégrer              |
| Queue                                  | File FIFO              | À intégrer              |
| BubbleSort                             | Tri à bulles           | Implémentation présente |
| Visualisation des structures linéaires | Manipulation graphique | À finaliser             |

---

## 4. Technologies utilisées

| Technologie        | Utilisation                               |
| ------------------ | ----------------------------------------- |
| C++17              | Langage de programmation                  |
| SFML 3             | Gestion graphique, fenêtres et événements |
| CMake              | Configuration et génération du projet     |
| CTest              | Automatisation des tests                  |
| STL                | Collections et outils standards           |
| Smart Pointers     | Gestion automatique de la mémoire         |
| Git                | Gestion des versions                      |
| GitHub             | Collaboration et partage du code          |
| Visual Studio Code | Environnement de développement            |
| MSYS2 UCRT64       | Environnement de compilation sous Windows |
| MinGW-w64          | Compilation du code C++                   |

### Environnement de référence

| Composant              | Version    |
| ---------------------- | ---------- |
| Système d'exploitation | Windows 11 |
| Standard C++           | C++17      |
| Compilateur GCC        | 16.2.0     |
| SFML                   | 3.0.2      |
| CMake                  | 4.4.3      |
| GNU Make               | 4.4.1      |

---

## 5. Architecture logicielle

DataVizUIT adopte une architecture modulaire fondée sur la séparation
des responsabilités.

L'application est organisée autour de cinq composants principaux.

| Module        | Responsabilité                            |
| ------------- | ----------------------------------------- |
| Application   | Gestion de la fenêtre et des interactions |
| Structures    | Stockage et manipulation des données      |
| Algorithms    | Exécution des algorithmes                 |
| Animation     | Gestion temporelle des étapes             |
| Visualization | Représentation graphique des structures   |

### 5.1. Architecture générale

```mermaid
flowchart TD
    A[Utilisateur] --> B[Application]
    B --> C[Controleur]

    C --> D[Structure active]
    C --> E[GestionnaireAlgorithmes]
    C --> F[MoteurAnimation]
    C --> G[Visualiseur]

    E --> H[Algorithme]
    H --> I[Etapes d'animation]
    I --> F
    F --> G

    D --> G
    G --> J[Affichage SFML]

    style B fill:#123B63,color:#ffffff
    style C fill:#1769AA,color:#ffffff
    style D fill:#164E63,color:#ffffff
    style E fill:#0F766E,color:#ffffff
    style F fill:#B45309,color:#ffffff
    style G fill:#075985,color:#ffffff
```

### 5.2. Diagramme de classes simplifié

Le diagramme suivant présente les principales relations de conception,
y compris les composants prévus pour les extensions du projet.

```mermaid
classDiagram

    class StructureDonnees {
        <<abstract>>
        #int taille
        +getTaille()
        +estVide()
        +vider()
    }

    class BinarySearchTree {
        -racine
        +inserer()
        +supprimer()
        +rechercher()
        +parcoursInfixe()
        +parcoursPrefixe()
        +parcoursPostfixe()
        +cheminRecherche()
        +getRacine()
    }

    class NoeudArbre {
        -int valeur
        -gauche
        -droite
        +getValeur()
        +getGauche()
        +getDroite()
    }

    class Graph {
        -sommets
        -aretes
        +ajouterSommet()
        +supprimerSommet()
        +rechercherSommet()
        +deplacerSommet()
        +ajouterArete()
        +supprimerArete()
        +obtenirVoisins()
        +getSommets()
        +getAretes()
    }

    class Sommet {
        -int id
        -string nom
        -float x
        -float y
        +getId()
        +getNom()
        +setPosition()
    }

    class Arete {
        -source
        -destination
        -float poids
        +getSource()
        +getDestination()
        +getPoids()
        +setPoids()
    }

    StructureDonnees <|-- BinarySearchTree
    StructureDonnees <|-- Graph

    BinarySearchTree *-- NoeudArbre

    Graph *-- Sommet
    Graph *-- Arete

    Arete --> Sommet : source
    Arete --> Sommet : destination
```

### 5.3. Architecture des algorithmes

```mermaid
classDiagram

    class Algorithme {
        <<abstract>>
        +executer()
        +obtenirEtapes()
    }

    Algorithme <|-- BFS
    Algorithme <|-- DFS
    Algorithme <|-- Dijkstra
    Algorithme <|-- BubbleSort
    Algorithme <|-- RechercheArbre

    BFS --> Graph
    DFS --> Graph
    Dijkstra --> Graph

    BubbleSort --> Array
    RechercheArbre --> BinarySearchTree

    GestionnaireAlgorithmes --> Algorithme
    Algorithme --> EtapeAnimation
    MoteurAnimation --> EtapeAnimation
    EtapeAnimation --> Visualiseur
```

### 5.4. Principes de programmation orientée objet

| Principe              | Application dans DataVizUIT                       |
| --------------------- | ------------------------------------------------- |
| Encapsulation         | Protection des attributs internes                 |
| Héritage              | Structures dérivées de StructureDonnees           |
| Polymorphisme         | Exécution des différents algorithmes              |
| Abstraction           | Interfaces communes des structures et algorithmes |
| Composition           | Propriété des nœuds, sommets et arêtes            |
| Responsabilité unique | Séparation entre données, calcul et affichage     |

---

## 6. Organisation du projet

```text
DataVizUIT/
│
├── assets/
│   └── fonts/
│       └── DejaVuSans.ttf
│
├── docs/
│   └── Journal_Technique_DataVizUIT.md
│
├── include/
│   └── dataviz/
│       │
│       ├── algorithms/
│       │   ├── Algorithme.h
│       │   ├── BFS.h
│       │   ├── DFS.h
│       │   ├── Dijkstra.h
│       │   ├── BubbleSort.h
│       │   ├── RechercheArbre.h
│       │   └── GestionnaireAlgorithmes.h
│       │
│       ├── animation/
│       │   ├── EtapeAnimation.h
│       │   ├── MoteurAnimation.h
│       │   └── TypeEtape.h
│       │
│       ├── application/
│       │   ├── Application.h
│       │   ├── Controleur.h
│       │   ├── Interface.h
│       │   ├── PanneauBFS.h
│       │   └── PanneauRecherche.h
│       │
│       ├── structures/
│       │   ├── StructureDonnees.h
│       │   ├── Array.h
│       │   ├── LinkedList.h
│       │   ├── NoeudListe.h
│       │   ├── Stack.h
│       │   ├── Queue.h
│       │   ├── BinarySearchTree.h
│       │   ├── NoeudArbre.h
│       │   ├── Graph.h
│       │   ├── Sommet.h
│       │   └── Arete.h
│       │
│       └── visualization/
│           └── Visualiseur.h
│
├── src/
│   ├── algorithms/
│   ├── animation/
│   ├── application/
│   ├── structures/
│   ├── visualization/
│   └── main.cpp
│
├── tests/
│   ├── test_bst.cpp
│   ├── test_graph.cpp
│   ├── test_sommet.cpp
│   ├── test_arete.cpp
│   ├── test_contrats.cpp
│   ├── test_bfs.cpp
│   ├── test_dfs.cpp
│   ├── test_dijkstra.cpp
│   └── ...
│
├── .gitignore
├── CMakeLists.txt
└── README.md
```

### Description des répertoires

| Répertoire | Contenu                                 |
| ---------- | --------------------------------------- |
| `assets/`  | Ressources graphiques et polices        |
| `docs/`    | Documentation technique                 |
| `include/` | Déclarations des classes                |
| `src/`     | Implémentations C++                     |
| `tests/`   | Programmes de tests                     |
| `build/`   | Fichiers générés lors de la compilation |

Le dossier `build/` est généré localement et ignoré par Git.

---

## 7. Structures de données

### 7.1. Arbre binaire de recherche (ABR)

Un arbre binaire de recherche organise les valeurs selon deux propriétés.

- Les valeurs du sous-arbre gauche sont inférieures à celle du nœud.
- Les valeurs du sous-arbre droit sont supérieures à celle du nœud.

L'implémentation actuelle refuse les doublons.

#### Exemple

Insertion successive des valeurs suivantes.

```text
50, 30, 70, 20, 40, 60, 80
```

```mermaid
graph TD
    A((50)) --> B((30))
    A --> C((70))
    B --> D((20))
    B --> E((40))
    C --> F((60))
    C --> G((80))

    classDef root fill:#1769AA,color:#fff,stroke:#80C9FF,stroke-width:2px
    classDef child fill:#144174,color:#fff,stroke:#6CBEFF,stroke-width:2px
    classDef leaf fill:#0F385D,color:#fff,stroke:#53E5BC,stroke-width:2px

    class A root
    class B,C child
    class D,E,F,G leaf
```

#### Parcours disponibles

| Parcours | Principe                 | Résultat                   |
| -------- | ------------------------ | -------------------------- |
| Infixe   | Gauche → Racine → Droite | 20, 30, 40, 50, 60, 70, 80 |
| Préfixe  | Racine → Gauche → Droite | 50, 30, 20, 40, 70, 60, 80 |
| Postfixe | Gauche → Droite → Racine | 20, 40, 30, 60, 80, 70, 50 |

#### Suppression d'un nœud

Trois situations sont prises en charge.

| Cas                    | Traitement                            |
| ---------------------- | ------------------------------------- |
| Nœud sans enfant       | Suppression directe                   |
| Nœud avec un enfant    | Remplacement par son enfant           |
| Nœud avec deux enfants | Remplacement par le successeur infixe |

#### Exemple d'utilisation en C++

```cpp
#include "dataviz/structures/BinarySearchTree.h"

#include <iostream>

int main() {

    BinarySearchTree arbre;

    for (int valeur : {50, 30, 70, 20, 40, 60, 80}) {
        arbre.inserer(valeur);
    }

    if (arbre.rechercher(40)) {
        std::cout << "Valeur trouvee\n";
    }

    arbre.supprimer(30);

    for (int valeur : arbre.parcoursInfixe()) {
        std::cout << valeur << " ";
    }

    return 0;
}
```

Résultat attendu :

```text
Valeur trouvee
20 40 50 60 70 80
```

### 7.2. Graphe orienté pondéré

Le graphe est composé de sommets et d'arêtes orientées.

Chaque sommet dispose d'un identifiant, d'un nom et de coordonnées.
Chaque arête relie un sommet source à un sommet destination et possède
un poids numérique.

Les poids sont représentés par des nombres flottants finis et non négatifs.

Un graphe non orienté peut être représenté en ajoutant deux arêtes
de sens opposés.

#### Exemple

```mermaid
graph LR
    A((A)) -->|2| B((B))
    A -->|5| C((C))
    B -->|1| C
    B -->|4| D((D))
    C -->|2| D
    D -->|3| E((E))

    classDef sommet fill:#124168,color:#fff,stroke:#5CDBFF,stroke-width:2px
    class A,B,C,D,E sommet
```

#### Exemple d'utilisation en C++

```cpp
#include "dataviz/structures/Graph.h"

#include <iostream>

int main() {

    Graph graphe;

    graphe.ajouterSommet(1, "A");
    graphe.ajouterSommet(2, "B");
    graphe.ajouterSommet(3, "C");

    graphe.ajouterArete(1, 2, 2.5f);
    graphe.ajouterArete(1, 3, 5.0f);
    graphe.ajouterArete(2, 3, 1.0f);

    for (const auto* voisin : graphe.obtenirVoisins(1)) {
        std::cout << voisin->getNom() << " ";
    }

    return 0;
}
```

Résultat attendu :

```text
B C
```

#### Règles de validation

- Un identifiant de sommet doit être unique.
- Les deux extrémités d'une arête doivent exister.
- Les arêtes orientées dupliquées sont refusées.
- Les poids négatifs, infinis et NaN sont refusés.
- Les poids nuls sont acceptés.
- La suppression d'un sommet entraîne la suppression de ses arêtes incidentes.

### 7.3. Structures linéaires

L'architecture prévoit également plusieurs structures linéaires.

| Structure  | Principe                           |
| ---------- | ---------------------------------- |
| Array      | Stockage dans un tableau dynamique |
| LinkedList | Enchaînement de nœuds              |
| Stack      | Last In, First Out                 |
| Queue      | First In, First Out                |

Leur intégration graphique complète constitue une étape du développement collectif.

---

## 8. Algorithmes

### 8.1. BFS — Breadth-First Search

Le parcours en largeur explore les sommets niveau par niveau.

Il utilise une file pour mémoriser les sommets à visiter.

**Applications**

- Exploration d'un graphe.
- Recherche des sommets accessibles.
- Recherche d'un chemin comportant un nombre minimal d'arêtes dans un graphe non pondéré.

### 8.2. DFS — Depth-First Search

Le parcours en profondeur explore une branche aussi loin que possible
avant de revenir aux sommets précédents.

L'implémentation utilise une pile.

**Applications**

- Exploration en profondeur.
- Analyse de l'accessibilité.
- Étude des chemins et des composantes d'un graphe.

### 8.3. Dijkstra

L'algorithme de Dijkstra détermine les distances minimales entre un
sommet source et les sommets accessibles d'un graphe pondéré dont les
poids sont non négatifs.

Pour le graphe présenté précédemment, en choisissant A comme source,
les distances minimales sont les suivantes.

| Sommet | Distance | Plus court chemin |
| ------ | -------: | ----------------- |
| A      |        0 | A                 |
| B      |        2 | A → B             |
| C      |        3 | A → B → C         |
| D      |        5 | A → B → C → D     |
| E      |        8 | A → B → C → D → E |

### 8.4. Bubble Sort

Le tri à bulles compare les éléments adjacents d'un tableau et les
échange lorsqu'ils ne respectent pas l'ordre attendu.

Les comparaisons et les échanges peuvent être enregistrés sous forme
d'étapes d'animation.

### 8.5. Recherche dans un arbre

La recherche exploite les propriétés de l'arbre binaire de recherche
pour sélectionner le sous-arbre à explorer.

Exemple de recherche de la valeur 40.

```text
50 → 30 → 40
```

Les nœuds comparés sont enregistrés afin de permettre une représentation
graphique progressive du chemin de recherche.

---

## 9. Complexité algorithmique

Les notations utilisées sont les suivantes.

- `n` représente le nombre d'éléments.
- `h` représente la hauteur de l'arbre.
- `V` représente le nombre de sommets.
- `E` représente le nombre d'arêtes.

### 9.1. Arbre binaire de recherche

| Opération         | Arbre équilibré | Pire cas |
| ----------------- | --------------: | -------: |
| Recherche         |        O(log n) |     O(n) |
| Insertion         |        O(log n) |     O(n) |
| Suppression       |        O(log n) |     O(n) |
| Parcours infixe   |            O(n) |     O(n) |
| Parcours préfixe  |            O(n) |     O(n) |
| Parcours postfixe |            O(n) |     O(n) |

L'arbre implémenté ne réalise pas de rééquilibrage automatique.
Les opérations de recherche, d'insertion et de suppression ont une
complexité générale en O(h).

### 9.2. Opérations du graphe

Le modèle actuel utilise des collections de sommets et d'arêtes
stockées dans des vecteurs.

| Opération                                    | Complexité maximale |
| -------------------------------------------- | ------------------: |
| Recherche d'un sommet                        |                O(V) |
| Ajout d'un sommet avec contrôle des doublons |                O(V) |
| Suppression d'un sommet                      |            O(V + E) |
| Ajout d'une arête                            |            O(V + E) |
| Suppression d'une arête                      |            O(V + E) |
| Obtention des voisins d'un sommet            |            O(V + E) |

### 9.3. Algorithmes classiques

| Algorithme                                      | Complexité théorique de référence |
| ----------------------------------------------- | --------------------------------: |
| BFS avec listes d'adjacence                     |                          O(V + E) |
| DFS avec listes d'adjacence                     |                          O(V + E) |
| Dijkstra avec listes d'adjacence et tas binaire |                  O((V + E) log V) |
| Bubble Sort, pire cas                           |                             O(n²) |

Ces complexités de référence dépendent de la représentation des données.

Dans la version actuelle de DataVizUIT, la recherche des voisins
peut nécessiter un parcours de la collection complète des arêtes.
Les parcours BFS et DFS peuvent donc atteindre O(V(V + E)) dans le
pire cas, hors coût de génération et d'affichage des animations.

L'utilisation de listes d'adjacence constitue une piste d'optimisation.

---

## 10. Interface graphique et animations

### 10.1. Organisation de l'interface

L'interface graphique est organisée en quatre zones principales.

| Zone             | Fonction                                   |
| ---------------- | ------------------------------------------ |
| Barre supérieure | Navigation entre les structures            |
| Panneau gauche   | Saisie des données et choix des opérations |
| Zone centrale    | Représentation graphique                   |
| Panneau droit    | Progression et explications pédagogiques   |
| Barre inférieure | Commandes de lecture de l'animation        |

### 10.2. Identité visuelle

Le thème graphique repose sur une palette bleu nuit offrant un
contraste entre les structures, les commandes et les éléments actifs.

| Élément             | Couleur      | Code hexadécimal |
| ------------------- | ------------ | ---------------- |
| Arrière-plan        | Bleu nuit    | `#071120`        |
| Panneaux            | Bleu marine  | `#0E2036`        |
| Texte principal     | Blanc        | `#F7FBFF`        |
| Contours            | Bleu ciel    | `#6CBEFF`        |
| Visite et insertion | Vert menthe  | `#53E5BC`        |
| Comparaison         | Orange       | `#FFB550`        |
| Suppression         | Rouge corail | `#FF7F6F`        |

### 10.3. Types d'animation

| TypeEtape   | Signification            |
| ----------- | ------------------------ |
| `VISITER`   | Visite d'un élément      |
| `COMPARER`  | Comparaison de valeurs   |
| `ECHANGER`  | Échange de deux éléments |
| `INSERER`   | Insertion d'un élément   |
| `SUPPRIMER` | Suppression d'un élément |

### 10.4. Fonctionnement du moteur d'animation

```mermaid
flowchart TD
    A[Choix d'une opération] --> B[Validation des données]
    B --> C{Données valides ?}

    C -->|Non| D[Message d'erreur]
    C -->|Oui| E[Génération des étapes]

    E --> F[Chargement dans le moteur]
    F --> G[Lecture de l'étape courante]

    G --> H[Actualisation du visualiseur]
    H --> I{Fin des étapes ?}

    I -->|Non| G
    I -->|Oui| J[Résultat final]

    style A fill:#1769AA,color:#fff
    style D fill:#B84050,color:#fff
    style F fill:#075985,color:#fff
    style J fill:#0F766E,color:#fff
```

Le moteur d'animation permet de contrôler la progression des étapes
et de synchroniser leur affichage avec le rendu graphique.

Pour les opérations d'insertion et de suppression dans l'arbre,
la modification effective est appliquée à la fin de la séquence.

### 10.5. Commandes disponibles

| Commande    | Fonction                          |
| ----------- | --------------------------------- |
| Lire        | Démarrer ou reprendre l'animation |
| Pause       | Suspendre l'exécution             |
| Pas suivant | Exécuter une étape                |
| Arrêter     | Interrompre l'animation           |

### 10.6. Raccourcis clavier

| Touche   | Action                          |
| -------- | ------------------------------- |
| `Espace` | Lecture                         |
| `P`      | Pause                           |
| `→`      | Étape suivante                  |
| `R`      | Arrêt                           |
| `Tab`    | Changement du champ de saisie   |
| `Entrée` | Validation selon le champ actif |

Les raccourcis de lecture s'utilisent lorsque le curseur ne se trouve
pas dans un champ de saisie.

---

## 11. Installation et compilation

### 11.1. Prérequis

Pour compiler le projet sous Windows, les outils suivants sont nécessaires.

- Git
- Compilateur compatible C++17
- CMake 3.20 ou supérieur
- SFML 3
- MinGW-w64 et GNU Make
- MSYS2 UCRT64 recommandé

### 11.2. Installation des dépendances

Depuis le terminal MSYS2 UCRT64, installer les dépendances nécessaires.

```bash
pacman -S --needed \
mingw-w64-ucrt-x86_64-gcc \
mingw-w64-ucrt-x86_64-cmake \
mingw-w64-ucrt-x86_64-make \
mingw-w64-ucrt-x86_64-sfml
```

Pour une utilisation depuis PowerShell, vérifier que le répertoire
suivant est accessible dans la variable d'environnement `PATH`.

```text
C:\msys64\ucrt64\bin
```

### 11.3. Vérification de l'environnement

```powershell
g++ --version

cmake --version

mingw32-make --version

git --version
```

### 11.4. Clonage du projet

```bash
git clone https://github.com/meryem-ZRIOUIL/DataVizUIT.git

cd DataVizUIT
```

Pour utiliser la branche dédiée aux arbres et aux graphes après sa publication :

```bash
git switch feature/arbres-graphes
```

### 11.5. Configuration avec CMake

Depuis la racine du projet, exécuter la commande suivante.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DDATAVIZ_GUI=ON -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Release
```

### 11.6. Compilation

```powershell
cmake --build build -j 4
```

### 11.7. Lancement de l'application

```powershell
.\build\DataVizUIT.exe
```

L'application doit être lancée depuis la racine du projet afin de
permettre l'accès aux ressources du dossier `assets`.

### 11.8. Compilation et lancement automatiques

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DDATAVIZ_GUI=ON -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Release

if ($LASTEXITCODE -eq 0) {

    cmake --build build -j 4

    if ($LASTEXITCODE -eq 0) {

        ctest --test-dir build --output-on-failure

        if ($LASTEXITCODE -eq 0) {
            .\build\DataVizUIT.exe
        }
    }
}
```

---

## 12. Guide d'utilisation

### 12.1. Manipulation d'un arbre

1. Sélectionner l'onglet **Arbre**.
2. Saisir une valeur entière.
3. Choisir une opération.
4. Observer les comparaisons et les modifications.
5. Consulter les explications dans le panneau d'exécution.

#### Exemple de scénario

| Étape | Action          | Résultat attendu             |
| ----- | --------------- | ---------------------------- |
| 1     | Insérer 25      | Ajout du nouveau nœud        |
| 2     | Insérer 25      | Refus du doublon             |
| 3     | Rechercher 25   | Affichage du chemin          |
| 4     | Supprimer 25    | Suppression du nœud          |
| 5     | Parcours infixe | Affichage des valeurs triées |

### 12.2. Manipulation d'un graphe

1. Sélectionner l'onglet **Graphe**.
2. Saisir l'identifiant et le nom d'un sommet.
3. Ajouter les sommets nécessaires.
4. Indiquer les identifiants source et destination.
5. Saisir le poids de l'arête.
6. Ajouter l'arête.
7. Sélectionner un algorithme.
8. Observer les étapes de l'exécution.

### 12.3. Lecture d'une animation

Pendant l'exécution, l'utilisateur peut interrompre la lecture,
examiner une étape ou suivre la progression automatiquement.

Le panneau d'exécution fournit des informations sur l'opération en
cours et les éléments traités.

---

## 13. Tests et validation

La validation du projet repose sur des tests portant sur les
structures de données, les opérations élémentaires et les algorithmes.

### 13.1. Tests automatisés avec CTest

| Fichier             | Objectif                                      |
| ------------------- | --------------------------------------------- |
| `test_bst.cpp`      | Insertion, recherche, suppression et parcours |
| `test_graph.cpp`    | Gestion des sommets, arêtes et voisins        |
| `test_sommet.cpp`   | Création et modification d'un sommet          |
| `test_arete.cpp`    | Création et validation des poids              |
| `test_contrats.cpp` | Vérification des comportements et cas limites |
| `test_bfs.cpp`      | Validation du parcours en largeur             |
| `test_dfs.cpp`      | Validation du parcours en profondeur          |
| `test_dijkstra.cpp` | Validation des plus courts chemins            |

### 13.2. Exécution des tests

```powershell
ctest --test-dir build --output-on-failure
```

### 13.3. Résultats de validation

Les résultats suivants ont été obtenus lors de la validation locale
de la branche dédiée aux arbres et aux graphes.

| Indicateur                           | Résultat |
| ------------------------------------ | -------: |
| Programmes de tests CTest exécutés   |        8 |
| Programmes de tests réussis          |        8 |
| Programmes de tests en échec         |        0 |
| Vérifications de `test_contrats.cpp` |       37 |
| Vérifications réussies dans ce test  |       37 |

```text
100% tests passed, 0 tests failed out of 8
```

Ces résultats concernent les tests enregistrés dans CTest.
La validation visuelle des animations est réalisée séparément.

### 13.4. Cas particuliers vérifiés

- Arbre vide.
- Insertion d'une valeur dupliquée.
- Recherche d'une valeur inexistante.
- Suppression d'une feuille.
- Suppression d'un nœud avec un enfant.
- Suppression d'un nœud avec deux enfants.
- Suppression de la racine.
- Graphe vide.
- Sommet isolé.
- Identifiant dupliqué.
- Arête dupliquée.
- Poids négatif, infini ou NaN.
- Poids décimal et poids nul.
- Réutilisation des structures après réinitialisation.

### 13.5. Compilation sans interface graphique

Les tests des structures et des algorithmes peuvent être compilés
sans initialiser l'interface SFML.

```powershell
cmake -S . -B build-tests -G "MinGW Makefiles" -DDATAVIZ_GUI=OFF -DBUILD_TESTING=ON

cmake --build build-tests -j 4

ctest --test-dir build-tests --output-on-failure
```

---

## 14. Gestion de la mémoire

Le projet utilise les mécanismes modernes du C++ pour définir
explicitement la propriété des objets dynamiques.

### 14.1. Utilisation de std::unique_ptr

Les pointeurs intelligents sont utilisés pour gérer les ressources
possédées par les structures.

```cpp
std::unique_ptr<NoeudArbre> racine;

std::vector<std::unique_ptr<Sommet>> sommets;

std::vector<std::unique_ptr<Arete>> aretes;
```

### 14.2. Règles de propriété

| Objet propriétaire | Ressources possédées        |
| ------------------ | --------------------------- |
| BinarySearchTree   | Racine de l'arbre           |
| NoeudArbre         | Sous-arbres gauche et droit |
| Graph              | Sommets et arêtes           |
| Controleur         | Structure active            |

Les arêtes conservent des pointeurs non propriétaires vers les sommets
source et destination.

Lorsqu'un sommet est supprimé, les arêtes incidentes sont supprimées
avant la destruction du sommet.

Cette organisation limite les risques de fuite mémoire, de double
libération et d'accès à des objets détruits.

---

## 15. Répartition des responsabilités

Le développement de DataVizUIT repose sur une répartition des tâches
entre quatre membres complémentaires.

| Membre      | Responsabilité principale        | Composants                                              |
| ----------- | -------------------------------- | ------------------------------------------------------- |
| **Meryem**  | Algorithmes                      | BFS, DFS, Dijkstra, BubbleSort, GestionnaireAlgorithmes |
| **Zainab**  | Structures linéaires             | Array, LinkedList, Stack, Queue                         |
| **Snaizer** | Interface graphique et animation | SFML, Visualiseur, MoteurAnimation, EtapeAnimation      |
| **Zouhayre** | Structures non linéaires         | BinarySearchTree, NoeudArbre, Graph, Sommet, Arete      |

### Travail collaboratif

| Collaboration        | Objectif                                   |
| -------------------- | ------------------------------------------ |
| Meryem et Zouhayre    | Intégration des algorithmes avec le graphe |
| Meryem et Zainab     | Intégration du tri avec les tableaux       |
| Snaizer et Zainab    | Visualisation des structures linéaires     |
| Snaizer et Zouhayre   | Visualisation des arbres et des graphes    |
| Ensemble de l'équipe | Intégration, tests et validation finale    |

### Contribution de la branche feature/arbres-graphes

Cette branche regroupe notamment les travaux suivants.

- Implémentation des arbres binaires de recherche.
- Gestion des nœuds et de leur propriété mémoire.
- Implémentation des graphes orientés pondérés.
- Gestion des sommets et des arêtes.
- Validation des opérations et des cas particuliers.
- Intégration avec BFS, DFS et Dijkstra.
- Visualisation et animation des opérations sur les arbres.
- Amélioration du placement graphique des sommets.
- Contribution à l'interface graphique.
- Automatisation des tests avec CMake et CTest.

---

## 16. Perspectives d'amélioration

### Structures de données

- [ ] Intégration graphique complète des listes chaînées.
- [ ] Intégration des piles et des files.
- [ ] Ajout des arbres AVL.
- [ ] Ajout des tables de hachage.

### Algorithmes

- [ ] Intégration graphique complète du tri à bulles.
- [ ] Ajout de QuickSort et MergeSort.
- [ ] Ajout des algorithmes de Prim et Kruskal.
- [ ] Optimisation des parcours par listes d'adjacence.

### Interface graphique

- [ ] Déplacement des sommets avec la souris.
- [ ] Réglage interactif de la vitesse.
- [ ] Bouton de réinitialisation des structures.
- [ ] Sauvegarde et chargement des structures.
- [ ] Zoom et déplacement de la zone de visualisation.
- [ ] Affichage du pseudo-code pendant l'exécution.
- [ ] Affichage des statistiques d'exécution.

### Qualité logicielle

- [ ] Extension de la couverture des tests.
- [ ] Intégration continue avec GitHub Actions.
- [ ] Tests automatisés de l'interface graphique.
- [ ] Documentation technique générée avec Doxygen.
- [ ] Validation sur d'autres systèmes d'exploitation.

---

## 17. Contribution

Le projet utilise Git et GitHub pour organiser le développement
collaboratif.

### Organisation des branches

| Branche                  | Rôle                                |
| ------------------------ | ----------------------------------- |
| `main`                   | Version principale du projet        |
| `feature/arbres-graphes` | Développement des arbres et graphes |
| `feature/sfml-interface` | Développement de l'interface SFML   |

### Processus de contribution

1. Récupérer la dernière version du dépôt.
2. Créer une branche dédiée à la fonctionnalité.
3. Développer et tester les modifications.
4. Vérifier la compilation du projet.
5. Créer un commit descriptif.
6. Publier la branche sur GitHub.
7. Ouvrir une Pull Request pour la revue collective.

### Conventions de commits

| Préfixe    | Utilisation                          |
| ---------- | ------------------------------------ |
| `feat`     | Nouvelle fonctionnalité              |
| `fix`      | Correction d'une erreur              |
| `docs`     | Documentation                        |
| `test`     | Ajout ou modification de tests       |
| `refactor` | Amélioration de la structure du code |
| `style`    | Mise en forme du code                |
| `build`    | Configuration de la compilation      |
| `chore`    | Maintenance du projet                |

Exemples :

```text
feat: implement binary search tree operations

feat: add weighted directed graph management

feat: animate tree insertion and deletion

fix: prevent duplicate graph edges

test: add tree and graph validation cases

docs: document project architecture and installation
```

### Bonnes pratiques

- Respecter l'architecture existante.
- Conserver la séparation entre logique et visualisation.
- Tester les fonctionnalités avant leur intégration.
- Éviter les modifications non coordonnées des composants partagés.
- Ne pas versionner les fichiers exécutables et les dossiers de compilation.
- Documenter les nouvelles fonctionnalités.

---

## 18. Cadre académique

| Information            | Description                                                          |
| ---------------------- | -------------------------------------------------------------------- |
| Projet                 | DataVizUIT                                                           |
| Université             | Université Ibn Tofaïl                                                |
| Ville                  | Kénitra, Maroc                                                       |
| Formation              | Master Intelligence Artificielle et Objets Connectés                 |
| Domaine                | Programmation orientée objet, algorithmique et structures de données |
| Langage principal      | C++17                                                                |
| Bibliothèque graphique | SFML 3                                                               |
| Année universitaire    | 2026–2027                                                            |
| Type de projet         | Projet académique collaboratif                                       |

### Ressources

- [Documentation C++](https://en.cppreference.com/)
- [Documentation SFML](https://www.sfml-dev.org/)
- [Documentation CMake](https://cmake.org/documentation/)
- [Documentation Git](https://git-scm.com/doc)
- [Dépôt GitHub DataVizUIT](https://github.com/meryem-ZRIOUIL/DataVizUIT)

---

<div align="center">

### DataVizUIT

**Visualiser • Comprendre • Expérimenter**

Projet académique développé par l'équipe DataVizUIT

Université Ibn Tofaïl — Kénitra, Maroc

</div>
