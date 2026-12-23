#include "dataviz/algorithms/GestionnaireAlgorithmes.h"

#include "dataviz/algorithms/OperationsArbre.h"
#include "dataviz/algorithms/OperationsGraphe.h"
#include "dataviz/algorithms/OperationsLineaires.h"
#include "dataviz/algorithms/OperationsTableau.h"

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

std::unique_ptr<Algorithme> GestionnaireAlgorithmes::creer(IdAlgorithme id, StructureDonnees& structure, int a, int b)
{
    if (auto* tableau = dynamic_cast<Array*>(&structure))
    {
        switch (id)
        {
            case IdAlgorithme::TableauInserer:        return std::make_unique<TableauInserer>(*tableau, a, b);
            case IdAlgorithme::TableauSupprimer:      return std::make_unique<TableauSupprimer>(*tableau, a);
            case IdAlgorithme::TableauLire:           return std::make_unique<TableauLire>(*tableau, a);
            case IdAlgorithme::RechercheLineaire:     return std::make_unique<TableauRechercher>(*tableau, a);
            case IdAlgorithme::RechercheDichotomique: return std::make_unique<RechercheDichotomique>(*tableau, a);
            case IdAlgorithme::TriBulles:             return std::make_unique<TriBulles>(*tableau);
            case IdAlgorithme::TriSelection:          return std::make_unique<TriSelection>(*tableau);
            case IdAlgorithme::TriInsertion:          return std::make_unique<TriInsertion>(*tableau);
            case IdAlgorithme::TriFusion:             return std::make_unique<TriFusion>(*tableau);
            case IdAlgorithme::TriRapide:             return std::make_unique<TriRapide>(*tableau);
            default:                                  return nullptr;
        }
    }

    if (auto* liste = dynamic_cast<LinkedList*>(&structure))
    {
        switch (id)
        {
            case IdAlgorithme::ListeInserer:
                if (a == 0)
                    return std::make_unique<ListeInsererDebut>(*liste, b);
                if (a == liste->getTaille())
                    return std::make_unique<ListeInsererFin>(*liste, b);
                return std::make_unique<ListeInsererPosition>(*liste, a, b);

            case IdAlgorithme::ListeInsererQueue: return std::make_unique<ListeInsererFin>(*liste, b);
            case IdAlgorithme::ListeSupprimer:    return std::make_unique<ListeSupprimer>(*liste, a);
            case IdAlgorithme::RechercheLineaire: return std::make_unique<ListeRechercher>(*liste, a);
            case IdAlgorithme::ListeMilieu:       return std::make_unique<ListeMilieu>(*liste);
            case IdAlgorithme::ListeInverser:     return std::make_unique<ListeInverser>(*liste);
            default:                              return nullptr;
        }
    }

    if (auto* pile = dynamic_cast<Stack*>(&structure))
    {
        switch (id)
        {
            case IdAlgorithme::PileEmpiler: return std::make_unique<PileEmpiler>(*pile, a);
            case IdAlgorithme::PileDepiler: return std::make_unique<PileDepiler>(*pile);
            case IdAlgorithme::PileSommet:  return std::make_unique<PileSommet>(*pile);
            default:                        return nullptr;
        }
    }

    if (auto* file = dynamic_cast<Queue*>(&structure))
    {
        switch (id)
        {
            case IdAlgorithme::FileEnfiler: return std::make_unique<FileEnfiler>(*file, a);
            case IdAlgorithme::FileDefiler: return std::make_unique<FileDefiler>(*file);
            case IdAlgorithme::FilePremier: return std::make_unique<FilePremier>(*file);
            default:                        return nullptr;
        }
    }

    if (auto* arbre = dynamic_cast<BinarySearchTree*>(&structure))
    {
        switch (id)
        {
            case IdAlgorithme::ArbreInserer:    return std::make_unique<ArbreInserer>(*arbre, a);
            case IdAlgorithme::ArbreSupprimer:  return std::make_unique<ArbreSupprimer>(*arbre, a);
            case IdAlgorithme::ArbreRechercher: return std::make_unique<ArbreRechercher>(*arbre, a);
            case IdAlgorithme::ArbrePrefixe:    return std::make_unique<ArbreParcours>(*arbre, OrdreParcours::Prefixe);
            case IdAlgorithme::ArbreInfixe:     return std::make_unique<ArbreParcours>(*arbre, OrdreParcours::Infixe);
            case IdAlgorithme::ArbreSuffixe:    return std::make_unique<ArbreParcours>(*arbre, OrdreParcours::Suffixe);
            case IdAlgorithme::ArbreLargeur:    return std::make_unique<ArbreLargeur>(*arbre);
            case IdAlgorithme::ArbreMinimum:    return std::make_unique<ArbreMinimum>(*arbre);
            case IdAlgorithme::ArbreMaximum:    return std::make_unique<ArbreMaximum>(*arbre);
            case IdAlgorithme::ArbreHauteur:    return std::make_unique<ArbreHauteur>(*arbre);
            default:                            return nullptr;
        }
    }

    if (auto* graphe = dynamic_cast<Graph*>(&structure))
    {
        switch (id)
        {
            case IdAlgorithme::GrapheBFS:         return std::make_unique<GrapheBFS>(*graphe, a);
            case IdAlgorithme::GrapheDFS:         return std::make_unique<GrapheDFS>(*graphe, a);
            case IdAlgorithme::GrapheDijkstra:    return std::make_unique<GrapheDijkstra>(*graphe, a);
            case IdAlgorithme::GrapheTopologique: return std::make_unique<GrapheTriTopologique>(*graphe);
            default:                              return nullptr;
        }
    }

    return nullptr;
}

ResultatAlgorithme GestionnaireAlgorithmes::executer(IdAlgorithme id, StructureDonnees& structure, int a, int b)
{
    ResultatAlgorithme resultat;

    auto refuser = [&](const std::string& cle, std::vector<std::string> arguments = {})
    {
        resultat.erreur = {cle, std::move(arguments), TypeMessage::Erreur};
        return resultat;
    };

    algorithmeCourant = creer(id, structure, a, b);

    if (!algorithmeCourant)
        return refuser("err.incompatible");

    // Insertions work on an empty structure, and popping an empty stack or
    // queue is a case worth seeing: the code handles it itself.
    const bool accepteVide = id == IdAlgorithme::TableauInserer || id == IdAlgorithme::ListeInserer ||
                             id == IdAlgorithme::ListeInsererQueue || id == IdAlgorithme::PileEmpiler || id == IdAlgorithme::FileEnfiler ||
                             id == IdAlgorithme::ArbreInserer || id == IdAlgorithme::PileDepiler ||
                             id == IdAlgorithme::FileDefiler;

    if (structure.estVide() && !accepteVide)
        return refuser("err.structureVide");

    const bool insertion = id == IdAlgorithme::TableauInserer || id == IdAlgorithme::ListeInserer;
    const bool positionnee = insertion || id == IdAlgorithme::TableauSupprimer || id == IdAlgorithme::TableauLire ||
                             id == IdAlgorithme::ListeSupprimer;
    const int derniere = insertion ? structure.getTaille() : structure.getTaille() - 1;

    if (positionnee && (a < 0 || a > derniere))
        return refuser("err.position", {std::to_string(a), std::to_string(derniere)});

    if (const auto* graphe = dynamic_cast<const Graph*>(&structure))
    {
        if (aBesoinParametre(id) && !graphe->contientSommet(a))
            return refuser("err.sommetAbsent", {std::to_string(a)});
    }

    // The recursive deletion expects a value that exists.
    if (const auto* arbre = dynamic_cast<const BinarySearchTree*>(&structure))
    {
        if (id == IdAlgorithme::ArbreSupprimer && !arbre->rechercher(a))
            return refuser("err.arbreAbsent", {std::to_string(a)});
    }

    algorithmeCourant->executer();

    if (algorithmeCourant->aErreur())
        return refuser(algorithmeCourant->getCleErreur());

    resultat.ok = true;
    resultat.cleNom = algorithmeCourant->cleNom();
    resultat.code = algorithmeCourant->getCode();
    resultat.etapes = algorithmeCourant->prendreEtapes();
    return resultat;
}

const Algorithme* GestionnaireAlgorithmes::getCourant() const
{
    return algorithmeCourant.get();
}
