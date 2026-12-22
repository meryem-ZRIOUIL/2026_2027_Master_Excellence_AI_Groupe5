#include "dataviz/algorithms/AlgorithmesRecherche.h"

#include <algorithm>
#include <string>

namespace
{
    std::string s(int valeur)
    {
        return std::to_string(valeur);
    }

    std::vector<int> valeursListe(const LinkedList& liste)
    {
        std::vector<int> valeurs;

        for (const NoeudListe* n = liste.getTete(); n != nullptr; n = n->suivant)
            valeurs.push_back(n->valeur);

        return valeurs;
    }
}

// ==========================================
// LINEAR SEARCH
// ==========================================

RechercheLineaire::RechercheLineaire(const Array& tableau, int cible)
    : valeurs(tableau.getElements()), type(TypeStructure::Array), cible(cible)
{
}

RechercheLineaire::RechercheLineaire(const LinkedList& liste, int cible)
    : valeurs(valeursListe(liste)), type(TypeStructure::LinkedList), cible(cible)
{
}

void RechercheLineaire::executer()
{
    const Instantane etat = Instantane::lineaire(type, valeurs);

    ajouter(TypeEtape::Initial, etat, {}, "anim.recherche.debut", {s(cible), "@algo.lineaire"});

    Surbrillance visites;

    for (int i = 0; i < static_cast<int>(valeurs.size()); i++)
    {
        Surbrillance surbrillance = visites;
        surbrillance.elements[i] = EtatVisuel::Compare;
        ajouter(TypeEtape::Comparer, etat, surbrillance, "anim.recherche.comparer",
                {s(valeurs[i]), s(cible)}, TypeMessage::Info, 0.8f);

        if (valeurs[i] == cible)
        {
            surbrillance.elements[i] = EtatVisuel::Trouve;
            ajouter(TypeEtape::Visiter, etat, surbrillance, "anim.recherche.trouve",
                    {s(cible), s(i)}, TypeMessage::Succes, 1.4f);
            return;
        }

        visites.elements[i] = EtatVisuel::Attenue;
    }

    ajouter(TypeEtape::Terminer, etat, visites, "anim.recherche.absent", {s(cible)}, TypeMessage::Erreur, 1.4f);
}

// ==========================================
// BINARY SEARCH
// ==========================================

RechercheDichotomique::RechercheDichotomique(const Array& tableau, int cible)
    : valeurs(tableau.getElements()), cible(cible)
{
}

void RechercheDichotomique::executer()
{
    if (!std::is_sorted(valeurs.begin(), valeurs.end()))
    {
        cleErreur = "err.nonTrie";
        return;
    }

    const Instantane etat = Instantane::lineaire(TypeStructure::Array, valeurs);
    const int n = static_cast<int>(valeurs.size());

    ajouter(TypeEtape::Initial, etat, {}, "anim.recherche.debut", {s(cible), "@algo.dichotomique"});

    int bas = 0;
    int haut = n - 1;

    auto zone = [&]()
    {
        Surbrillance surbrillance;
        for (int i = 0; i < n; i++)
        {
            if (i < bas || i > haut)
                surbrillance.elements[i] = EtatVisuel::Attenue;
        }
        return surbrillance;
    };

    while (bas <= haut)
    {
        const int milieu = bas + (haut - bas) / 2;

        Surbrillance surbrillance = zone();
        surbrillance.elements[milieu] = EtatVisuel::Compare;
        surbrillance.etiquettes[bas] = "bas";
        surbrillance.etiquettes[haut] = "haut";
        surbrillance.etiquettes[milieu] = "milieu";
        if (bas == haut)
            surbrillance.etiquettes[milieu] = "bas=haut";
        ajouter(TypeEtape::Comparer, etat, surbrillance, "anim.dicho.comparer",
                {s(valeurs[milieu]), s(cible), s(milieu)}, TypeMessage::Info, 1.f);

        if (valeurs[milieu] == cible)
        {
            surbrillance.elements[milieu] = EtatVisuel::Trouve;
            ajouter(TypeEtape::Visiter, etat, surbrillance, "anim.recherche.trouve",
                    {s(cible), s(milieu)}, TypeMessage::Succes, 1.4f);
            return;
        }

        if (valeurs[milieu] < cible)
        {
            bas = milieu + 1;
            ajouter(TypeEtape::Visiter, etat, zone(), "anim.dicho.droite", {s(valeurs[milieu]), s(cible)}, TypeMessage::Info, 0.8f);
        }
        else
        {
            haut = milieu - 1;
            ajouter(TypeEtape::Visiter, etat, zone(), "anim.dicho.gauche", {s(valeurs[milieu]), s(cible)}, TypeMessage::Info, 0.8f);
        }
    }

    Surbrillance toutAttenue;
    for (int i = 0; i < n; i++)
        toutAttenue.elements[i] = EtatVisuel::Attenue;

    ajouter(TypeEtape::Terminer, etat, toutAttenue, "anim.recherche.absent", {s(cible)}, TypeMessage::Erreur, 1.4f);
}

// ==========================================
// LINKED LIST: MIDDLE
// ==========================================

MilieuListe::MilieuListe(const LinkedList& liste)
    : valeurs(valeursListe(liste))
{
}

void MilieuListe::executer()
{
    const Instantane etat = Instantane::lineaire(TypeStructure::LinkedList, valeurs);
    const int n = static_cast<int>(valeurs.size());

    ajouter(TypeEtape::Initial, etat, {}, "anim.milieu.debut");

    int lent = 0;
    int rapide = 0;

    auto marquer = [&]()
    {
        Surbrillance surbrillance;
        surbrillance.elements[lent] = EtatVisuel::Actif;
        surbrillance.etiquettes[lent] = "lent";
        surbrillance.elements[rapide] = EtatVisuel::Compare;
        surbrillance.etiquettes[rapide] = (rapide == lent) ? "lent,rapide" : "rapide";
        return surbrillance;
    };

    ajouter(TypeEtape::Visiter, etat, marquer(), "anim.milieu.init", {}, TypeMessage::Info, 1.f);

    while (rapide + 2 < n)
    {
        lent++;
        rapide += 2;
        ajouter(TypeEtape::Visiter, etat, marquer(), "anim.milieu.avance", {s(lent), s(rapide)}, TypeMessage::Info, 1.f);
    }

    Surbrillance fin;
    fin.elements[lent] = EtatVisuel::Trouve;
    fin.etiquettes[lent] = "milieu";
    ajouter(TypeEtape::Terminer, etat, fin, "anim.milieu.resultat", {s(valeurs[lent]), s(lent)}, TypeMessage::Succes, 1.4f);
}

// ==========================================
// LINKED LIST: REVERSE
// ==========================================

InverserListe::InverserListe(LinkedList& liste)
    : liste(liste)
{
}

void InverserListe::executer()
{
    std::vector<int> valeurs = valeursListe(liste);
    const int n = static_cast<int>(valeurs.size());

    ajouter(TypeEtape::Initial, Instantane::lineaire(TypeStructure::LinkedList, valeurs), {}, "anim.inverser.debut");

    // After step k the first k+1 nodes already point backwards: they are
    // shown reversed in front of the part that has not been processed yet.
    for (int k = 0; k < n; k++)
    {
        std::vector<int> affiche(valeurs.begin(), valeurs.begin() + k + 1);
        std::reverse(affiche.begin(), affiche.end());
        affiche.insert(affiche.end(), valeurs.begin() + k + 1, valeurs.end());

        Surbrillance surbrillance;
        for (int i = 0; i <= k; i++)
            surbrillance.elements[i] = EtatVisuel::Trouve;
        surbrillance.elements[0] = EtatVisuel::Actif;
        surbrillance.etiquettes[0] = "courant";

        ajouter(TypeEtape::Echanger, Instantane::lineaire(TypeStructure::LinkedList, affiche), surbrillance,
                "anim.inverser.pas", {s(valeurs[k])}, TypeMessage::Info, 1.f);
    }

    liste.inverser();

    Surbrillance fin;
    for (int i = 0; i < n; i++)
        fin.elements[i] = EtatVisuel::Trouve;

    std::reverse(valeurs.begin(), valeurs.end());
    ajouter(TypeEtape::Terminer, Instantane::lineaire(TypeStructure::LinkedList, valeurs), fin,
            "anim.inverser.fini", {}, TypeMessage::Succes, 1.4f);
}
