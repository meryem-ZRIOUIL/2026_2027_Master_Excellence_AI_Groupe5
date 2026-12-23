#pragma once

#include "dataviz/application/Message.h"

#include <optional>
#include <string>
#include <vector>

enum class GenreVariable
{
    Valeur,     // plain value
    Indice,     // index in the array, shown under its box
    Sommet,     // graph vertex, shown on it
    Noeud       // pointer to a list or tree node, shown on it
};

struct VariableVue
{
    std::string nom;
    std::string valeur;
    GenreVariable genre = GenreVariable::Valeur;
    std::optional<int> cible;   // element designated by an index, vertex or pointer
    bool change = false;        // modified by the current line
};

struct ConditionVue
{
    std::string expression;     // valeur < courant->valeur
    std::string evaluee;        // 40 < 50
    bool resultat = false;
};

// State of the program right after one line has run. The structure itself
// is in EtapeAnimation::etat: both always describe the same instant.
struct EtatProgramme
{
    int ligne = -1;             // index in the displayed listing, -1 when there is none
    std::string instruction;    // text of what ran, as captured from the compiled code
    TexteBilingue explication;
    std::optional<ConditionVue> condition;
    std::vector<VariableVue> variables;
    std::vector<std::string> pileAppels;    // outermost call first
    bool majeure = true;        // kept in "operation" mode
};
