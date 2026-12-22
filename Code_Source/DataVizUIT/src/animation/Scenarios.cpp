#include "dataviz/animation/Scenarios.h"

#include <algorithm>

namespace Scenarios
{
    namespace
    {
        std::string s(int valeur)
        {
            return std::to_string(valeur);
        }

        EtapeAnimation etape(TypeEtape type, const Instantane& etat, Surbrillance surbrillance,
                             const std::string& cle, Arguments arguments, TypeMessage typeMessage, float poids)
        {
            EtapeAnimation e;
            e.type = type;
            e.etat = etat;
            e.surbrillance = std::move(surbrillance);
            e.message = {cle, std::move(arguments), typeMessage};
            e.poids = poids;
            return e;
        }
    }

    Etapes unique(TypeEtape type, const Instantane& etat, Surbrillance surbrillance,
                  const std::string& cle, Arguments arguments, TypeMessage typeMessage)
    {
        return {etape(type, etat, std::move(surbrillance), cle, std::move(arguments), typeMessage, 1.4f)};
    }

    // ==========================================
    // LINEAR STRUCTURES
    // ==========================================

    Etapes insererLineaire(TypeStructure type, const std::vector<int>& avant, int position, int valeur,
                           bool parcours, bool decalage, const std::string& cleFinale, Arguments argumentsFinals)
    {
        Etapes etapes;
        const int n = static_cast<int>(avant.size());

        auto instantane = [&](const std::vector<int>& v)
        {
            return Instantane::lineaire(type, v);
        };

        if (parcours)
        {
            for (int k = 0; k < position; k++)
            {
                Surbrillance surbrillance;
                for (int i = 0; i < k; i++)
                    surbrillance.elements[i] = EtatVisuel::Attenue;
                surbrillance.elements[k] = EtatVisuel::Compare;
                etapes.push_back(etape(TypeEtape::Visiter, instantane(avant), surbrillance,
                                       "anim.liste.parcours", {s(k), s(avant[k])}, TypeMessage::Info, 0.7f));
            }
        }

        if (decalage && position < n)
        {
            std::vector<int> v = avant;
            v.push_back(CASE_VIDE);

            etapes.push_back(etape(TypeEtape::Visiter, instantane(v), {}, "anim.decalage.place",
                                   {s(valeur)}, TypeMessage::Info, 0.8f));

            for (int k = n - 1; k >= position; k--)
            {
                v[k + 1] = v[k];
                v[k] = CASE_VIDE;

                Surbrillance surbrillance;
                surbrillance.elements[k + 1] = EtatVisuel::Actif;
                surbrillance.elements[k] = EtatVisuel::Compare;
                etapes.push_back(etape(TypeEtape::Echanger, instantane(v), surbrillance,
                                       "anim.decalage.pas", {s(v[k + 1]), s(k), s(k + 1)}, TypeMessage::Info, 0.7f));
            }

            Surbrillance libre;
            libre.elements[position] = EtatVisuel::Compare;
            etapes.push_back(etape(TypeEtape::Visiter, instantane(v), libre, "anim.decalage.libre",
                                   {s(position)}, TypeMessage::Info, 0.7f));
        }

        std::vector<int> apres(avant.begin(), avant.begin() + position);
        apres.push_back(valeur);
        apres.insert(apres.end(), avant.begin() + position, avant.end());

        Surbrillance finale;
        finale.elements[position] = EtatVisuel::Actif;
        etapes.push_back(etape(TypeEtape::Inserer, instantane(apres), finale, cleFinale,
                               std::move(argumentsFinals), TypeMessage::Succes, 1.4f));

        return etapes;
    }

    Etapes supprimerLineaire(TypeStructure type, const std::vector<int>& avant, int position,
                             bool parcours, bool decalage, const std::string& cleFinale, Arguments argumentsFinals)
    {
        Etapes etapes;
        const int n = static_cast<int>(avant.size());

        auto instantane = [&](const std::vector<int>& v)
        {
            return Instantane::lineaire(type, v);
        };

        if (parcours)
        {
            for (int k = 0; k < position; k++)
            {
                Surbrillance surbrillance;
                for (int i = 0; i < k; i++)
                    surbrillance.elements[i] = EtatVisuel::Attenue;
                surbrillance.elements[k] = EtatVisuel::Compare;
                etapes.push_back(etape(TypeEtape::Visiter, instantane(avant), surbrillance,
                                       "anim.liste.parcours", {s(k), s(avant[k])}, TypeMessage::Info, 0.7f));
            }
        }

        Surbrillance cible;
        cible.elements[position] = EtatVisuel::Supprime;
        etapes.push_back(etape(TypeEtape::Supprimer, instantane(avant), cible, "anim.supprimer.cible",
                               {s(avant[position]), s(position)}, TypeMessage::Info, 1.f));

        if (decalage && position < n - 1)
        {
            std::vector<int> v = avant;
            v[position] = CASE_VIDE;

            Surbrillance vide;
            vide.elements[position] = EtatVisuel::Compare;
            etapes.push_back(etape(TypeEtape::Supprimer, instantane(v), vide, "anim.decalage.libre",
                                   {s(position)}, TypeMessage::Info, 0.7f));

            for (int k = position; k < n - 1; k++)
            {
                v[k] = v[k + 1];
                v[k + 1] = CASE_VIDE;

                Surbrillance surbrillance;
                surbrillance.elements[k] = EtatVisuel::Actif;
                surbrillance.elements[k + 1] = EtatVisuel::Compare;
                etapes.push_back(etape(TypeEtape::Echanger, instantane(v), surbrillance,
                                       "anim.decalage.pas", {s(v[k]), s(k + 1), s(k)}, TypeMessage::Info, 0.7f));
            }
        }

        std::vector<int> apres = avant;
        apres.erase(apres.begin() + position);

        etapes.push_back(etape(TypeEtape::Supprimer, instantane(apres), {}, cleFinale,
                               std::move(argumentsFinals), TypeMessage::Succes, 1.4f));

        return etapes;
    }

    Etapes rechercherLineaire(TypeStructure type, const std::vector<int>& valeurs, int cible)
    {
        Etapes etapes;
        const Instantane etat = Instantane::lineaire(type, valeurs);
        Surbrillance vus;

        for (int i = 0; i < static_cast<int>(valeurs.size()); i++)
        {
            Surbrillance surbrillance = vus;
            surbrillance.elements[i] = EtatVisuel::Compare;
            etapes.push_back(etape(TypeEtape::Comparer, etat, surbrillance, "anim.recherche.comparer",
                                   {s(valeurs[i]), s(cible)}, TypeMessage::Info, 0.8f));

            if (valeurs[i] == cible)
            {
                surbrillance.elements[i] = EtatVisuel::Trouve;
                etapes.push_back(etape(TypeEtape::Visiter, etat, surbrillance, "anim.recherche.trouve",
                                       {s(cible), s(i)}, TypeMessage::Succes, 1.4f));
                return etapes;
            }

            vus.elements[i] = EtatVisuel::Attenue;
        }

        etapes.push_back(etape(TypeEtape::Terminer, etat, vus, "anim.recherche.absent",
                               {s(cible)}, TypeMessage::Erreur, 1.4f));
        return etapes;
    }

    // ==========================================
    // BINARY SEARCH TREE
    // ==========================================

    namespace
    {
        // Walks from the root towards `valeur`, adding one "compare" step per node.
        // Returns the index of the node holding `valeur`, or -1 when the walk ends on a missing child.
        int descendre(const Instantane& arbre, int valeur, Surbrillance& chemin, Etapes& etapes,
                      bool pourInsertion)
        {
            int indice = arbre.noeuds.empty() ? -1 : 0;

            while (indice >= 0)
            {
                const NoeudVue& noeud = arbre.noeuds[indice];

                Surbrillance surbrillance = chemin;
                surbrillance.elements[noeud.valeur] = EtatVisuel::Actif;

                if (valeur == noeud.valeur)
                {
                    etapes.push_back(etape(TypeEtape::Comparer, arbre, surbrillance, "anim.arbre.egal",
                                           {s(valeur), s(noeud.valeur)}, TypeMessage::Info, 0.9f));
                    chemin.elements[noeud.valeur] = EtatVisuel::Compare;
                    return indice;
                }

                const bool gauche = valeur < noeud.valeur;
                etapes.push_back(etape(TypeEtape::Comparer, arbre, surbrillance,
                                       gauche ? "anim.arbre.gauche" : "anim.arbre.droite",
                                       {s(valeur), s(noeud.valeur)}, TypeMessage::Info, 0.9f));

                chemin.elements[noeud.valeur] = EtatVisuel::Compare;
                indice = gauche ? noeud.gauche : noeud.droite;
            }

            (void)pourInsertion;
            return -1;
        }
    }

    Etapes arbreInserer(const Instantane& avant, const Instantane& apres, int valeur)
    {
        Etapes etapes;
        Surbrillance chemin;

        descendre(avant, valeur, chemin, etapes, true);

        Surbrillance finale = chemin;
        finale.elements[valeur] = EtatVisuel::Actif;

        const int profondeur = static_cast<int>(chemin.elements.size());
        etapes.push_back(etape(TypeEtape::Inserer, apres, finale,
                               avant.noeuds.empty() ? "anim.arbre.racine" : "msg.arbreInsere",
                               avant.noeuds.empty() ? Arguments{s(valeur)} : Arguments{s(valeur), s(profondeur)},
                               TypeMessage::Succes, 1.5f));

        return etapes;
    }

    Etapes arbreRechercher(const Instantane& arbre, int valeur)
    {
        Etapes etapes;
        Surbrillance chemin;

        const int indice = descendre(arbre, valeur, chemin, etapes, false);
        const int comparaisons = static_cast<int>(chemin.elements.size());

        if (indice >= 0)
        {
            chemin.elements[valeur] = EtatVisuel::Trouve;
            etapes.push_back(etape(TypeEtape::Visiter, arbre, chemin, "msg.arbreTrouve",
                                   {s(valeur), s(comparaisons)}, TypeMessage::Succes, 1.5f));
        }
        else
        {
            etapes.push_back(etape(TypeEtape::Terminer, arbre, chemin, "msg.introuvable",
                                   {s(valeur), s(comparaisons)}, TypeMessage::Erreur, 1.5f));
        }

        return etapes;
    }

    Etapes arbreSupprimer(const Instantane& avant, const Instantane& apres, int valeur)
    {
        Etapes etapes;
        Surbrillance chemin;

        const int indice = descendre(avant, valeur, chemin, etapes, false);

        if (indice < 0)
            return etapes;

        const NoeudVue& noeud = avant.noeuds[indice];

        Surbrillance cible = chemin;
        cible.elements[valeur] = EtatVisuel::Supprime;

        const char* cas = "anim.arbre.feuille";
        if (noeud.gauche >= 0 && noeud.droite >= 0)
            cas = "anim.arbre.deuxEnfants";
        else if (noeud.gauche >= 0 || noeud.droite >= 0)
            cas = "anim.arbre.unEnfant";

        etapes.push_back(etape(TypeEtape::Supprimer, avant, cible, cas, {s(valeur)}, TypeMessage::Info, 1.2f));

        if (noeud.gauche >= 0 && noeud.droite >= 0)
        {
            int successeur = noeud.droite;
            Surbrillance marche = cible;

            while (true)
            {
                marche.elements[avant.noeuds[successeur].valeur] = EtatVisuel::Compare;
                const int suivant = avant.noeuds[successeur].gauche;

                if (suivant < 0)
                    break;

                successeur = suivant;
            }

            etapes.push_back(etape(TypeEtape::Visiter, avant, marche, "anim.arbre.successeur",
                                   {s(avant.noeuds[successeur].valeur), s(valeur)}, TypeMessage::Info, 1.2f));
        }

        etapes.push_back(etape(TypeEtape::Supprimer, apres, {}, "msg.arbreSupprime", {s(valeur)},
                               TypeMessage::Succes, 1.5f));

        return etapes;
    }
}
