#include "dataviz/algorithms/OperationsArbre.h"

#include "dataviz/pedagogie/AccesInterne.h"
#include "dataviz/pedagogie/Traceur.h"

#include <algorithm>
#include <functional>
#include <queue>
#include <set>

OperationArbre::OperationArbre(BinarySearchTree& arbre, int a)
    : arbre(arbre), a(a)
{
}

void OperationArbre::preparer(Traceur& t)
{
    std::function<void(const NoeudArbre*)> enregistrer = [&](const NoeudArbre* noeud)
    {
        if (noeud == nullptr)
            return;

        t.enregistrer(noeud, noeud->valeur);
        enregistrer(noeud->gauche);
        enregistrer(noeud->droite);
    };

    enregistrer(arbre.getRacine());
}

// Every node still allocated is in the picture, linked to the tree or not.
// Links to freed nodes are never followed.
Instantane OperationArbre::capturer(const Traceur& t)
{
    Instantane instantane;
    instantane.type = TypeStructure::BinarySearchTree;

    std::map<const void*, int> indices;

    for (const void* p : t.getNoeuds())
    {
        const auto* noeud = static_cast<const NoeudArbre*>(p);
        indices[noeud] = static_cast<int>(instantane.noeuds.size());
        instantane.noeuds.push_back({noeud->valeur, -1, -1, *t.cleConnue(noeud)});
    }

    auto indiceDe = [&](const NoeudArbre* noeud)
    {
        auto it = indices.find(noeud);
        return noeud == nullptr || it == indices.end() ? -1 : it->second;
    };

    for (const auto& [p, indice] : indices)
    {
        const auto* noeud = static_cast<const NoeudArbre*>(p);
        instantane.noeuds[indice].gauche = indiceDe(noeud->gauche);
        instantane.noeuds[indice].droite = indiceDe(noeud->droite);
    }

    instantane.racine = indiceDe(arbre.getRacine());

    std::set<int> relies;
    std::function<void(int, int)> descendre = [&](int indice, int profondeur)
    {
        if (indice < 0 || !relies.insert(indice).second)
            return;

        profondeurs[instantane.noeuds[indice].cle] = profondeur;
        descendre(instantane.noeuds[indice].gauche, profondeur + 1);
        descendre(instantane.noeuds[indice].droite, profondeur + 1);
    };

    descendre(instantane.racine, 0);

    for (std::size_t i = 0; i < instantane.noeuds.size(); i++)
    {
        if (!relies.count(static_cast<int>(i)))
        {
            auto it = profondeurs.find(instantane.noeuds[i].cle);
            instantane.noeuds[i].profondeur = it == profondeurs.end() ? 0 : it->second;
        }
    }

    return instantane;
}

// ==========================================
// INSERT
// ==========================================

const char* ArbreInserer::source() const
{
    return R"(
bool inserer(int valeur)
{
    // Chercher la place libre|Look for the free place
    NoeudArbre* parent = nullptr;
    NoeudArbre* courant = racine;

    while (courant != nullptr)
    {
        if (valeur == courant->valeur)
            return false;

        parent = courant;

        if (valeur < courant->valeur)
            courant = courant->gauche;
        else
            courant = courant->droite;
    }

    // Créer le nœud et le relier|Create the node and link it
    NoeudArbre* nouveau = new NoeudArbre(valeur);

    if (parent == nullptr)
        racine = nouveau;
    else if (valeur < parent->valeur)
        parent->gauche = nouveau;
    else
        parent->droite = nouveau;

    taille++;
    return true;
}
)";
}

void ArbreInserer::derouler(Traceur& t)
{
    NoeudArbre*& racine = AccesInterne::racine(arbre);
    int& taille = AccesInterne::taille(arbre);
    int valeur = a;

    Traceur::Cadre cadre(t, "inserer(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);
    OBSERVER(Valeur, taille);

    t.pas("bool inserer(int valeur)",
          E("On veut ajouter {0}. Sa place est imposée par la règle : plus petit à gauche, plus grand à droite.",
            "We want to add {0}. The rule decides its place: smaller on the left, larger on the right.",
            {t.s(valeur)}));

    auto executer = [&]() -> bool
    {
        DECL(Noeud, E("parent retiendra le dernier nœud visité : c'est à lui qu'on accrochera le nouveau.",
                      "parent will remember the last node visited: the new one will be attached to it."),
             NoeudArbre*, parent, nullptr);
        DECL(Noeud, courant ? E("On part de la racine, {0}.", "We start at the root, {0}.", {t.s(courant->valeur)})
                            : E("L'arbre est vide : courant vaut nullptr.", "The tree is empty: courant is nullptr."),
             NoeudArbre*, courant, racine);

        while (SI(E("Il y a un nœud ici : la place est occupée.", "There is a node here: the place is taken."),
                  E("courant vaut nullptr : la place est libre.", "courant is nullptr: the place is free."),
                  courant, !=, nullptr))
        {
            if (SI(E("{0} est déjà dans l'arbre.", "{0} is already in the tree.", {t.s(valeur)}),
                   E("{0} n'est pas {1} : on continue à descendre.", "{0} is not {1}: we keep going down.",
                     {t.s(courant->valeur), t.s(valeur)}),
                   valeur, ==, courant->valeur))
            {
                issue = TypeMessage::Erreur;
                t.marquer(courant->valeur, EtatVisuel::Trouve);
                SORTIR(E("Cet arbre refuse les doublons : on s'arrête sans rien modifier.",
                         "This tree refuses duplicates: we stop without changing anything."),
                       return false;);
            }

            INSTR(E("On retient {0} avant de descendre : aucun lien ne permet de remonter.",
                    "We remember {0} before going down: no link leads back up.", {t.s(parent->valeur)}),
                  parent = courant;);

            if (SI(E("{0} est plus petit que {1} : il doit aller à gauche.", "{0} is smaller than {1}: it must go left.",
                     {t.s(valeur), t.s(courant->valeur)}),
                   E("{0} est plus grand que {1} : il doit aller à droite.",
                     "{0} is larger than {1}: it must go right.", {t.s(valeur), t.s(courant->valeur)}),
                   valeur, <, courant->valeur))
            {
                INSTR(courant ? E("courant descend sur {0}. Seul le pointeur bouge : l'arbre ne change pas.",
                                  "courant goes down to {0}. Only the pointer moves: the tree does not change.",
                                  {t.s(courant->valeur)})
                              : E("Il n'y a rien à gauche de {0}.", "There is nothing to the left of {0}.",
                                  {t.s(parent->valeur)}),
                      courant = courant->gauche;);
            }
            else
            {
                INSTR(courant ? E("courant descend sur {0}. Seul le pointeur bouge : l'arbre ne change pas.",
                                  "courant goes down to {0}. Only the pointer moves: the tree does not change.",
                                  {t.s(courant->valeur)})
                              : E("Il n'y a rien à droite de {0}.", "There is nothing to the right of {0}.",
                                  {t.s(parent->valeur)}),
                      courant = courant->droite;);
            }
        }

        DECL(Noeud, E("Le nœud {0} existe en mémoire, mais rien ne le relie à l'arbre.",
                      "Node {0} exists in memory, but nothing links it to the tree.", {t.s(valeur)}),
             NoeudArbre*, nouveau, new NoeudArbre(valeur));

        if (SI(E("Il n'y a pas de parent : l'arbre était vide.", "There is no parent: the tree was empty."),
               E("Le parent est {0}. Reste à savoir de quel côté accrocher.",
                 "The parent is {0}. We still need to know on which side to attach.", {t.s(parent->valeur)}),
               parent, ==, nullptr))
        {
            INSTR(E("{0} devient la racine.", "{0} becomes the root.", {t.s(valeur)}), racine = nouveau;);
        }
        else if (SI(E("{0} est plus petit que son parent : à gauche.", "{0} is smaller than its parent: left side.",
                      {t.s(valeur)}),
                    E("{0} est plus grand que son parent : à droite.", "{0} is larger than its parent: right side.",
                      {t.s(valeur)}),
                    valeur, <, parent->valeur))
        {
            INSTR(E("Le lien est créé. C'est la seule ligne qui modifie l'arbre.",
                    "The link is created. This is the only line that changes the tree."),
                  parent->gauche = nouveau;);
        }
        else
        {
            INSTR(E("Le lien est créé. C'est la seule ligne qui modifie l'arbre.",
                    "The link is created. This is the only line that changes the tree."),
                  parent->droite = nouveau;);
        }

        INSTR(E("L'arbre contient {0} nœud(s).", "The tree holds {0} node(s).", {t.s(taille)}), taille++;);
        SORTIR(E("{0} a été inséré.", "{0} has been inserted.", {t.s(valeur)}), return true;);
    };

    retour = executer();
}

// ==========================================
// SEARCH
// ==========================================

const char* ArbreRechercher::source() const
{
    return R"(
bool rechercher(int valeur)
{
    NoeudArbre* courant = racine;

    while (courant != nullptr)
    {
        if (valeur == courant->valeur)
            return true;

        if (valeur < courant->valeur)
            courant = courant->gauche;
        else
            courant = courant->droite;
    }

    return false;
}
)";
}

void ArbreRechercher::derouler(Traceur& t)
{
    NoeudArbre*& racine = AccesInterne::racine(arbre);
    int valeur = a;

    Traceur::Cadre cadre(t, "rechercher(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);

    t.pas("bool rechercher(int valeur)",
          E("On cherche {0}. À chaque nœud, une comparaison élimine tout un sous-arbre.",
            "We look for {0}. At each node, one comparison rules out a whole subtree.", {t.s(valeur)}));

    auto executer = [&]() -> bool
    {
        DECL(Noeud, E("On part de la racine.", "We start at the root."), NoeudArbre*, courant, racine);

        while (SI(E("Il y a un nœud à examiner.", "There is a node to examine."),
                  E("On est sorti de l'arbre.", "We have left the tree."), courant, !=, nullptr))
        {
            if (SI(E("C'est la valeur cherchée.", "This is the value we want."),
                   E("Ce n'est pas {0}.", "This is not {0}.", {t.s(valeur)}), valeur, ==, courant->valeur))
            {
                t.marquer(*t.cleConnue(courant), EtatVisuel::Trouve);
                SORTIR(E("{0} est dans l'arbre. On s'arrête.", "{0} is in the tree. We stop.", {t.s(valeur)}),
                       return true;);
            }

            if (SI(E("Si {0} existe, il est à gauche : tout ce qui est à droite est plus grand que {1}.",
                     "If {0} exists, it is on the left: everything on the right is larger than {1}.",
                     {t.s(valeur), t.s(courant->valeur)}),
                   E("Si {0} existe, il est à droite : tout ce qui est à gauche est plus petit que {1}.",
                     "If {0} exists, it is on the right: everything on the left is smaller than {1}.",
                     {t.s(valeur), t.s(courant->valeur)}),
                   valeur, <, courant->valeur))
            {
                INSTR(courant ? E("On descend sur {0}.", "We go down to {0}.", {t.s(courant->valeur)})
                              : E("Il n'y a rien de ce côté.", "There is nothing on that side."),
                      courant = courant->gauche;);
            }
            else
            {
                INSTR(courant ? E("On descend sur {0}.", "We go down to {0}.", {t.s(courant->valeur)})
                              : E("Il n'y a rien de ce côté.", "There is nothing on that side."),
                      courant = courant->droite;);
            }
        }

        issue = TypeMessage::Erreur;
        SORTIR(E("{0} aurait dû se trouver ici : il n'est pas dans l'arbre.",
                 "{0} should have been here: it is not in the tree.", {t.s(valeur)}),
               return false;);
    };

    retour = executer();
}

// ==========================================
// DELETE (recursive, like BinarySearchTree)
// ==========================================

const char* ArbreSupprimer::source() const
{
    return R"(
void supprimer(int valeur)
{
    racine = retirer(racine, valeur);
    taille--;
}

// Renvoie la nouvelle racine du sous-arbre|Returns the new subtree root
NoeudArbre* retirer(NoeudArbre* noeud, int valeur)
{
    if (valeur < noeud->valeur)
        noeud->gauche = retirer(noeud->gauche, valeur);
    else if (valeur > noeud->valeur)
        noeud->droite = retirer(noeud->droite, valeur);
    else if (noeud->gauche == nullptr)
    {
        NoeudArbre* enfant = noeud->droite;
        delete noeud;
        return enfant;
    }
    else if (noeud->droite == nullptr)
    {
        NoeudArbre* enfant = noeud->gauche;
        delete noeud;
        return enfant;
    }
    else
    {
        // Deux enfants : prendre le successeur|Two children
        NoeudArbre* succ = minimum(noeud->droite);
        noeud->valeur = succ->valeur;
        noeud->droite = retirer(noeud->droite, succ->valeur);
    }

    return noeud;
}
)";
}

void ArbreSupprimer::derouler(Traceur& t)
{
    NoeudArbre*& racine = AccesInterne::racine(arbre);
    int& taille = AccesInterne::taille(arbre);
    int valeur = a;

    Traceur::Cadre cadre(t, "supprimer(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);
    OBSERVER(Valeur, taille);

    auto retirer = [&](NoeudArbre* n, int v) { return this->retirer(t, n, v); };

    t.pas("void supprimer(int valeur)",
          E("On veut retirer {0} en gardant la règle : plus petit à gauche, plus grand à droite.",
            "We want to remove {0} while keeping the rule: smaller on the left, larger on the right.",
            {t.s(valeur)}));
    APPEL(E("On confie le travail à une fonction récursive, qui renverra la racine de l'arbre modifié.",
            "A recursive function does the work. It will return the root of the modified tree."),
          racine ? E("La racine de l'arbre est {0}.", "The root of the tree is {0}.", {t.s(racine->valeur)})
                 : E("L'arbre est maintenant vide.", "The tree is now empty."),
          racine = retirer(racine, valeur););
    INSTR(E("Il reste {0} nœud(s).", "{0} node(s) left.", {t.s(taille)}), taille--;);
}

NoeudArbre* ArbreSupprimer::retirer(Traceur& t, NoeudArbre* noeud, int valeur)
{
    Traceur::Cadre cadre(t, "retirer(" + t.s(noeud) + ", " + t.s(valeur) + ")");
    OBSERVER(Noeud, noeud);
    OBSERVER(Valeur, valeur);

    auto retirer = [&](NoeudArbre* n, int v) { return this->retirer(t, n, v); };
    auto minimum = [](NoeudArbre* n)
    {
        while (n->gauche != nullptr)
            n = n->gauche;
        return n;
    };

    t.pas("NoeudArbre* retirer(NoeudArbre* noeud, int valeur)",
          E("Cet appel s'occupe du sous-arbre de racine {0}.", "This call deals with the subtree rooted at {0}.",
            {t.s(noeud->valeur)}));

    if (SI(E("{0} est plus petit que {1} : il est à gauche.", "{0} is smaller than {1}: it is on the left.",
             {t.s(valeur), t.s(noeud->valeur)}),
           E("{0} n'est pas plus petit que {1}.", "{0} is not smaller than {1}.", {t.s(valeur), t.s(noeud->valeur)}),
           valeur, <, noeud->valeur))
    {
        APPEL(E("On recommence sur le sous-arbre gauche. Cet appel attend le résultat.",
                "We start again on the left subtree. This call waits for the result."),
              E("Le lien gauche de {0} reçoit ce que l'appel a renvoyé.",
                "The left link of {0} receives what the call returned.", {t.s(noeud->valeur)}),
              noeud->gauche = retirer(noeud->gauche, valeur););
    }
    else if (SI(E("{0} est plus grand que {1} : il est à droite.", "{0} is larger than {1}: it is on the right.",
                  {t.s(valeur), t.s(noeud->valeur)}),
                E("Ni plus petit, ni plus grand : c'est le nœud à supprimer.",
                  "Neither smaller nor larger: this is the node to remove."),
                valeur, >, noeud->valeur))
    {
        APPEL(E("On recommence sur le sous-arbre droit. Cet appel attend le résultat.",
                "We start again on the right subtree. This call waits for the result."),
              E("Le lien droit de {0} reçoit ce que l'appel a renvoyé.",
                "The right link of {0} receives what the call returned.", {t.s(noeud->valeur)}),
              noeud->droite = retirer(noeud->droite, valeur););
    }
    else if (SI(E("Pas d'enfant à gauche : l'enfant droit, s'il existe, peut prendre la place.",
                  "No left child: the right child, if there is one, can take its place."),
                E("Il y a un enfant à gauche.", "There is a left child."), noeud->gauche, ==, nullptr))
    {
        DECL(Noeud, enfant ? E("On garde {0} : il va remplacer le nœud supprimé.",
                               "We keep {0}: it will replace the removed node.", {t.s(enfant->valeur)})
                           : E("Pas d'enfant du tout : le nœud est une feuille.",
                               "No child at all: the node is a leaf."),
             NoeudArbre*, enfant, noeud->droite);
        t.oublier(noeud);
        t.rang(1);
        INSTR(E("La mémoire est libérée. Le parent pointe encore vers cette adresse : il faut corriger son lien.",
                "The memory is freed. The parent still points to this address: its link must be fixed."),
              delete noeud;);
        t.rang(1);
        SORTIR(E("On renvoie le remplaçant à l'appel précédent, qui mettra son lien à jour.",
                 "We return the replacement to the previous call, which will update its link."),
               return enfant;);
    }
    else if (SI(E("Pas d'enfant à droite : l'enfant gauche peut prendre la place.",
                  "No right child: the left child can take its place."),
                E("Il y a deux enfants : on ne peut pas simplement retirer le nœud.",
                  "There are two children: the node cannot simply be removed."),
                noeud->droite, ==, nullptr))
    {
        DECL(Noeud, E("On garde {0} : il va remplacer le nœud supprimé.",
                      "We keep {0}: it will replace the removed node.", {t.s(enfant->valeur)}),
             NoeudArbre*, enfant, noeud->gauche);
        t.oublier(noeud);
        t.rang(2);
        INSTR(E("La mémoire est libérée. Le parent pointe encore vers cette adresse : il faut corriger son lien.",
                "The memory is freed. The parent still points to this address: its link must be fixed."),
              delete noeud;);
        t.rang(2);
        SORTIR(E("On renvoie le remplaçant à l'appel précédent, qui mettra son lien à jour.",
                 "We return the replacement to the previous call, which will update its link."),
               return enfant;);
    }
    else
    {
        DECL(Noeud, E("Le successeur est le plus petit nœud de droite : {0}. Il est plus grand que tout ce qui est à gauche.",
                      "The successor is the smallest node on the right: {0}. It is larger than everything on the left.",
                      {t.s(succ->valeur)}),
             NoeudArbre*, succ, minimum(noeud->droite));
        INSTR(E("On copie {0} dans le nœud. La valeur apparaît deux fois, pour un instant.",
                "We copy {0} into the node. The value appears twice, for a moment.", {t.s(noeud->valeur)}),
              noeud->valeur = succ->valeur;);
        APPEL(E("Il reste à supprimer l'ancien {0}, qui a au plus un enfant.",
                "The old {0} still has to be removed. It has at most one child.", {t.s(succ->valeur)}),
              E("Le lien droit de {0} est à jour.", "The right link of {0} is up to date.", {t.s(noeud->valeur)}),
              noeud->droite = retirer(noeud->droite, succ->valeur););
    }

    SORTIR(E("Ce sous-arbre garde {0} comme racine.", "This subtree keeps {0} as its root.", {t.s(noeud->valeur)}),
           return noeud;);
}

// ==========================================
// MINIMUM / MAXIMUM
// ==========================================

const char* ArbreMinimum::source() const
{
    return R"(
int minimum()
{
    NoeudArbre* courant = racine;

    while (courant->gauche != nullptr)
        courant = courant->gauche;

    return courant->valeur;
}
)";
}

void ArbreMinimum::derouler(Traceur& t)
{
    NoeudArbre*& racine = AccesInterne::racine(arbre);

    Traceur::Cadre cadre(t, "minimum()");
    t.pas("int minimum()", E("Le plus petit est toujours le nœud le plus à gauche.",
                             "The smallest is always the leftmost node."));

    auto executer = [&]() -> int
    {
        DECL(Noeud, E("On part de la racine.", "We start at the root."), NoeudArbre*, courant, racine);

        while (SI(E("Il y a plus petit que {0}, à gauche.", "There is something smaller than {0}, on the left.",
                    {t.s(courant->valeur)}),
                  E("Rien à gauche de {0} : rien n'est plus petit.", "Nothing to the left of {0}: nothing is smaller.",
                    {t.s(courant->valeur)}),
                  courant->gauche, !=, nullptr))
        {
            INSTR(E("On descend sur {0}.", "We go down to {0}.", {t.s(courant->valeur)}), courant = courant->gauche;);
        }

        t.marquer(*t.cleConnue(courant), EtatVisuel::Trouve);
        SORTIR(E("Le minimum est {0}. Aucune valeur n'a été comparée : la forme de l'arbre suffit.",
                 "The minimum is {0}. No value was compared: the shape of the tree is enough.",
                 {t.s(courant->valeur)}),
               return courant->valeur;);
    };

    retour = executer();
}

const char* ArbreMaximum::source() const
{
    return R"(
int maximum()
{
    NoeudArbre* courant = racine;

    while (courant->droite != nullptr)
        courant = courant->droite;

    return courant->valeur;
}
)";
}

void ArbreMaximum::derouler(Traceur& t)
{
    NoeudArbre*& racine = AccesInterne::racine(arbre);

    Traceur::Cadre cadre(t, "maximum()");
    t.pas("int maximum()", E("Le plus grand est toujours le nœud le plus à droite.",
                             "The largest is always the rightmost node."));

    auto executer = [&]() -> int
    {
        DECL(Noeud, E("On part de la racine.", "We start at the root."), NoeudArbre*, courant, racine);

        while (SI(E("Il y a plus grand que {0}, à droite.", "There is something larger than {0}, on the right.",
                    {t.s(courant->valeur)}),
                  E("Rien à droite de {0} : rien n'est plus grand.", "Nothing to the right of {0}: nothing is larger.",
                    {t.s(courant->valeur)}),
                  courant->droite, !=, nullptr))
        {
            INSTR(E("On descend sur {0}.", "We go down to {0}.", {t.s(courant->valeur)}), courant = courant->droite;);
        }

        t.marquer(*t.cleConnue(courant), EtatVisuel::Trouve);
        SORTIR(E("Le maximum est {0}.", "The maximum is {0}.", {t.s(courant->valeur)}), return courant->valeur;);
    };

    retour = executer();
}

// ==========================================
// HEIGHT
// ==========================================

const char* ArbreHauteur::source() const
{
    return R"(
int hauteur(NoeudArbre* noeud)
{
    if (noeud == nullptr)
        return -1;

    int hGauche = hauteur(noeud->gauche);
    int hDroite = hauteur(noeud->droite);

    return 1 + std::max(hGauche, hDroite);
}
)";
}

void ArbreHauteur::derouler(Traceur& t)
{
    retour = hauteur(t, AccesInterne::racine(arbre));
}

int ArbreHauteur::hauteur(Traceur& t, NoeudArbre* noeud)
{
    Traceur::Cadre cadre(t, "hauteur(" + t.s(noeud) + ")");
    OBSERVER(Noeud, noeud);

    auto hauteur = [&](NoeudArbre* n) { return this->hauteur(t, n); };

    t.pas("int hauteur(NoeudArbre* noeud)",
          noeud ? E("Quelle est la hauteur du sous-arbre de racine {0} ?",
                    "What is the height of the subtree rooted at {0}?", {t.s(noeud->valeur)})
                : E("L'appel porte sur un sous-arbre vide.", "The call is about an empty subtree."));

    if (SI(E("Le sous-arbre est vide : c'est le cas d'arrêt.", "The subtree is empty: this is the base case."),
           E("Le nœud existe : on interroge ses deux sous-arbres.", "The node exists: we ask its two subtrees."),
           noeud, ==, nullptr))
    {
        SORTIR(E("Par convention, un arbre vide a pour hauteur -1. Une feuille aura ainsi 0.",
                 "By convention, an empty tree has height -1, so that a leaf gets 0."),
               return -1;);
    }

    DECL_APPEL(Valeur, E("On demande la hauteur du sous-arbre gauche. Cet appel attend.",
                         "We ask for the height of the left subtree. This call waits."),
               E("De retour dans l'appel sur {0} : la hauteur à gauche est {1}.",
                 "Back in the call for {0}: the left height is {1}.", {t.s(noeud->valeur), t.s(hGauche)}),
               int, hGauche, hauteur(noeud->gauche));
    DECL_APPEL(Valeur, E("On demande la hauteur du sous-arbre droit.", "We ask for the height of the right subtree."),
               E("De retour dans l'appel sur {0} : la hauteur à droite est {1}.",
                 "Back in the call for {0}: the right height is {1}.", {t.s(noeud->valeur), t.s(hDroite)}),
               int, hDroite, hauteur(noeud->droite));

    t.etiqueter(noeud->valeur, "h=" + t.s(1 + std::max(hGauche, hDroite)));
    t.marquer(noeud->valeur, EtatVisuel::Trouve);
    SORTIR(E("Le plus grand des deux, plus 1 pour {0} lui-même : {1}.",
             "The larger of the two, plus 1 for {0} itself: {1}.",
             {t.s(noeud->valeur), t.s(1 + std::max(hGauche, hDroite))}),
           return 1 + std::max(hGauche, hDroite););
}

// ==========================================
// TRAVERSALS
// ==========================================

ArbreParcours::ArbreParcours(BinarySearchTree& arbre, OrdreParcours ordre)
    : OperationArbre(arbre), ordre(ordre)
{
}

std::string ArbreParcours::cleNom() const
{
    switch (ordre)
    {
        case OrdreParcours::Prefixe: return "algo.prefixe";
        case OrdreParcours::Infixe:  return "algo.infixe";
        case OrdreParcours::Suffixe: return "algo.suffixe";
    }
    return "";
}

const char* ArbreParcours::source() const
{
    switch (ordre)
    {
        case OrdreParcours::Prefixe:
            return R"(
void prefixe(NoeudArbre* noeud)
{
    if (noeud == nullptr)
        return;

    resultat.push_back(noeud->valeur);
    prefixe(noeud->gauche);
    prefixe(noeud->droite);
}
)";

        case OrdreParcours::Infixe:
            return R"(
void infixe(NoeudArbre* noeud)
{
    if (noeud == nullptr)
        return;

    infixe(noeud->gauche);
    resultat.push_back(noeud->valeur);
    infixe(noeud->droite);
}
)";

        case OrdreParcours::Suffixe:
            return R"(
void suffixe(NoeudArbre* noeud)
{
    if (noeud == nullptr)
        return;

    suffixe(noeud->gauche);
    suffixe(noeud->droite);
    resultat.push_back(noeud->valeur);
}
)";
    }
    return "";
}

void ArbreParcours::derouler(Traceur& t)
{
    NoeudArbre* racine = AccesInterne::racine(arbre);

    switch (ordre)
    {
        case OrdreParcours::Prefixe: prefixe(t, racine); break;
        case OrdreParcours::Infixe:  infixe(t, racine); break;
        case OrdreParcours::Suffixe: suffixe(t, racine); break;
    }
}

namespace
{
    TexteBilingue entree(Traceur& t, NoeudArbre* noeud)
    {
        return noeud ? E("Nouvel appel, pour le sous-arbre de racine {0}.",
                         "New call, for the subtree rooted at {0}.", {t.s(noeud->valeur)})
                     : E("Nouvel appel, sur un sous-arbre vide.", "New call, on an empty subtree.");
    }

    TexteBilingue vide() { return E("Il n'y a pas de nœud ici : c'est le cas d'arrêt.", "There is no node here: this is the base case."); }
    TexteBilingue existe() { return E("Le nœud existe : on le traite.", "The node exists: we deal with it."); }
    TexteBilingue retourAppel() { return E("On revient à l'appel précédent, là où il s'était arrêté.", "We go back to the previous call, where it had stopped."); }

    TexteBilingue versGauche(Traceur& t, NoeudArbre* noeud)
    {
        return E("On parcourt d'abord tout ce qui est à gauche de {0}. Cet appel attend.",
                 "We first walk through everything to the left of {0}. This call waits.", {t.s(noeud->valeur)});
    }

    TexteBilingue versDroite(Traceur& t, NoeudArbre* noeud)
    {
        return E("On parcourt tout ce qui est à droite de {0}. Cet appel attend.",
                 "We walk through everything to the right of {0}. This call waits.", {t.s(noeud->valeur)});
    }

    TexteBilingue finGauche(Traceur& t, NoeudArbre* noeud)
    {
        return E("De retour dans l'appel sur {0} : la gauche est terminée.",
                 "Back in the call for {0}: the left side is done.", {t.s(noeud->valeur)});
    }

    TexteBilingue finDroite(Traceur& t, NoeudArbre* noeud)
    {
        return E("De retour dans l'appel sur {0} : la droite est terminée.",
                 "Back in the call for {0}: the right side is done.", {t.s(noeud->valeur)});
    }
}

void ArbreParcours::visiter(Traceur& t, NoeudArbre* noeud)
{
    t.marquer(noeud->valeur, EtatVisuel::Trouve);
    t.etiqueter(noeud->valeur, "#" + t.s(resultat.size() + 1));
}

void ArbreParcours::prefixe(Traceur& t, NoeudArbre* noeud)
{
    Traceur::Cadre cadre(t, "prefixe(" + t.s(noeud) + ")");
    OBSERVER(Noeud, noeud);
    OBSERVER(Valeur, resultat);
    auto prefixe = [&](NoeudArbre* n) { this->prefixe(t, n); };

    t.pas("void prefixe(NoeudArbre* noeud)", entree(t, noeud));

    if (SI(vide(), existe(), noeud, ==, nullptr))
    {
        SORTIR(retourAppel(), return;);
    }

    visiter(t, noeud);
    INSTR(E("Préfixe : {0} est noté avant ses deux sous-arbres.", "Preorder: {0} is recorded before its two subtrees.",
            {t.s(noeud->valeur)}),
          resultat.push_back(noeud->valeur););
    APPEL(versGauche(t, noeud), finGauche(t, noeud), prefixe(noeud->gauche););
    APPEL(versDroite(t, noeud), finDroite(t, noeud), prefixe(noeud->droite););
}

void ArbreParcours::infixe(Traceur& t, NoeudArbre* noeud)
{
    Traceur::Cadre cadre(t, "infixe(" + t.s(noeud) + ")");
    OBSERVER(Noeud, noeud);
    OBSERVER(Valeur, resultat);
    auto infixe = [&](NoeudArbre* n) { this->infixe(t, n); };

    t.pas("void infixe(NoeudArbre* noeud)", entree(t, noeud));

    if (SI(vide(), existe(), noeud, ==, nullptr))
    {
        SORTIR(retourAppel(), return;);
    }

    APPEL(versGauche(t, noeud), finGauche(t, noeud), infixe(noeud->gauche););
    visiter(t, noeud);
    INSTR(E("Infixe : tout ce qui est plus petit est déjà noté, c'est au tour de {0}. Le résultat sort trié.",
            "Inorder: everything smaller is already recorded, it is {0}'s turn. The result comes out sorted.",
            {t.s(noeud->valeur)}),
          resultat.push_back(noeud->valeur););
    APPEL(versDroite(t, noeud), finDroite(t, noeud), infixe(noeud->droite););
}

void ArbreParcours::suffixe(Traceur& t, NoeudArbre* noeud)
{
    Traceur::Cadre cadre(t, "suffixe(" + t.s(noeud) + ")");
    OBSERVER(Noeud, noeud);
    OBSERVER(Valeur, resultat);
    auto suffixe = [&](NoeudArbre* n) { this->suffixe(t, n); };

    t.pas("void suffixe(NoeudArbre* noeud)", entree(t, noeud));

    if (SI(vide(), existe(), noeud, ==, nullptr))
    {
        SORTIR(retourAppel(), return;);
    }

    APPEL(versGauche(t, noeud), finGauche(t, noeud), suffixe(noeud->gauche););
    APPEL(versDroite(t, noeud), finDroite(t, noeud), suffixe(noeud->droite););
    visiter(t, noeud);
    INSTR(E("Suffixe : {0} est noté après ses deux sous-arbres. C'est l'ordre utilisé pour libérer un arbre.",
            "Postorder: {0} is recorded after its two subtrees. This is the order used to free a tree.",
            {t.s(noeud->valeur)}),
          resultat.push_back(noeud->valeur););
}

// ==========================================
// LEVEL ORDER
// ==========================================

const char* ArbreLargeur::source() const
{
    return R"(
void largeur()
{
    std::queue<NoeudArbre*> file;
    file.push(racine);

    while (!file.empty())
    {
        NoeudArbre* noeud = file.front();
        file.pop();
        resultat.push_back(noeud->valeur);

        if (noeud->gauche != nullptr)
            file.push(noeud->gauche);
        if (noeud->droite != nullptr)
            file.push(noeud->droite);
    }
}
)";
}

void ArbreLargeur::derouler(Traceur& t)
{
    NoeudArbre*& racine = AccesInterne::racine(arbre);

    Traceur::Cadre cadre(t, "largeur()");
    OBSERVER(Valeur, resultat);

    t.pas("void largeur()", E("On visite l'arbre niveau par niveau, de gauche à droite.",
                              "We visit the tree level by level, from left to right."));
    DECL_VIDE(E("La file contiendra les nœuds découverts mais pas encore visités.",
                "The queue will hold the nodes discovered but not visited yet."),
              file, std::queue<NoeudArbre*>);
    INSTR(E("On commence par la racine.", "We start with the root."), file.push(racine););

    while (TEST(E("Il reste des nœuds à visiter.", "There are nodes left to visit."),
                E("La file est vide : tout a été visité.", "The queue is empty: everything has been visited."),
                !file.empty()))
    {
        DECL(Noeud, E("On prend le premier arrivé : {0}.", "We take the first one that arrived: {0}.",
                      {t.s(noeud->valeur)}),
             NoeudArbre*, noeud, file.front());
        INSTR(E("{0} quitte la file.", "{0} leaves the queue.", {t.s(noeud->valeur)}), file.pop(););
        t.marquer(noeud->valeur, EtatVisuel::Trouve);
        t.etiqueter(noeud->valeur, "#" + t.s(resultat.size() + 1));
        INSTR(E("{0} est visité.", "{0} is visited.", {t.s(noeud->valeur)}), resultat.push_back(noeud->valeur););

        if (SI(E("Il a un enfant à gauche.", "It has a left child."), E("Pas d'enfant à gauche.", "No left child."),
               noeud->gauche, !=, nullptr))
        {
            INSTR(E("{0} attendra son tour, derrière les nœuds de son niveau.",
                    "{0} will wait for its turn, behind the nodes of its level.", {t.s(noeud->gauche->valeur)}),
                  file.push(noeud->gauche););
        }

        if (SI(E("Il a un enfant à droite.", "It has a right child."), E("Pas d'enfant à droite.", "No right child."),
               noeud->droite, !=, nullptr))
        {
            INSTR(E("{0} rejoint la file.", "{0} joins the queue.", {t.s(noeud->droite->valeur)}),
                  file.push(noeud->droite););
        }
    }
}
