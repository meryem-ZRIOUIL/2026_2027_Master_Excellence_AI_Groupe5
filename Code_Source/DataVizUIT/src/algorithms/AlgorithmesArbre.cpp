#include "dataviz/algorithms/AlgorithmesArbre.h"

#include <functional>
#include <queue>
#include <string>

namespace
{
    std::string s(int valeur)
    {
        return std::to_string(valeur);
    }
}

// ==========================================
// TRAVERSALS
// ==========================================

ParcoursArbre::ParcoursArbre(const BinarySearchTree& arbre, OrdreParcours ordre)
    : arbre(Instantane::depuis(TypeStructure::BinarySearchTree, arbre)), ordre(ordre)
{
}

std::string ParcoursArbre::cleNom() const
{
    switch (ordre)
    {
        case OrdreParcours::Prefixe: return "algo.prefixe";
        case OrdreParcours::Infixe:  return "algo.infixe";
        case OrdreParcours::Suffixe: return "algo.suffixe";
        case OrdreParcours::Largeur: return "algo.largeur";
    }
    return "";
}

void ParcoursArbre::executer()
{
    if (arbre.noeuds.empty())
        return;

    std::vector<int> parcours;   // indices of nodes in visiting order

    std::function<void(int)> profondeur = [&](int indice)
    {
        if (indice < 0)
            return;

        const NoeudVue& noeud = arbre.noeuds[indice];

        if (ordre == OrdreParcours::Prefixe)
            parcours.push_back(indice);

        profondeur(noeud.gauche);

        if (ordre == OrdreParcours::Infixe)
            parcours.push_back(indice);

        profondeur(noeud.droite);

        if (ordre == OrdreParcours::Suffixe)
            parcours.push_back(indice);
    };

    if (ordre == OrdreParcours::Largeur)
    {
        std::queue<int> file;
        file.push(0);

        while (!file.empty())
        {
            const int indice = file.front();
            file.pop();
            parcours.push_back(indice);

            if (arbre.noeuds[indice].gauche >= 0)
                file.push(arbre.noeuds[indice].gauche);
            if (arbre.noeuds[indice].droite >= 0)
                file.push(arbre.noeuds[indice].droite);
        }
    }
    else
    {
        profondeur(0);
    }

    ajouter(TypeEtape::Initial, arbre, {}, "anim.parcours.debut", {"@" + cleNom()});

    Surbrillance surbrillance;
    std::vector<int> valeurs;

    for (std::size_t k = 0; k < parcours.size(); k++)
    {
        const int valeur = arbre.noeuds[parcours[k]].valeur;
        valeurs.push_back(valeur);

        for (auto& [cle, etat] : surbrillance.elements)
            etat = EtatVisuel::Trouve;

        surbrillance.elements[valeur] = EtatVisuel::Actif;
        surbrillance.etiquettes[valeur] = s(static_cast<int>(k) + 1);

        ajouter(TypeEtape::Visiter, arbre, surbrillance, "anim.parcours.visiter",
                {s(valeur), s(static_cast<int>(k) + 1)}, TypeMessage::Info, 1.f);
    }

    for (auto& [cle, etat] : surbrillance.elements)
        etat = EtatVisuel::Trouve;

    ajouter(TypeEtape::Terminer, arbre, surbrillance, "anim.parcours.resultat",
            {joindreValeurs(valeurs, " → ")}, TypeMessage::Succes, 1.6f);
}

// ==========================================
// MIN / MAX
// ==========================================

ExtremeArbre::ExtremeArbre(const BinarySearchTree& arbre, bool minimum)
    : arbre(Instantane::depuis(TypeStructure::BinarySearchTree, arbre)), minimum(minimum)
{
}

void ExtremeArbre::executer()
{
    if (arbre.noeuds.empty())
        return;

    ajouter(TypeEtape::Initial, arbre, {}, minimum ? "anim.min.debut" : "anim.max.debut");

    Surbrillance surbrillance;
    int indice = 0;

    while (true)
    {
        const NoeudVue& noeud = arbre.noeuds[indice];
        const int suivant = minimum ? noeud.gauche : noeud.droite;

        surbrillance.elements[noeud.valeur] = EtatVisuel::Compare;

        if (suivant < 0)
        {
            surbrillance.elements[noeud.valeur] = EtatVisuel::Trouve;
            ajouter(TypeEtape::Terminer, arbre, surbrillance, minimum ? "anim.min.resultat" : "anim.max.resultat",
                    {s(noeud.valeur)}, TypeMessage::Succes, 1.5f);
            return;
        }

        ajouter(TypeEtape::Visiter, arbre, surbrillance, minimum ? "anim.min.gauche" : "anim.max.droite",
                {s(noeud.valeur)}, TypeMessage::Info, 1.f);
        indice = suivant;
    }
}

// ==========================================
// HEIGHT
// ==========================================

HauteurArbre::HauteurArbre(const BinarySearchTree& arbre)
    : arbre(Instantane::depuis(TypeStructure::BinarySearchTree, arbre))
{
}

void HauteurArbre::executer()
{
    if (arbre.noeuds.empty())
        return;

    std::vector<int> meilleur;   // longest path found, as node indices
    std::vector<int> chemin;
    int hauteur = 0;

    std::function<void(int)> descendre = [&](int indice)
    {
        chemin.push_back(indice);

        if (chemin.size() > meilleur.size())
            meilleur = chemin;

        const NoeudVue& noeud = arbre.noeuds[indice];
        if (noeud.gauche >= 0)
            descendre(noeud.gauche);
        if (noeud.droite >= 0)
            descendre(noeud.droite);

        chemin.pop_back();
    };

    descendre(0);
    hauteur = static_cast<int>(meilleur.size()) - 1;

    ajouter(TypeEtape::Initial, arbre, {}, "anim.hauteur.debut");

    Surbrillance surbrillance;

    for (std::size_t k = 0; k < meilleur.size(); k++)
    {
        const int valeur = arbre.noeuds[meilleur[k]].valeur;
        surbrillance.elements[valeur] = EtatVisuel::Actif;
        surbrillance.etiquettes[valeur] = "h=" + s(static_cast<int>(k));

        ajouter(TypeEtape::Visiter, arbre, surbrillance, "anim.hauteur.pas",
                {s(valeur), s(static_cast<int>(k))}, TypeMessage::Info, 0.9f);
    }

    for (auto& [cle, etat] : surbrillance.elements)
        etat = EtatVisuel::Trouve;

    ajouter(TypeEtape::Terminer, arbre, surbrillance, "anim.hauteur.resultat", {s(hauteur)}, TypeMessage::Succes, 1.5f);
}
