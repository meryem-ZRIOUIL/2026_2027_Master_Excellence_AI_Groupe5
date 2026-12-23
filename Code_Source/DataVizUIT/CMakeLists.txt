cmake_minimum_required(VERSION 3.24)

project(DataVizUIT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

option(DATAVIZ_BUILD_TESTS "Build the test programs" ON)

# ------------------------------------------------------------------
# SFML 3: use an installed copy if there is one, otherwise download
# and build it with the project (first configure takes a few minutes).
# ------------------------------------------------------------------
find_package(SFML 3 COMPONENTS Graphics QUIET)

if(NOT SFML_FOUND)
    message(STATUS "SFML 3 not found on the system: fetching it from GitHub")

    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(SFML)
endif()

# ------------------------------------------------------------------
# Core: data structures, algorithms and animation logic (no SFML).
# ------------------------------------------------------------------
add_library(dataviz_core STATIC
    src/structures/StructureDonnees.cpp
    src/structures/Array.cpp
    src/structures/NoeudListe.cpp
    src/structures/LinkedList.cpp
    src/structures/Stack.cpp
    src/structures/Queue.cpp
    src/structures/NoeudArbre.cpp
    src/structures/BinarySearchTree.cpp
    src/structures/Sommet.cpp
    src/structures/Arete.cpp
    src/structures/Graph.cpp

    src/animation/Instantane.cpp
    src/animation/MoteurAnimation.cpp

    src/pedagogie/CodeSource.cpp
    src/pedagogie/Traceur.cpp
    src/pedagogie/Predicteur.cpp

    src/algorithms/Algorithme.cpp
    src/algorithms/BubbleSort.cpp
    src/algorithms/EtapeExecution.cpp
    src/algorithms/OperationsTableau.cpp
    src/algorithms/OperationsLineaires.cpp
    src/algorithms/OperationsArbre.cpp
    src/algorithms/OperationsGraphe.cpp
    src/algorithms/GestionnaireAlgorithmes.cpp
)

target_include_directories(dataviz_core PUBLIC include)

# ------------------------------------------------------------------
# Application
# ------------------------------------------------------------------
add_executable(DataVizUIT
    src/main.cpp

    src/application/Application.cpp
    src/application/Controleur.cpp

    src/animation/EtapeAnimation.cpp

    src/visualization/Dessin.cpp
    src/visualization/Theme.cpp
    src/visualization/Traduction.cpp
    src/visualization/Visualiseur.cpp
    src/visualization/Interface.cpp
    src/visualization/PanneauLecon.cpp
    src/visualization/PageAccueil.cpp
    src/visualization/ui/Bouton.cpp
    src/visualization/ui/BoutonIcone.cpp
    src/visualization/ui/ChampTexte.cpp
    src/visualization/ui/Etiquette.cpp
    src/visualization/ui/Glissiere.cpp
    src/visualization/ui/MenuContextuel.cpp
    src/visualization/ui/BoiteDialogue.cpp
)

target_link_libraries(DataVizUIT PRIVATE dataviz_core SFML::Graphics)
target_compile_definitions(DataVizUIT PRIVATE DATAVIZ_ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")

if(MSVC)
    target_compile_options(dataviz_core PRIVATE /W4 /utf-8)
    target_compile_options(DataVizUIT PRIVATE /W4 /utf-8)
else()
    target_compile_options(dataviz_core PRIVATE -Wall -Wextra)
    target_compile_options(DataVizUIT PRIVATE -Wall -Wextra)
endif()

# MinGW: link the C++ runtime statically so the .exe runs without the
# compiler's DLLs on the PATH.
if(MINGW)
    target_link_options(DataVizUIT PRIVATE -static)
endif()

# Copy the assets (fonts) next to the executable.
add_custom_command(TARGET DataVizUIT POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:DataVizUIT>/assets)

# ------------------------------------------------------------------
# Tests (run with: ctest --test-dir build)
# ------------------------------------------------------------------
if(DATAVIZ_BUILD_TESTS)
    enable_testing()

    add_executable(test_algorithmes tests/test_algorithmes.cpp)
    target_link_libraries(test_algorithmes PRIVATE dataviz_core)
    add_test(NAME algorithmes COMMAND test_algorithmes)

    add_executable(test_bubble_sort tests/test_bubble_sort.cpp)
    target_link_libraries(test_bubble_sort PRIVATE dataviz_core)
    add_test(NAME bubble_sort COMMAND test_bubble_sort)
endif()
