// Checks that every animated algorithm gives the right result and records
// a sensible sequence of steps. Build target: test_algorithmes.

#include "dataviz/algorithms/GestionnaireAlgorithmes.h"
#include "dataviz/animation/Scenarios.h"
#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/LinkedList.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace
{
    int echecs = 0;
    int verifications = 0;

    void verifier(bool condition, const std::string& description)
    {
        verifications++;

        if (!condition)
        {
            echecs++;
            std::cout << "  [FAIL] " << description << '\n';
        }
    }

    Array tableau(const std::vector<int>& valeurs)
    {
        Array a;
        for (std::size_t i = 0; i < valeurs.size(); i++)
            a.inserer(static_cast<int>(i), valeurs[i]);
        return a;
    }

    // `conserveValeurs`: false for merge sort, which overwrites slots while merging.
    void testerTri(IdAlgorithme id, const std::string& nom, bool conserveValeurs = true)
    {
        const std::vector<std::vector<int>> cas = {
            {5, 3, 8, 1, 9, 2, 7},
            {1, 2, 3, 4, 5},
            {9, 8, 7, 6, 5, 4, 3, 2, 1},
            {4, 4, 2, 2, 7, 7, 1},
            {42},
            {3, 1},
        };

        GestionnaireAlgorithmes gestionnaire;

        for (const auto& valeurs : cas)
        {
            Array a = tableau(valeurs);
            ResultatAlgorithme r = gestionnaire.executer(id, a, 0);

            std::vector<int> attendu = valeurs;
            std::sort(attendu.begin(), attendu.end());

            verifier(r.ok, nom + ": runs");
            verifier(a.getElements() == attendu, nom + ": array is sorted");
            verifier(!r.etapes.empty(), nom + ": has steps");

            if (!r.etapes.empty())
            {
                verifier(r.etapes.back().etat.valeurs == attendu, nom + ": last step shows the sorted array");

                // Every step must show the same multiset of values (nothing lost or invented).
                bool coherent = true;
                for (const auto& etape : r.etapes)
                {
                    std::vector<int> v = etape.etat.valeurs;
                    std::sort(v.begin(), v.end());
                    if (v != attendu)
                        coherent = false;
                }

                if (conserveValeurs)
                    verifier(coherent, nom + ": every step keeps the same values");
            }
        }
    }
}

int main()
{
    std::cout << "== Sorting ==\n";
    testerTri(IdAlgorithme::TriBulles, "bubble");
    testerTri(IdAlgorithme::TriSelection, "selection");
    testerTri(IdAlgorithme::TriInsertion, "insertion");
    testerTri(IdAlgorithme::TriFusion, "merge", false);
    testerTri(IdAlgorithme::TriRapide, "quick");

    GestionnaireAlgorithmes gestionnaire;

    std::cout << "== Searching ==\n";
    {
        Array a = tableau({4, 8, 15, 16, 23, 42});

        auto r = gestionnaire.executer(IdAlgorithme::RechercheLineaire, a, 16);
        verifier(r.ok && r.etapes.back().message.cle == "anim.recherche.trouve", "linear search finds 16");

        r = gestionnaire.executer(IdAlgorithme::RechercheLineaire, a, 99);
        verifier(r.ok && r.etapes.back().message.cle == "anim.recherche.absent", "linear search reports a missing value");

        r = gestionnaire.executer(IdAlgorithme::RechercheDichotomique, a, 23);
        verifier(r.ok && r.etapes.back().message.cle == "anim.recherche.trouve", "binary search finds 23");

        r = gestionnaire.executer(IdAlgorithme::RechercheDichotomique, a, 5);
        verifier(r.ok && r.etapes.back().message.cle == "anim.recherche.absent", "binary search reports a missing value");

        Array pasTrie = tableau({3, 1, 2});
        r = gestionnaire.executer(IdAlgorithme::RechercheDichotomique, pasTrie, 2);
        verifier(!r.ok && r.erreur.cle == "err.nonTrie", "binary search refuses an unsorted array");

        LinkedList liste;
        for (int v : {7, 9, 11})
            liste.insererFin(v);
        r = gestionnaire.executer(IdAlgorithme::RechercheLineaire, liste, 11);
        verifier(r.ok && r.etapes.back().message.cle == "anim.recherche.trouve", "linear search works on a list");
    }

    std::cout << "== Linked list ==\n";
    {
        LinkedList liste;
        for (int v : {1, 2, 3, 4, 5})
            liste.insererFin(v);

        auto r = gestionnaire.executer(IdAlgorithme::ListeMilieu, liste, 0);
        verifier(r.ok && r.etapes.back().message.arguments[0] == "3", "middle of 1..5 is 3");

        r = gestionnaire.executer(IdAlgorithme::ListeInverser, liste, 0);
        verifier(r.ok, "reverse runs");
        std::vector<int> lu;
        for (const NoeudListe* n = liste.getTete(); n; n = n->suivant)
            lu.push_back(n->valeur);
        verifier(lu == std::vector<int>({5, 4, 3, 2, 1}), "list is reversed");

        LinkedList vide;
        r = gestionnaire.executer(IdAlgorithme::ListeMilieu, vide, 0);
        verifier(!r.ok && r.erreur.cle == "err.structureVide", "empty list is refused");
    }

    std::cout << "== Moving an element ==\n";
    {
        // Every (from, to) pair, against erase + insert on a plain vector.
        const std::vector<int> base = {10, 20, 30, 40, 50};

        for (int de = 0; de < 5; de++)
        {
            for (int vers = 0; vers < 5; vers++)
            {
                std::vector<int> attendu = base;
                attendu.erase(attendu.begin() + de);
                attendu.insert(attendu.begin() + vers, base[de]);

                Array a = tableau(base);
                verifier(a.deplacer(de, vers) && a.getElements() == attendu, "array move");

                LinkedList liste;
                for (int v : base)
                    liste.insererFin(v);
                verifier(liste.deplacer(de, vers), "list move runs");

                std::vector<int> lu;
                for (const NoeudListe* n = liste.getTete(); n; n = n->suivant)
                    lu.push_back(n->valeur);
                verifier(lu == attendu && liste.getTaille() == 5, "list move");
            }
        }

        Array a = tableau(base);
        verifier(!a.deplacer(0, 5) && !a.deplacer(-1, 0) && a.getElements() == base, "array move refuses bad indices");
        LinkedList vide;
        verifier(!vide.deplacer(0, 0), "list move refuses an empty list");
    }

    std::cout << "== Insert / delete animations ==\n";
    {
        const std::vector<int> avant = {1, 2, 3, 4};

        for (int p = 0; p <= 4; p++)
        {
            std::vector<int> attendu = avant;
            attendu.insert(attendu.begin() + p, 9);
            const auto etapes = Scenarios::insererLineaire(TypeStructure::Array, avant, p, 9, false, true, "x", {});
            verifier(etapes.back().etat.valeurs == attendu, "insert animation ends on the right array");

            for (const auto& e : etapes)
            {
                std::vector<int> v = e.etat.valeurs;
                v.erase(std::remove(v.begin(), v.end(), CASE_VIDE), v.end());
                v.erase(std::remove(v.begin(), v.end(), 9), v.end());
                verifier(v == avant, "insert animation never duplicates a value");
            }
        }

        for (int p = 0; p < 4; p++)
        {
            std::vector<int> attendu = avant;
            attendu.erase(attendu.begin() + p);
            const auto etapes = Scenarios::supprimerLineaire(TypeStructure::Array, avant, p, false, true, "x", {});
            verifier(etapes.back().etat.valeurs == attendu, "delete animation ends on the right array");
        }
    }

    std::cout << "== Binary search tree ==\n";
    {
        BinarySearchTree arbre;
        for (int v : {50, 30, 70, 20, 40, 60, 80})
            arbre.inserer(v);

        auto dernier = [&](IdAlgorithme id)
        {
            auto r = gestionnaire.executer(id, arbre, 0);
            return r.ok ? r.etapes.back().message.arguments[0] : std::string("ERREUR");
        };

        verifier(dernier(IdAlgorithme::ArbrePrefixe) == "50 → 30 → 20 → 40 → 70 → 60 → 80", "preorder");
        verifier(dernier(IdAlgorithme::ArbreInfixe) == "20 → 30 → 40 → 50 → 60 → 70 → 80", "inorder is sorted");
        verifier(dernier(IdAlgorithme::ArbreSuffixe) == "20 → 40 → 30 → 60 → 80 → 70 → 50", "postorder");
        verifier(dernier(IdAlgorithme::ArbreLargeur) == "50 → 30 → 70 → 20 → 40 → 60 → 80", "level order");
        verifier(dernier(IdAlgorithme::ArbreMinimum) == "20", "minimum");
        verifier(dernier(IdAlgorithme::ArbreMaximum) == "80", "maximum");
        verifier(dernier(IdAlgorithme::ArbreHauteur) == "2", "height of a perfect 7-node tree is 2");

        BinarySearchTree vide;
        auto r = gestionnaire.executer(IdAlgorithme::ArbreInfixe, vide, 0);
        verifier(!r.ok, "empty tree is refused");
    }

    std::cout << "== Graph ==\n";
    {
        Graph g;
        for (int id : {1, 2, 3, 4, 5})
            g.ajouterSommet(id, 10.f * id, 10.f);

        g.ajouterArete(1, 2, 4);
        g.ajouterArete(1, 3, 1);
        g.ajouterArete(3, 2, 2);
        g.ajouterArete(2, 4, 5);
        g.ajouterArete(3, 4, 8);

        auto r = gestionnaire.executer(IdAlgorithme::GrapheBFS, g, 1);
        verifier(r.ok && r.etapes.back().message.arguments[0] == "1 → 2 → 3 → 4", "BFS order");

        r = gestionnaire.executer(IdAlgorithme::GrapheDFS, g, 1);
        verifier(r.ok && r.etapes.back().message.arguments[0] == "1 → 2 → 4 → 3", "DFS order");

        r = gestionnaire.executer(IdAlgorithme::GrapheDijkstra, g, 1);
        verifier(r.ok, "Dijkstra runs");
        if (r.ok)
        {
            const auto& e = r.etapes.back().surbrillance.etiquettes;
            verifier(e.at(1) == "d=0" && e.at(3) == "d=1" && e.at(2) == "d=3" && e.at(4) == "d=8",
                     "Dijkstra shortest distances (1->3 = 1, 1->3->2 = 3, ... 4 = 8)");
            verifier(e.at(5) == "∞", "vertex 5 is unreachable");
        }

        r = gestionnaire.executer(IdAlgorithme::GrapheBFS, g, 99);
        verifier(!r.ok && r.erreur.cle == "err.sommetAbsent", "unknown start vertex is refused");

        r = gestionnaire.executer(IdAlgorithme::GrapheTopologique, g, 0);
        verifier(r.ok && r.etapes.back().message.cle == "anim.parcours.resultat", "topological sort of a DAG");

        g.ajouterArete(4, 1, 1);
        r = gestionnaire.executer(IdAlgorithme::GrapheTopologique, g, 0);
        verifier(r.ok && r.etapes.back().message.cle == "anim.topo.cycle", "topological sort detects a cycle");
    }

    std::cout << verifications - echecs << "/" << verifications << " checks passed\n";
    return echecs == 0 ? 0 : 1;
}
