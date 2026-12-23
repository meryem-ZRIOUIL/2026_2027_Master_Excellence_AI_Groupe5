cmake_minimum_required(VERSION 3.24)

project(DataVizUIT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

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

add_executable(DataVizUIT
    src/main.cpp

    src/application/Application.cpp
    src/application/Controleur.cpp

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

    src/visualization/Traduction.cpp
    src/visualization/Visualiseur.cpp
    src/visualization/Interface.cpp
    src/visualization/ui/Bouton.cpp
    src/visualization/ui/ChampTexte.cpp
    src/visualization/ui/Etiquette.cpp

    # Algorithms
    src/algorithms/BubbleSort.cpp
    src/algorithms/EtapeExecution.cpp
)

target_include_directories(DataVizUIT PRIVATE include)
target_link_libraries(DataVizUIT PRIVATE SFML::Graphics)
target_compile_definitions(DataVizUIT PRIVATE DATAVIZ_ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")

if(MSVC)
    target_compile_options(DataVizUIT PRIVATE /W4 /utf-8)
else()
    target_compile_options(DataVizUIT PRIVATE -Wall -Wextra)
endif()

# MinGW: link the C++ runtime statically so the .exe runs without the
# compiler's DLLs on the PATH.
if(MINGW)
    target_link_options(DataVizUIT PRIVATE -static)
endif()

# Copy the assets (font) next to the executable.
add_custom_command(TARGET DataVizUIT POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:DataVizUIT>/assets)


# ------------------------------------------------------------------
# Unit Tests
# ------------------------------------------------------------------
include(CTest)

if(BUILD_TESTING)
    add_executable(test_binary_search_tree
        tests/test_binary_search_tree.cpp
        src/structures/StructureDonnees.cpp
        src/structures/NoeudArbre.cpp
        src/structures/BinarySearchTree.cpp
    )

    target_include_directories(test_binary_search_tree PRIVATE include)

    if(MSVC)
        target_compile_options(test_binary_search_tree PRIVATE /UNDEBUG)
    else()
        target_compile_options(test_binary_search_tree PRIVATE -UNDEBUG)
    endif()

    add_test(
        NAME BinarySearchTreeTests
        COMMAND test_binary_search_tree
    )
endif()

# Animation engine
target_sources(DataVizUIT PRIVATE
    src/animation/EtapeAnimation.cpp
    src/animation/MoteurAnimation.cpp
)

# Animation tests
include(CTest)
if(BUILD_TESTING)
    add_executable(test_animation
        tests/test_animation.cpp
        src/animation/EtapeAnimation.cpp
        src/animation/MoteurAnimation.cpp
    )
    target_include_directories(test_animation PRIVATE include)
    target_compile_features(test_animation PRIVATE cxx_std_17)
    add_test(NAME animation_tests COMMAND test_animation)
endif()
