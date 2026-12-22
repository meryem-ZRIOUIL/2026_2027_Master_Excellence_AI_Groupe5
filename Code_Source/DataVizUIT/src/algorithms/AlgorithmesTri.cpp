#include "dataviz/algorithms/AlgorithmesTri.h"

#include "dataviz/algorithms/BubbleSort.h"

#include <algorithm>
#include <string>

namespace
{
    std::string s(int valeur)
    {
        return std::to_string(valeur);
    }
}

// ==========================================
// COMMON
// ==========================================

AlgorithmeTri::AlgorithmeTri(Array& tableau)
    : tableau(tableau), a(tableau.getElements())
{
}

Instantane AlgorithmeTri::etat() const
{
    return Instantane::lineaire(TypeStructure::Array, a);
}

Surbrillance AlgorithmeTri::base() const
{
    Surbrillance surbrillance;

    for (int indice : tries)
        surbrillance.elements[indice] = EtatVisuel::Trouve;

    return surbrillance;
}

void AlgorithmeTri::pas(TypeEtape type, Surbrillance surbrillance, const std::string& cle,
                        std::vector<std::string> arguments, float poids)
{
    ajouter(type, etat(), std::move(surbrillance), cle, std::move(arguments), TypeMessage::Info, poids);
}

void AlgorithmeTri::terminerTri()
{
    tableau.vider();

    for (std::size_t i = 0; i < a.size(); i++)
        tableau.inserer(static_cast<int>(i), a[i]);

    for (std::size_t i = 0; i < a.size(); i++)
        tries.insert(static_cast<int>(i));

    ajouter(TypeEtape::Terminer, etat(), base(), "anim.tri.fini", {}, TypeMessage::Succes);
}

// ==========================================
// SELECTION SORT
// ==========================================

void SelectionSort::executer()
{
    const int n = static_cast<int>(a.size());

    pas(TypeEtape::Initial, base(), "anim.tri.debut", {"@algo.selection"});

    for (int i = 0; i < n - 1; i++)
    {
        int minimum = i;

        for (int j = i + 1; j < n; j++)
        {
            Surbrillance surbrillance = base();
            surbrillance.elements[minimum] = EtatVisuel::Actif;
            surbrillance.etiquettes[minimum] = "min";
            surbrillance.elements[j] = EtatVisuel::Compare;
            surbrillance.etiquettes[j] = "j";
            pas(TypeEtape::Comparer, surbrillance, "anim.selection.comparer", {s(a[j]), s(a[minimum])}, 0.6f);

            if (a[j] < a[minimum])
            {
                minimum = j;

                Surbrillance nouveau = base();
                nouveau.elements[minimum] = EtatVisuel::Actif;
                nouveau.etiquettes[minimum] = "min";
                pas(TypeEtape::Visiter, nouveau, "anim.selection.nouveauMin", {s(a[minimum])}, 0.7f);
            }
        }

        if (minimum != i)
        {
            std::swap(a[i], a[minimum]);

            Surbrillance surbrillance = base();
            surbrillance.elements[i] = EtatVisuel::Actif;
            surbrillance.elements[minimum] = EtatVisuel::Actif;
            pas(TypeEtape::Echanger, surbrillance, "anim.echanger", {s(a[minimum]), s(a[i])}, 1.2f);
        }

        tries.insert(i);
        pas(TypeEtape::Visiter, base(), "anim.tri.place", {s(a[i])}, 0.7f);
    }

    terminerTri();
}

// ==========================================
// INSERTION SORT
// ==========================================

void InsertionSort::executer()
{
    const int n = static_cast<int>(a.size());

    pas(TypeEtape::Initial, base(), "anim.tri.debut", {"@algo.insertion"});

    for (int i = 1; i < n; i++)
    {
        int j = i;

        Surbrillance depart = base();
        depart.elements[i] = EtatVisuel::Actif;
        depart.etiquettes[i] = "cle";
        for (int k = 0; k < i; k++)
            depart.elements[k] = EtatVisuel::Trouve;
        pas(TypeEtape::Visiter, depart, "anim.insertion.cle", {s(a[i])}, 0.8f);

        while (j > 0)
        {
            Surbrillance surbrillance;
            for (int k = 0; k < i; k++)
                surbrillance.elements[k] = EtatVisuel::Trouve;
            surbrillance.elements[j] = EtatVisuel::Actif;
            surbrillance.elements[j - 1] = EtatVisuel::Compare;
            surbrillance.etiquettes[j] = "cle";
            pas(TypeEtape::Comparer, surbrillance, "anim.comparer", {s(a[j - 1]), s(a[j])}, 0.6f);

            if (a[j - 1] <= a[j])
                break;

            std::swap(a[j - 1], a[j]);

            Surbrillance echange;
            for (int k = 0; k < i; k++)
                echange.elements[k] = EtatVisuel::Trouve;
            echange.elements[j - 1] = EtatVisuel::Actif;
            echange.elements[j] = EtatVisuel::Compare;
            echange.etiquettes[j - 1] = "cle";
            pas(TypeEtape::Echanger, echange, "anim.echanger", {s(a[j]), s(a[j - 1])}, 1.f);

            j--;
        }
    }

    terminerTri();
}

// ==========================================
// MERGE SORT
// ==========================================

void MergeSort::executer()
{
    pas(TypeEtape::Initial, base(), "anim.tri.debut", {"@algo.fusion"});

    if (!a.empty())
        trier(0, static_cast<int>(a.size()) - 1);

    terminerTri();
}

void MergeSort::trier(int gauche, int droite)
{
    if (gauche >= droite)
        return;

    const int milieu = (gauche + droite) / 2;

    Surbrillance division;
    for (int i = 0; i < static_cast<int>(a.size()); i++)
        division.elements[i] = (i >= gauche && i <= droite) ? EtatVisuel::Normal : EtatVisuel::Attenue;
    for (int i = gauche; i <= milieu; i++)
        division.elements[i] = EtatVisuel::Actif;
    for (int i = milieu + 1; i <= droite; i++)
        division.elements[i] = EtatVisuel::Compare;
    pas(TypeEtape::Visiter, division, "anim.fusion.diviser", {s(gauche), s(milieu), s(milieu + 1), s(droite)}, 0.8f);

    trier(gauche, milieu);
    trier(milieu + 1, droite);
    fusionner(gauche, milieu, droite);
}

void MergeSort::fusionner(int gauche, int milieu, int droite)
{
    const std::vector<int> partieGauche(a.begin() + gauche, a.begin() + milieu + 1);
    const std::vector<int> partieDroite(a.begin() + milieu + 1, a.begin() + droite + 1);

    std::size_t i = 0;
    std::size_t j = 0;
    int k = gauche;

    auto surbrillanceZone = [&](int ecriture, EtatVisuel etatEcriture)
    {
        Surbrillance surbrillance;
        for (int x = 0; x < static_cast<int>(a.size()); x++)
            surbrillance.elements[x] = (x >= gauche && x <= droite) ? EtatVisuel::Normal : EtatVisuel::Attenue;
        surbrillance.elements[ecriture] = etatEcriture;
        surbrillance.etiquettes[ecriture] = "k";
        return surbrillance;
    };

    auto ecrire = [&](int valeur, const char* cote)
    {
        a[k] = valeur;
        pas(TypeEtape::Echanger, surbrillanceZone(k, EtatVisuel::Actif), "anim.fusion.ecrire",
            {s(valeur), s(k), cote}, 1.f);
        k++;
    };

    while (i < partieGauche.size() && j < partieDroite.size())
    {
        pas(TypeEtape::Comparer, surbrillanceZone(k, EtatVisuel::Compare), "anim.fusion.comparer",
            {s(partieGauche[i]), s(partieDroite[j])}, 0.7f);

        if (partieGauche[i] <= partieDroite[j])
            ecrire(partieGauche[i++], "@mot.gauche");
        else
            ecrire(partieDroite[j++], "@mot.droite");
    }

    while (i < partieGauche.size())
        ecrire(partieGauche[i++], "@mot.gauche");

    while (j < partieDroite.size())
        ecrire(partieDroite[j++], "@mot.droite");
}

// ==========================================
// QUICK SORT
// ==========================================

void QuickSort::executer()
{
    pas(TypeEtape::Initial, base(), "anim.tri.debut", {"@algo.rapide"});

    if (!a.empty())
        trier(0, static_cast<int>(a.size()) - 1);

    terminerTri();
}

void QuickSort::trier(int bas, int haut)
{
    if (bas > haut)
        return;

    if (bas == haut)
    {
        tries.insert(bas);
        pas(TypeEtape::Visiter, base(), "anim.tri.place", {s(a[bas])}, 0.6f);
        return;
    }

    const int pivot = a[haut];
    int i = bas;

    auto marquer = [&](int j)
    {
        Surbrillance surbrillance = base();
        for (int x = 0; x < static_cast<int>(a.size()); x++)
        {
            if (x < bas || x > haut)
            {
                if (!tries.count(x))
                    surbrillance.elements[x] = EtatVisuel::Attenue;
            }
        }
        surbrillance.elements[haut] = EtatVisuel::Actif;
        surbrillance.etiquettes[haut] = "pivot";
        surbrillance.etiquettes[i] = (i == j) ? "i,j" : "i";
        if (j >= 0 && j != i)
        {
            surbrillance.elements[j] = EtatVisuel::Compare;
            surbrillance.etiquettes[j] = "j";
        }
        return surbrillance;
    };

    pas(TypeEtape::Visiter, marquer(-1), "anim.rapide.pivot", {s(pivot)}, 0.8f);

    for (int j = bas; j < haut; j++)
    {
        pas(TypeEtape::Comparer, marquer(j), "anim.rapide.comparer", {s(a[j]), s(pivot)}, 0.6f);

        if (a[j] < pivot)
        {
            if (i != j)
            {
                std::swap(a[i], a[j]);
                Surbrillance echange = marquer(j);
                echange.elements[i] = EtatVisuel::Actif;
                echange.elements[j] = EtatVisuel::Actif;
                pas(TypeEtape::Echanger, echange, "anim.echanger", {s(a[j]), s(a[i])}, 1.1f);
            }

            i++;
        }
    }

    if (i != haut)
    {
        std::swap(a[i], a[haut]);

        Surbrillance echange = base();
        echange.elements[i] = EtatVisuel::Actif;
        echange.elements[haut] = EtatVisuel::Actif;
        pas(TypeEtape::Echanger, echange, "anim.rapide.pivotPlace", {s(pivot), s(i)}, 1.2f);
    }

    tries.insert(i);
    pas(TypeEtape::Visiter, base(), "anim.tri.place", {s(pivot)}, 0.7f);

    trier(bas, i - 1);
    trier(i + 1, haut);
}

// ==========================================
// BUBBLE SORT (team implementation, animated)
// ==========================================

TriBullesAnime::TriBullesAnime(Array& tableau)
    : tableau(tableau)
{
}

void TriBullesAnime::executer()
{
    std::vector<int> avant = tableau.getElements();

    BubbleSort tri;
    tri.trier(tableau);

    ajouter(TypeEtape::Initial, Instantane::lineaire(TypeStructure::Array, avant), {},
            "anim.tri.debut", {"@algo.bulles"});

    for (const EtapeExecution& e : tri.getEtapes())
    {
        Surbrillance comparaison;
        comparaison.elements[e.indice1] = EtatVisuel::Compare;
        comparaison.elements[e.indice2] = EtatVisuel::Compare;
        ajouter(TypeEtape::Comparer, Instantane::lineaire(TypeStructure::Array, avant), comparaison,
                "anim.comparer", {s(e.valeur1), s(e.valeur2)}, TypeMessage::Info, 0.6f);

        if (e.echange)
        {
            Surbrillance echange;
            echange.elements[e.indice1] = EtatVisuel::Actif;
            echange.elements[e.indice2] = EtatVisuel::Actif;
            ajouter(TypeEtape::Echanger, Instantane::lineaire(TypeStructure::Array, e.etatTableau), echange,
                    "anim.echanger", {s(e.valeur1), s(e.valeur2)}, TypeMessage::Info, 1.1f);
        }

        avant = e.etatTableau;
    }

    Surbrillance fin;
    for (int i = 0; i < static_cast<int>(avant.size()); i++)
        fin.elements[i] = EtatVisuel::Trouve;

    ajouter(TypeEtape::Terminer, Instantane::lineaire(TypeStructure::Array, avant), fin,
            "anim.tri.fini", {}, TypeMessage::Succes);
}
