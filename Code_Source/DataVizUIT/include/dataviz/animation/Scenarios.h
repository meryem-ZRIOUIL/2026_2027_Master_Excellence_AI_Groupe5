#pragma once

#include "dataviz/animation/EtapeAnimation.h"

#include <string>
#include <vector>

// Animation steps for the everyday operations (insert, delete, search).
// The real structure has already been changed by the time these are built:
// they replay what happened, step by step, from the "before" picture.
namespace Scenarios
{
    using Etapes = std::vector<EtapeAnimation>;
    using Arguments = std::vector<std::string>;

    // A single step showing `etat`.
    Etapes unique(TypeEtape type, const Instantane& etat, Surbrillance surbrillance,
                  const std::string& cle, Arguments arguments = {},
                  TypeMessage typeMessage = TypeMessage::Succes);

    // `parcours`: the structure is walked node by node (linked list).
    // `decalage`: elements are shifted to make room / close the gap (array).
    Etapes insererLineaire(TypeStructure type, const std::vector<int>& avant, int position, int valeur,
                           bool parcours, bool decalage, const std::string& cleFinale, Arguments argumentsFinals);

    Etapes supprimerLineaire(TypeStructure type, const std::vector<int>& avant, int position,
                             bool parcours, bool decalage, const std::string& cleFinale, Arguments argumentsFinals);

    // Compares `cible` with each element until found (or all compared).
    Etapes rechercherLineaire(TypeStructure type, const std::vector<int>& valeurs, int cible);

    Etapes arbreInserer(const Instantane& avant, const Instantane& apres, int valeur);
    Etapes arbreSupprimer(const Instantane& avant, const Instantane& apres, int valeur);
    Etapes arbreRechercher(const Instantane& arbre, int valeur);
}
