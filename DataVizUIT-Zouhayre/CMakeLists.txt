cmake_minimum_required(VERSION 3.20)

project(DataVizUIT VERSION 1.0 LANGUAGES CXX)

# =====================================================
# Configuration C++
# =====================================================

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =====================================================
# Configuration des tests
# =====================================================

include(CTest)

if(BUILD_TESTING)

    add_library(model_tests STATIC

        src/structures/BinarySearchTree.cpp
        src/structures/NoeudArbre.cpp

        src/structures/Graph.cpp
        src/structures/Sommet.cpp
        src/structures/Arete.cpp

        src/animation/EtapeAnimation.cpp

        src/algorithms/Algorithme.cpp
        src/algorithms/BFS.cpp
        src/algorithms/DFS.cpp
        src/algorithms/Dijkstra.cpp
    )

    target_include_directories(
        model_tests PUBLIC include
    )

    foreach(name
        bst
        graph
        sommet
        arete
        contrats
        bfs
        dfs
        dijkstra
    )

        add_executable(
            test_${name}
            tests/test_${name}.cpp
        )

        target_link_libraries(
            test_${name}
            PRIVATE model_tests
        )

        add_test(
            NAME ${name}
            COMMAND test_${name}
        )

    endforeach()

endif()

# =====================================================
# Configuration de l'interface graphique
# =====================================================

option(
    DATAVIZ_GUI
    "Build the SFML application"
    ON
)

if(NOT DATAVIZ_GUI)
    return()
endif()

if(WIN32 AND NOT SFML_DIR)
    list(APPEND CMAKE_PREFIX_PATH "C:/msys64/ucrt64")
endif()

find_package(
    SFML 3
    COMPONENTS Graphics Window System
    REQUIRED
)

# =====================================================
# Application principale
# =====================================================

add_executable(DataVizUIT

    src/main.cpp

    # Structures de donnees

    src/structures/Array.cpp
    src/structures/NoeudArbre.cpp
    src/structures/BinarySearchTree.cpp
    src/structures/Sommet.cpp
    src/structures/Arete.cpp
    src/structures/Graph.cpp
    src/structures/NoeudListe.cpp
    src/structures/LinkedList.cpp

    # Algorithmes

    src/algorithms/Algorithme.cpp
    src/algorithms/BFS.cpp
    src/algorithms/DFS.cpp
    src/algorithms/Dijkstra.cpp
    src/algorithms/BubbleSort.cpp
    src/algorithms/RechercheArbre.cpp
    src/algorithms/GestionnaireAlgorithmes.cpp

    # Animation

    src/animation/EtapeAnimation.cpp
    src/animation/ApplicationEtape.cpp
    src/animation/MoteurAnimation.cpp

    # Application

    src/application/Controleur.cpp
    src/application/Application.cpp
    src/application/Interface.cpp

    # Visualisation

    src/visualization/Visualiseur.cpp
)

# =====================================================
# Dossier des headers
# =====================================================

target_include_directories(
    DataVizUIT PRIVATE include
)

# =====================================================
# Bibliotheques SFML
# =====================================================

target_link_libraries(
    DataVizUIT PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)