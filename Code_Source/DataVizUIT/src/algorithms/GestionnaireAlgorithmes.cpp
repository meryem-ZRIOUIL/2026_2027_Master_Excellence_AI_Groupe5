#include "dataviz/algorithms/GestionnaireAlgorithmes.h"

#include "dataviz/algorithms/AlgorithmesArbre.h"
#include "dataviz/algorithms/AlgorithmesGraphe.h"
#include "dataviz/algorithms/AlgorithmesRecherche.h"
#include "dataviz/algorithms/AlgorithmesTri.h"

TypeStructure GestionnaireAlgorithmes::structureAttendue(IdAlgorithme id)
{
    switch (id)
    {
        case IdAlgorithme::TriBulles:
        case IdAlgorithme::TriSelection:
        case IdAlgorithme::TriInsertion:
        case IdAlgorithme::TriFusion:
        case IdAlgorithme::TriRapide:
        case IdAlgorithme::RechercheDichotomique:
            return TypeStructure::Array;

        case IdAlgorithme::RechercheLineaire:   // also works on a list; the caller picks
            return TypeStructure::Array;

        case IdAlgorithme::ListeMilieu:
        case IdAlgorithme::ListeInverser:
            return TypeStructure::LinkedList;

        case IdAlgorithme::ArbrePrefixe:
        case IdAlgorithme::ArbreInfixe:
        case IdAlgorithme::ArbreSuffixe:
        case IdAlgorithme::ArbreLargeur:
        case IdAlgorithme::ArbreMinimum:
        case IdAlgorithme::ArbreMaximum:
        case IdAlgorithme::ArbreHauteur:
            return TypeStructure::BinarySearchTree;

        case IdAlgorithme::GrapheBFS:
        case IdAlgorithme::GrapheDFS:
        case IdAlgorithme::GrapheDijkstra:
        case IdAlgorithme::GrapheTopologique:
            return TypeStructure::Graph;
    }

    return TypeStructure::Array;
}

bool GestionnaireAlgorithmes::aBesoinParametre(IdAlgorithme id)
{
    switch (id)
    {
        case IdAlgorithme::RechercheLineaire:
        case IdAlgorithme::RechercheDichotomique:
        case IdAlgorithme::GrapheBFS:
        case IdAlgorithme::GrapheDFS:
        case IdAlgorithme::GrapheDijkstra:
            return true;
        default:
            return false;
    }
}

ResultatAlgorithme GestionnaireAlgorithmes::executer(IdAlgorithme id, StructureDonnees& structure, int parametre)
{
    ResultatAlgorithme resultat;

    auto refuser = [&](const std::string& cle, std::vector<std::string> arguments = {})
    {
        resultat.ok = false;
        resultat.erreur = {cle, std::move(arguments), TypeMessage::Erreur};
        return resultat;
    };

    auto* tableau = dynamic_cast<Array*>(&structure);
    auto* liste = dynamic_cast<LinkedList*>(&structure);
    auto* arbre = dynamic_cast<BinarySearchTree*>(&structure);
    auto* graphe = dynamic_cast<Graph*>(&structure);

    algorithmeCourant.reset();

    if (structure.estVide())
        return refuser("err.structureVide");

    switch (id)
    {
        case IdAlgorithme::TriBulles:
            if (!tableau) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<TriBullesAnime>(*tableau);
            break;
        case IdAlgorithme::TriSelection:
            if (!tableau) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<SelectionSort>(*tableau);
            break;
        case IdAlgorithme::TriInsertion:
            if (!tableau) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<InsertionSort>(*tableau);
            break;
        case IdAlgorithme::TriFusion:
            if (!tableau) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<MergeSort>(*tableau);
            break;
        case IdAlgorithme::TriRapide:
            if (!tableau) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<QuickSort>(*tableau);
            break;

        case IdAlgorithme::RechercheLineaire:
            if (tableau)
                algorithmeCourant = std::make_unique<RechercheLineaire>(*tableau, parametre);
            else if (liste)
                algorithmeCourant = std::make_unique<RechercheLineaire>(*liste, parametre);
            else
                return refuser("err.incompatible");
            break;
        case IdAlgorithme::RechercheDichotomique:
            if (!tableau) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<RechercheDichotomique>(*tableau, parametre);
            break;

        case IdAlgorithme::ListeMilieu:
            if (!liste) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<MilieuListe>(*liste);
            break;
        case IdAlgorithme::ListeInverser:
            if (!liste) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<InverserListe>(*liste);
            break;

        case IdAlgorithme::ArbrePrefixe:
            if (!arbre) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<ParcoursArbre>(*arbre, OrdreParcours::Prefixe);
            break;
        case IdAlgorithme::ArbreInfixe:
            if (!arbre) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<ParcoursArbre>(*arbre, OrdreParcours::Infixe);
            break;
        case IdAlgorithme::ArbreSuffixe:
            if (!arbre) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<ParcoursArbre>(*arbre, OrdreParcours::Suffixe);
            break;
        case IdAlgorithme::ArbreLargeur:
            if (!arbre) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<ParcoursArbre>(*arbre, OrdreParcours::Largeur);
            break;
        case IdAlgorithme::ArbreMinimum:
            if (!arbre) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<ExtremeArbre>(*arbre, true);
            break;
        case IdAlgorithme::ArbreMaximum:
            if (!arbre) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<ExtremeArbre>(*arbre, false);
            break;
        case IdAlgorithme::ArbreHauteur:
            if (!arbre) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<HauteurArbre>(*arbre);
            break;

        case IdAlgorithme::GrapheBFS:
        case IdAlgorithme::GrapheDFS:
        case IdAlgorithme::GrapheDijkstra:
            if (!graphe) return refuser("err.incompatible");
            if (!graphe->contientSommet(parametre)) return refuser("err.sommetAbsent", {std::to_string(parametre)});

            if (id == IdAlgorithme::GrapheBFS)
                algorithmeCourant = std::make_unique<ParcoursLargeur>(*graphe, parametre);
            else if (id == IdAlgorithme::GrapheDFS)
                algorithmeCourant = std::make_unique<ParcoursProfondeur>(*graphe, parametre);
            else
                algorithmeCourant = std::make_unique<PlusCourtChemin>(*graphe, parametre);
            break;
        case IdAlgorithme::GrapheTopologique:
            if (!graphe) return refuser("err.incompatible");
            algorithmeCourant = std::make_unique<TriTopologique>(*graphe);
            break;
    }

    algorithmeCourant->executer();

    if (algorithmeCourant->aErreur())
        return refuser(algorithmeCourant->getCleErreur());

    resultat.ok = true;
    resultat.cleNom = algorithmeCourant->cleNom();
    resultat.etapes = algorithmeCourant->prendreEtapes();
    return resultat;
}
