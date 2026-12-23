// Runs every traced operation on real data and checks two things:
//  1. it gives the right result, compared with an independent computation;
//  2. the trace is honest: every executed line exists in the displayed
//     listing, every step is explained, and the last picture is the real
//     structure.

#include "dataviz/algorithms/BubbleSort.h"
#include "dataviz/algorithms/GestionnaireAlgorithmes.h"
#include "dataviz/algorithms/OperationsGraphe.h"
#include "dataviz/animation/MoteurAnimation.h"
#include "dataviz/pedagogie/Predicteur.h"
#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/LinkedList.h"
#include "dataviz/structures/Queue.h"
#include "dataviz/structures/Stack.h"

#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>

namespace
{
    int echecs = 0;
    int verifications = 0;
    GestionnaireAlgorithmes gestionnaire;

    // Lines of each listing that ran at least once, over the whole program.
    std::map<std::string, std::set<int>> couverture;
    std::map<std::string, CodeSource> listings;

    void verifier(bool condition, const std::string& description)
    {
        verifications++;

        if (!condition)
        {
            echecs++;
            std::cout << "  [FAIL] " << description << '\n';
        }
    }

    std::vector<int> valeurs(const LinkedList& liste)
    {
        std::vector<int> v;
        for (const NoeudListe* n = liste.getTete(); n; n = n->suivant)
            v.push_back(n->valeur);
        return v;
    }

    // Values of a picture, in reading order.
    std::vector<int> valeurs(const Instantane& i)
    {
        std::vector<int> v;

        if (i.type == TypeStructure::BinarySearchTree)
        {
            for (int cle : i.clesOrdonnees())
                for (const NoeudVue& n : i.noeuds)
                    if (n.cle == cle)
                        v.push_back(n.valeur);
        }
        else if (i.chainee)
        {
            for (int cle : i.clesOrdonnees())
                for (const NoeudListeVue& n : i.chaine)
                    if (n.cle == cle)
                        v.push_back(n.valeur);
        }
        else
        {
            v = i.valeurs;
        }

        return v;
    }

    ResultatAlgorithme lancer(IdAlgorithme id, StructureDonnees& structure, TypeStructure type, int a = 0, int b = 0)
    {
        ResultatAlgorithme r = gestionnaire.executer(id, structure, a, b);

        if (!r.ok)
            return r;

        const std::string nom = r.cleNom + " (" + r.code.getLignes().front().texte + ")";

        for (const std::string& erreur : gestionnaire.getCourant()->getErreursTrace())
            verifier(false, nom + ": " + erreur);

        verifier(!r.etapes.empty(), nom + ": has steps");
        listings[nom] = r.code;

        bool complet = true;
        for (const EtapeAnimation& e : r.etapes)
        {
            const bool explique = e.programme && !e.programme->explication.francais.empty() &&
                                  !e.programme->explication.anglais.empty();
            const bool situe = e.programme && e.programme->ligne >= 0;
            complet = complet && explique && situe && !e.programme->pileAppels.empty();

            // Every {n} must have an argument, in both languages.
            for (const std::string& texte : {e.programme->explication.francais, e.programme->explication.anglais})
            {
                for (std::size_t p = texte.find('{'); p != std::string::npos; p = texte.find('{', p + 1))
                    complet = complet && static_cast<std::size_t>(texte[p + 1] - '0') < e.programme->explication.arguments.size();
            }

            if (situe)
                couverture[nom].insert(e.programme->ligne);
        }
        verifier(complet, nom + ": every step has a line, an explanation and a call stack");

        verifier(valeurs(r.etapes.back().etat) == valeurs(Instantane::depuis(type, structure)),
                 nom + ": the last picture is the real structure");
        return r;
    }

    Array tableau(const std::vector<int>& v)
    {
        Array a;
        for (std::size_t i = 0; i < v.size(); i++)
            a.inserer(static_cast<int>(i), v[i]);
        return a;
    }

    void remplir(LinkedList& liste, const std::vector<int>& v)
    {
        for (int x : v)
            liste.insererFin(x);
    }

    void remplir(BinarySearchTree& arbre, const std::vector<int>& v)
    {
        for (int x : v)
            arbre.inserer(x);
    }

    // Shape of a tree, to compare two of them.
    std::string forme(const NoeudArbre* n)
    {
        return n ? "(" + forme(n->gauche) + std::to_string(n->valeur) + forme(n->droite) + ")" : ".";
    }
}

int main()
{
    std::mt19937 hasard(12345);
    const auto entier = [&](int min, int max) { return std::uniform_int_distribution<int>(min, max)(hasard); };

    std::cout << "== Array ==\n";
    {
        const std::vector<int> base = {10, 20, 30, 40};

        for (int p = 0; p <= 4; p++)
        {
            std::vector<int> attendu = base;
            attendu.insert(attendu.begin() + p, 99);
            Array a = tableau(base);
            lancer(IdAlgorithme::TableauInserer, a, TypeStructure::Array, p, 99);
            verifier(a.getElements() == attendu && a.getTaille() == 5, "array insert");
        }

        for (int p = 0; p < 4; p++)
        {
            std::vector<int> attendu = base;
            attendu.erase(attendu.begin() + p);
            Array a = tableau(base);
            lancer(IdAlgorithme::TableauSupprimer, a, TypeStructure::Array, p);
            verifier(a.getElements() == attendu && a.getTaille() == 3, "array delete");
        }

        Array vide;
        lancer(IdAlgorithme::TableauInserer, vide, TypeStructure::Array, 0, 7);
        verifier(vide.getElements() == std::vector<int>({7}), "insert into an empty array");

        Array a = tableau({4, 8, 15, 16, 23, 42});
        lancer(IdAlgorithme::TableauLire, a, TypeStructure::Array, 2);
        verifier(gestionnaire.getCourant()->getRetour() == 15, "array read");

        for (int v = 0; v < 45; v++)
        {
            const int attendu = a.rechercher(v);
            lancer(IdAlgorithme::RechercheLineaire, a, TypeStructure::Array, v);
            verifier(gestionnaire.getCourant()->getRetour() == attendu, "linear search");
            lancer(IdAlgorithme::RechercheDichotomique, a, TypeStructure::Array, v);
            verifier(gestionnaire.getCourant()->getRetour() == attendu, "binary search");
        }

        Array desordre = tableau({3, 1, 2});
        verifier(gestionnaire.executer(IdAlgorithme::RechercheDichotomique, desordre, 2).erreur.cle == "err.nonTrie",
                 "binary search refuses an unsorted array");
    }

    std::cout << "== Sorting ==\n";
    {
        std::vector<std::vector<int>> cas = {{5, 3, 8, 1, 9, 2, 7}, {1, 2, 3, 4, 5}, {9, 8, 7, 6, 5, 4, 3, 2, 1},
                                             {4, 4, 2, 2, 7, 7, 1}, {42}, {3, 1}, {-5, 0, -9, 12}};
        for (int k = 0; k < 25; k++)
        {
            std::vector<int> v(entier(1, 14));
            for (int& x : v)
                x = entier(1, 30);
            cas.push_back(v);
        }

        for (IdAlgorithme id : {IdAlgorithme::TriBulles, IdAlgorithme::TriSelection, IdAlgorithme::TriInsertion,
                                IdAlgorithme::TriFusion, IdAlgorithme::TriRapide})
        {
            for (const auto& v : cas)
            {
                std::vector<int> attendu = v;
                std::sort(attendu.begin(), attendu.end());
                Array a = tableau(v);
                lancer(id, a, TypeStructure::Array);
                verifier(a.getElements() == attendu, "array is sorted");
            }
        }

        // The traced bubble sort does the same comparisons as BubbleSort.cpp.
        for (const auto& v : cas)
        {
            Array a = tableau(v);
            Array b = tableau(v);
            const auto r = lancer(IdAlgorithme::TriBulles, a, TypeStructure::Array);
            BubbleSort reference;
            reference.trier(b);

            const auto comparaisons = std::count_if(r.etapes.begin(), r.etapes.end(), [](const EtapeAnimation& e)
            {
                return e.programme->condition && e.programme->condition->expression == "elements[j] > elements[j + 1]";
            });
            verifier(comparaisons == static_cast<long>(reference.getEtapes().size()), "same comparisons as BubbleSort");
        }
    }

    {
        // The longest lesson the application allows: 40 elements, worst case.
        std::vector<int> v;
        for (int i = 40; i > 0; i--)
            v.push_back(i);
        Array a = tableau(v);
        const auto debut = std::chrono::steady_clock::now();
        const auto r = lancer(IdAlgorithme::TriBulles, a, TypeStructure::Array);
        const auto duree = std::chrono::duration<double>(std::chrono::steady_clock::now() - debut).count();
        std::cout << r.etapes.size() << " steps traced and checked in " << duree << " s\n";
        verifier(duree < 2.0, "tracing the longest sort stays quick");
    }

    std::cout << "== Linked list ==\n";
    {
        for (int n = 0; n <= 5; n++)
        {
            std::vector<int> base;
            for (int i = 0; i < n; i++)
                base.push_back(10 * (i + 1));

            for (int p = 0; p <= n; p++)
            {
                std::vector<int> attendu = base;
                attendu.insert(attendu.begin() + p, 99);
                LinkedList l;
                remplir(l, base);
                const auto r = lancer(IdAlgorithme::ListeInserer, l, TypeStructure::LinkedList, p, 99);
                verifier(valeurs(l) == attendu && l.getTaille() == n + 1, "list insert");

                // The new node must be seen detached before it is linked.
                const bool detache = std::any_of(r.etapes.begin(), r.etapes.end(), [](const EtapeAnimation& e)
                {
                    const auto& c = e.etat.chaine;
                    const auto nouveau = std::find_if(c.begin(), c.end(), [](const auto& x) { return x.nouveau; });
                    return nouveau != c.end() && e.etat.tete != nouveau->cle &&
                           std::none_of(c.begin(), c.end(), [&](const auto& x) { return x.suivant == nouveau->cle; });
                });
                verifier(detache, "the new list node is shown detached first");
            }

            for (int p = 0; p < n; p++)
            {
                std::vector<int> attendu = base;
                attendu.erase(attendu.begin() + p);
                LinkedList l;
                remplir(l, base);
                lancer(IdAlgorithme::ListeSupprimer, l, TypeStructure::LinkedList, p);
                verifier(valeurs(l) == attendu && l.getTaille() == n - 1, "list delete");
            }

            if (n == 0)
                continue;

            LinkedList l;
            remplir(l, base);
            lancer(IdAlgorithme::ListeMilieu, l, TypeStructure::LinkedList);
            verifier(gestionnaire.getCourant()->getRetour() == base[n / 2], "list middle");
            lancer(IdAlgorithme::RechercheLineaire, l, TypeStructure::LinkedList, base.back());
            verifier(gestionnaire.getCourant()->getRetour() == n - 1, "list search finds the last");
            lancer(IdAlgorithme::RechercheLineaire, l, TypeStructure::LinkedList, 5);
            verifier(gestionnaire.getCourant()->getRetour() == -1, "list search reports a missing value");
            lancer(IdAlgorithme::ListeInverser, l, TypeStructure::LinkedList);
            std::reverse(base.begin(), base.end());
            verifier(valeurs(l) == base, "list reversed");
        }

        LinkedList queue;
        lancer(IdAlgorithme::ListeInsererQueue, queue, TypeStructure::LinkedList, 0, 1);
        lancer(IdAlgorithme::ListeInsererQueue, queue, TypeStructure::LinkedList, 0, 2);
        verifier(valeurs(queue) == std::vector<int>({1, 2}), "list insert at the tail, starting empty");

        LinkedList vide;
        verifier(gestionnaire.executer(IdAlgorithme::ListeMilieu, vide).erreur.cle == "err.structureVide",
                 "empty list is refused");
    }

    std::cout << "== Stack and queue ==\n";
    {
        Stack pile;
        for (int v : {1, 2, 3})
            lancer(IdAlgorithme::PileEmpiler, pile, TypeStructure::Stack, v);
        lancer(IdAlgorithme::PileSommet, pile, TypeStructure::Stack);
        verifier(gestionnaire.getCourant()->getRetour() == 3, "peek");
        for (int i = 0; i < 4; i++)
            lancer(IdAlgorithme::PileDepiler, pile, TypeStructure::Stack);
        verifier(pile.estVide() && gestionnaire.getCourant()->getRetour() == 0, "pop until empty, then report failure");

        Queue file;
        for (int v : {1, 2, 3})
            lancer(IdAlgorithme::FileEnfiler, file, TypeStructure::Queue, v);
        lancer(IdAlgorithme::FilePremier, file, TypeStructure::Queue);
        verifier(gestionnaire.getCourant()->getRetour() == 1, "front");
        lancer(IdAlgorithme::FileDefiler, file, TypeStructure::Queue);
        verifier(file.front() == 2 && file.getTaille() == 2, "dequeue");
        for (int i = 0; i < 3; i++)
            lancer(IdAlgorithme::FileDefiler, file, TypeStructure::Queue);
        verifier(file.estVide() && gestionnaire.getCourant()->getRetour() == 0, "dequeue an empty queue");
    }

    std::cout << "== Binary search tree ==\n";
    {
        // Random insertions and deletions, against BinarySearchTree's own code.
        for (int k = 0; k < 30; k++)
        {
            BinarySearchTree trace;
            BinarySearchTree reference;

            for (int i = 0; i < 14; i++)
            {
                const int v = entier(1, 25);
                const bool attendu = reference.inserer(v);
                lancer(IdAlgorithme::ArbreInserer, trace, TypeStructure::BinarySearchTree, v);
                verifier((gestionnaire.getCourant()->getRetour() != 0) == attendu, "tree insert returns the same");
                verifier(forme(trace.getRacine()) == forme(reference.getRacine()), "tree insert gives the same tree");
            }

            while (!reference.estVide())
            {
                const std::vector<int> v = reference.parcoursInfixe();
                const int cible = v[entier(0, static_cast<int>(v.size()) - 1)];
                reference.supprimer(cible);
                lancer(IdAlgorithme::ArbreSupprimer, trace, TypeStructure::BinarySearchTree, cible);
                verifier(forme(trace.getRacine()) == forme(reference.getRacine()) &&
                             trace.getTaille() == reference.getTaille(),
                         "tree delete gives the same tree");
            }
        }

        BinarySearchTree arbre;
        remplir(arbre, {50, 30, 70, 20, 40, 60, 80});
        const auto parcours = [&](IdAlgorithme id)
        {
            lancer(id, arbre, TypeStructure::BinarySearchTree);
            return gestionnaire.getCourant()->getResultat();
        };
        const auto retour = [&](IdAlgorithme id, int a = 0)
        {
            lancer(id, arbre, TypeStructure::BinarySearchTree, a);
            return gestionnaire.getCourant()->getRetour();
        };

        verifier(parcours(IdAlgorithme::ArbrePrefixe) == std::vector<int>({50, 30, 20, 40, 70, 60, 80}), "preorder");
        verifier(parcours(IdAlgorithme::ArbreInfixe) == std::vector<int>({20, 30, 40, 50, 60, 70, 80}), "inorder");
        verifier(parcours(IdAlgorithme::ArbreSuffixe) == std::vector<int>({20, 40, 30, 60, 80, 70, 50}), "postorder");
        verifier(parcours(IdAlgorithme::ArbreLargeur) == std::vector<int>({50, 30, 70, 20, 40, 60, 80}), "level order");
        verifier(retour(IdAlgorithme::ArbreMinimum) == 20, "minimum");
        verifier(retour(IdAlgorithme::ArbreMaximum) == 80, "maximum");
        verifier(retour(IdAlgorithme::ArbreHauteur) == 2, "height");
        for (int v = 15; v < 85; v++)
            verifier((retour(IdAlgorithme::ArbreRechercher, v) != 0) == arbre.rechercher(v), "tree search");
        verifier(gestionnaire.executer(IdAlgorithme::ArbreSupprimer, arbre, 99).erreur.cle == "err.arbreAbsent",
                 "deleting a missing value is refused");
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

        lancer(IdAlgorithme::GrapheTopologique, g, TypeStructure::Graph);
        verifier(gestionnaire.getCourant()->getRetour() == 1, "topological sort of a DAG");
        g.ajouterArete(4, 1, 1);
        lancer(IdAlgorithme::GrapheTopologique, g, TypeStructure::Graph);
        verifier(gestionnaire.getCourant()->getRetour() == 0, "topological sort detects a cycle");
        verifier(gestionnaire.executer(IdAlgorithme::GrapheBFS, g, 99).erreur.cle == "err.sommetAbsent",
                 "unknown start vertex is refused");

        // Random graphs, against the methods of Graph.
        for (int k = 0; k < 25; k++)
        {
            Graph h;
            const int n = entier(1, 8);
            for (int id = 1; id <= n; id++)
                h.ajouterSommet(id);
            for (int e = 0; e < 2 * n; e++)
                h.ajouterArete(entier(1, n), entier(1, n), entier(0, 12));

            lancer(IdAlgorithme::GrapheBFS, h, TypeStructure::Graph, 1);
            verifier(gestionnaire.getCourant()->getResultat() == h.BFS(1).ordre, "BFS order");
            lancer(IdAlgorithme::GrapheDFS, h, TypeStructure::Graph, 1);
            verifier(gestionnaire.getCourant()->getResultat() == h.DFS(1).ordre, "DFS order");
            lancer(IdAlgorithme::GrapheDijkstra, h, TypeStructure::Graph, 1);
            verifier(dynamic_cast<const GrapheDijkstra*>(gestionnaire.getCourant())->getDistances() ==
                         h.Dijkstra(1).distances,
                     "Dijkstra distances");
        }
    }

    std::cout << "== Moving an element ==\n";
    {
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
                LinkedList l;
                remplir(l, base);
                verifier(l.deplacer(de, vers) && valeurs(l) == attendu && l.getTaille() == 5, "list move");
            }
        }
    }

    std::cout << "== Playback and predictions ==\n";
    {
        BinarySearchTree arbre;
        remplir(arbre, {50, 30, 70});
        const auto r = lancer(IdAlgorithme::ArbreInserer, arbre, TypeStructure::BinarySearchTree, 40);

        // Forwards then backwards must go through exactly the same steps.
        for (bool majeures : {false, true})
        {
            MoteurAnimation moteur;
            moteur.chargerEtapes(r.etapes);
            moteur.setSeulementMajeures(majeures);
            moteur.demarrer();
            std::vector<int> aller = {moteur.getCourante()};
            while (moteur.etapeSuivante() && moteur.estEnCours())
                aller.push_back(moteur.getCourante());
            std::vector<int> retour = {moteur.getCourante()};
            while (moteur.getCourante() > 0)
            {
                moteur.etapePrecedente();
                retour.push_back(moteur.getCourante());
            }
            std::reverse(retour.begin(), retour.end());
            verifier(aller == retour, "Previous retraces Next");
            verifier(majeures ? aller.size() < r.etapes.size() : aller.size() == r.etapes.size(),
                     "operation mode shows fewer steps");
        }

        Predicteur predicteur;
        std::set<TypeQuestion> types;
        int posees = 0;
        for (std::size_t k = 0; k + 1 < r.etapes.size(); k++)
        {
            const auto q = predicteur.proposer(r.etapes[k], r.etapes[k + 1]);
            if (!q)
                continue;

            posees++;
            types.insert(q->type);
            const EtatProgramme& apres = *r.etapes[k + 1].programme;

            if (q->type == TypeQuestion::Condition)
                verifier(q->reponseBool == apres.condition->resultat, "condition answer comes from the run");
            if (q->type == TypeQuestion::LigneSuivante)
                verifier(q->reponseLigne == apres.ligne, "next-line answer comes from the run");
            predicteur.noter(*q, true);
        }
        verifier(posees >= 3 && types.size() >= 2, "several kinds of questions are asked");
        verifier(predicteur.getJustes() == posees, "score");
    }

    std::cout << "== Listings ==\n";
    for (const auto& [nom, code] : listings)
    {
        for (std::size_t i = 0; i < code.getLignes().size(); i++)
        {
            const LigneCode& l = code.getLignes()[i];
            const bool structurel = l.commentaire || l.normalise.empty() || l.normalise == "{" || l.normalise == "}" ||
                                    l.normalise == "else";

            // A displayed line that never runs would be decoration, or a typo.
            verifier(structurel || couverture[nom].count(static_cast<int>(i)), nom + ": line never executed: " + l.texte);
            verifier(l.texte.size() <= 66, nom + ": line too long: " + l.texte);
        }
    }
    std::cout << listings.size() << " listings checked\n";

    std::cout << verifications - echecs << "/" << verifications << " checks passed\n";
    return echecs == 0 ? 0 : 1;
}
