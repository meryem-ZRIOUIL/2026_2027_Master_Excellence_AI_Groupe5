#include "dataviz/algorithms/OperationsLineaires.h"

#include "dataviz/pedagogie/AccesInterne.h"
#include "dataviz/pedagogie/Traceur.h"

OperationListe::OperationListe(LinkedList& liste, int a, int b)
    : liste(liste), a(a), b(b)
{
}

void OperationListe::preparer(Traceur& t)
{
    int cle = 0;

    for (const NoeudListe* n = liste.getTete(); n != nullptr; n = n->suivant)
        t.enregistrer(n, cle++);

    placesInitiales = cle;
}

Instantane OperationListe::capturer(const Traceur& t)
{
    Instantane instantane;
    instantane.type = TypeStructure::LinkedList;
    instantane.chainee = true;
    instantane.places = placesInitiales;
    instantane.tete = t.cleConnue(liste.getTete()).value_or(-1);

    for (const void* p : t.getNoeuds())
    {
        const auto* noeud = static_cast<const NoeudListe*>(p);
        NoeudListeVue vue;
        vue.cle = *t.cleConnue(noeud);
        vue.valeur = noeud->valeur;
        vue.suivant = t.cleConnue(noeud->suivant).value_or(-1);
        vue.nouveau = vue.cle >= placesInitiales;
        vue.place = vue.nouveau ? placeNouveau : static_cast<float>(vue.cle);
        instantane.chaine.push_back(vue);
    }

    return instantane;
}

// ==========================================
// INSERT AT THE HEAD
// ==========================================

const char* ListeInsererDebut::source() const
{
    return R"(
void insererDebut(int valeur)
{
    NoeudListe* nouveau = new NoeudListe(valeur);

    nouveau->suivant = tete;
    tete = nouveau;

    taille++;
}
)";
}

void ListeInsererDebut::derouler(Traceur& t)
{
    NoeudListe*& tete = AccesInterne::tete(liste);
    int& taille = AccesInterne::taille(liste);
    int valeur = a;
    placeNouveau = 0.f;

    Traceur::Cadre cadre(t, "insererDebut(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);
    OBSERVER(Noeud, tete);
    OBSERVER(Valeur, taille);

    t.pas("void insererDebut(int valeur)",
          E("On veut ajouter {0} avant le premier nœud. Aucun parcours n'est nécessaire.",
            "We want to add {0} before the first node. No walk through the list is needed.", {t.s(valeur)}));
    DECL(Noeud, E("Un nœud est créé en mémoire. Personne ne pointe vers lui : il n'est pas encore dans la liste.",
                  "A node is created in memory. Nothing points to it: it is not in the list yet."),
         NoeudListe*, nouveau, new NoeudListe(valeur));
    INSTR(tete == nullptr ? E("La liste est vide : le nouveau nœud n'a pas de suivant.",
                              "The list is empty: the new node has no next node.")
                          : E("Le nouveau nœud pointe vers {0}. Il faut le faire avant de changer tete, sinon on perdrait la liste.",
                              "The new node points to {0}. This must come before changing tete, or the list would be lost.",
                              {t.s(tete->valeur)}),
          nouveau->suivant = tete;);
    INSTR(E("tete désigne maintenant {0} : c'est cette ligne qui le fait entrer dans la liste.",
            "tete now designates {0}: this is the line that puts it in the list.", {t.s(valeur)}),
          tete = nouveau;);
    INSTR(E("La liste compte {0} nœud(s).", "The list has {0} node(s).", {t.s(taille)}), taille++;);
}

// ==========================================
// INSERT AT THE TAIL
// ==========================================

const char* ListeInsererFin::source() const
{
    return R"(
void insererFin(int valeur)
{
    NoeudListe* nouveau = new NoeudListe(valeur);

    if (tete == nullptr)
    {
        tete = nouveau;
    }
    else
    {
        // Aller au dernier nœud|Go to the last node
        NoeudListe* courant = tete;
        while (courant->suivant != nullptr)
            courant = courant->suivant;

        courant->suivant = nouveau;
    }

    taille++;
}
)";
}

void ListeInsererFin::derouler(Traceur& t)
{
    NoeudListe*& tete = AccesInterne::tete(liste);
    int& taille = AccesInterne::taille(liste);
    int valeur = a;
    placeNouveau = static_cast<float>(taille);

    Traceur::Cadre cadre(t, "insererFin(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);
    OBSERVER(Noeud, tete);
    OBSERVER(Valeur, taille);

    t.pas("void insererFin(int valeur)",
          E("On veut ajouter {0} après le dernier nœud. On ne connaît que tete : il faudra parcourir la liste.",
            "We want to add {0} after the last node. We only know tete: the list will have to be walked.",
            {t.s(valeur)}));
    DECL(Noeud, E("Un nœud est créé en mémoire. Son suivant vaut nullptr et rien ne pointe vers lui.",
                  "A node is created in memory. Its suivant is nullptr and nothing points to it."),
         NoeudListe*, nouveau, new NoeudListe(valeur));

    if (SI(E("La liste est vide.", "The list is empty."),
           E("La liste contient déjà des nœuds.", "The list already has nodes."), tete, ==, nullptr))
    {
        INSTR(E("{0} devient le premier et le seul nœud.", "{0} becomes the first and only node.", {t.s(valeur)}),
              tete = nouveau;);
    }
    else
    {
        DECL(Noeud, E("courant part du premier nœud. On n'utilise pas tete pour avancer : on perdrait le début de la liste.",
                      "courant starts at the first node. We do not move tete itself: the start of the list would be lost."),
             NoeudListe*, courant, tete);

        while (SI(E("{0} a un suivant : ce n'est pas le dernier.", "{0} has a next node: it is not the last one.",
                    {t.s(courant->valeur)}),
                  E("{0} n'a pas de suivant : c'est le dernier nœud.", "{0} has no next node: it is the last one.",
                    {t.s(courant->valeur)}),
                  courant->suivant, !=, nullptr))
        {
            INSTR(E("courant avance sur {0}. La liste elle-même ne change pas.",
                    "courant moves to {0}. The list itself does not change.", {t.s(courant->valeur)}),
                  courant = courant->suivant;);
        }

        INSTR(E("{0} pointe vers {1} : le nouveau nœud est maintenant dans la liste.",
                "{0} points to {1}: the new node is now in the list.", {t.s(courant->valeur), t.s(valeur)}),
              courant->suivant = nouveau;);
    }

    INSTR(E("La liste compte {0} nœud(s).", "The list has {0} node(s).", {t.s(taille)}), taille++;);
}

// ==========================================
// INSERT AT A POSITION
// ==========================================

const char* ListeInsererPosition::source() const
{
    return R"(
void insererPosition(int position, int valeur)
{
    NoeudListe* nouveau = new NoeudListe(valeur);

    // S'arrêter juste avant la position|Stop just before it
    NoeudListe* courant = tete;
    for (int i = 0; i < position - 1; i++)
        courant = courant->suivant;

    // Relier, dans cet ordre|Link, in this order
    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;

    taille++;
}
)";
}

void ListeInsererPosition::derouler(Traceur& t)
{
    NoeudListe*& tete = AccesInterne::tete(liste);
    int& taille = AccesInterne::taille(liste);
    int position = a;
    int valeur = b;
    placeNouveau = static_cast<float>(position);

    Traceur::Cadre cadre(t, "insererPosition(" + t.s(position) + ", " + t.s(valeur) + ")");
    OBSERVER(Valeur, position);
    OBSERVER(Valeur, valeur);
    OBSERVER(Noeud, tete);
    OBSERVER(Valeur, taille);

    t.pas("void insererPosition(int position, int valeur)",
          E("On veut placer {0} à la position {1}. Il faut trouver le nœud qui sera juste avant.",
            "We want to put {0} at position {1}. We must find the node that will be just before it.",
            {t.s(valeur), t.s(position)}));
    DECL(Noeud, E("Un nœud est créé en mémoire, hors de la liste.", "A node is created in memory, outside the list."),
         NoeudListe*, nouveau, new NoeudListe(valeur));
    DECL(Noeud, E("courant part du premier nœud.", "courant starts at the first node."),
         NoeudListe*, courant, tete);

    {
        POUR(Valeur, i, i = 0, i < position - 1, i++,
             E("On n'est pas encore juste avant la position {0}.", "We are not just before position {0} yet.",
               {t.s(position)}),
             E("courant est juste avant la position {0}.", "courant is just before position {0}.", {t.s(position)}))
        {
            INSTR(E("courant avance sur {0}.", "courant moves to {0}.", {t.s(courant->valeur)}),
                  courant = courant->suivant;);
        }
    }

    INSTR(nouveau->suivant == nullptr
              ? E("Il n'y a rien après : le nouveau nœud sera le dernier.",
                  "There is nothing after it: the new node will be the last one.")
              : E("Le nouveau nœud pointe vers {0}. Deux nœuds pointent alors vers {0} : la suite de la liste est en sécurité.",
                  "The new node points to {0}. Two nodes now point to {0}: the rest of the list is safe.",
                  {t.s(nouveau->suivant->valeur)}),
          nouveau->suivant = courant->suivant;);
    INSTR(E("{0} pointe vers {1}. Dans l'ordre inverse, on aurait perdu tout ce qui suit.",
            "{0} points to {1}. In the opposite order, everything after it would have been lost.",
            {t.s(courant->valeur), t.s(valeur)}),
          courant->suivant = nouveau;);
    INSTR(E("La liste compte {0} nœuds.", "The list has {0} nodes.", {t.s(taille)}), taille++;);
}

// ==========================================
// DELETE
// ==========================================

const char* ListeSupprimer::source() const
{
    return R"(
void supprimer(int position)
{
    NoeudListe* precedent = nullptr;
    NoeudListe* courant = tete;

    for (int i = 0; i < position; i++)
    {
        precedent = courant;
        courant = courant->suivant;
    }

    // Contourner le nœud|Bypass the node
    if (precedent == nullptr)
        tete = courant->suivant;
    else
        precedent->suivant = courant->suivant;

    delete courant;
    taille--;
}
)";
}

void ListeSupprimer::derouler(Traceur& t)
{
    NoeudListe*& tete = AccesInterne::tete(liste);
    int& taille = AccesInterne::taille(liste);
    int position = a;

    Traceur::Cadre cadre(t, "supprimer(" + t.s(position) + ")");
    OBSERVER(Valeur, position);
    OBSERVER(Noeud, tete);
    OBSERVER(Valeur, taille);

    t.pas("void supprimer(int position)",
          E("On veut retirer le nœud n° {0}. C'est le nœud d'avant qui devra changer.",
            "We want to remove node no. {0}. It is the node before it that will have to change.", {t.s(position)}));
    DECL(Noeud, E("Avant le premier nœud, il n'y a rien.", "There is nothing before the first node."),
         NoeudListe*, precedent, nullptr);
    DECL(Noeud, E("courant part du premier nœud.", "courant starts at the first node."),
         NoeudListe*, courant, tete);

    {
        POUR(Valeur, i, i = 0, i < position, i++,
             E("Le nœud à supprimer est plus loin.", "The node to remove is further on."),
             E("courant est sur le nœud à supprimer : {0}.", "courant is on the node to remove: {0}.",
               {t.s(courant->valeur)}))
        {
            INSTR(E("precedent retient {0}, car on ne peut pas revenir en arrière dans cette liste.",
                    "precedent remembers {0}, because this list cannot be walked backwards.",
                    {t.s(precedent->valeur)}),
                  precedent = courant;);
            INSTR(E("courant avance sur {0}.", "courant moves to {0}.", {t.s(courant->valeur)}),
                  courant = courant->suivant;);
        }
    }

    if (SI(E("On supprime le premier nœud : c'est tete qui doit changer.",
             "We are removing the first node: tete is what must change."),
           E("Il y a un nœud avant : c'est son lien qui doit changer.",
             "There is a node before it: its link is what must change."),
           precedent, ==, nullptr))
    {
        INSTR(E("La liste commence maintenant au nœud suivant. {0} existe encore en mémoire.",
                "The list now starts at the next node. {0} still exists in memory.", {t.s(courant->valeur)}),
              tete = courant->suivant;);
    }
    else
    {
        INSTR(E("{0} saute par-dessus {1}. Ce nœud n'est plus dans la liste, mais il existe encore en mémoire.",
                "{0} skips over {1}. That node is no longer in the list, but it still exists in memory.",
                {t.s(precedent->valeur), t.s(courant->valeur)}),
              precedent->suivant = courant->suivant;);
    }

    t.oublier(courant);
    INSTR(E("La mémoire est libérée. Sans delete, le nœud resterait inaccessible : une fuite mémoire.",
            "The memory is freed. Without delete, the node would stay there unreachable: a memory leak."),
          delete courant;);
    INSTR(E("Il reste {0} nœud(s).", "{0} node(s) left.", {t.s(taille)}), taille--;);
}

// ==========================================
// SEARCH
// ==========================================

const char* ListeRechercher::source() const
{
    return R"(
int rechercher(int valeur)
{
    NoeudListe* courant = tete;
    int position = 0;

    while (courant != nullptr)
    {
        if (courant->valeur == valeur)
            return position;

        courant = courant->suivant;
        position++;
    }

    return -1;
}
)";
}

void ListeRechercher::derouler(Traceur& t)
{
    NoeudListe*& tete = AccesInterne::tete(liste);
    int valeur = a;

    Traceur::Cadre cadre(t, "rechercher(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);
    OBSERVER(Noeud, tete);

    t.pas("int rechercher(int valeur)",
          E("On cherche {0}. Dans une liste, on ne peut atteindre un nœud qu'en passant par les précédents.",
            "We look for {0}. In a list, a node can only be reached through the ones before it.", {t.s(valeur)}));

    auto executer = [&]() -> int
    {
        DECL(Noeud, E("On part du premier nœud.", "We start at the first node."), NoeudListe*, courant, tete);
        DECL(Valeur, E("On compte les nœuds à partir de 0.", "Nodes are counted from 0."), int, position, 0);

        while (SI(E("Il y a un nœud à examiner.", "There is a node to examine."),
                  E("On est arrivé au bout de la liste.", "We have reached the end of the list."),
                  courant, !=, nullptr))
        {
            if (SI(E("{0} est la valeur cherchée.", "{0} is the value we want.", {t.s(courant->valeur)}),
                   E("{0} n'est pas {1}.", "{0} is not {1}.", {t.s(courant->valeur), t.s(valeur)}),
                   courant->valeur, ==, valeur))
            {
                t.marquer(*t.cleConnue(courant), EtatVisuel::Trouve);
                SORTIR(E("On renvoie la position {0}.", "We return position {0}.", {t.s(position)}),
                       return position;);
            }

            t.marquer(*t.cleConnue(courant), EtatVisuel::Attenue);
            INSTR(courant ? E("On suit le lien vers {0}.", "We follow the link to {0}.", {t.s(courant->valeur)})
                          : E("Le dernier nœud ne mène nulle part : courant vaut nullptr.",
                              "The last node leads nowhere: courant is nullptr."),
                  courant = courant->suivant;);
            INSTR(E("position suit courant : {0}.", "position keeps up with courant: {0}.", {t.s(position)}),
                  position++;);
        }

        issue = TypeMessage::Erreur;
        SORTIR(E("{0} n'est pas dans la liste.", "{0} is not in the list.", {t.s(valeur)}), return -1;);
    };

    retour = executer();
}

// ==========================================
// MIDDLE
// ==========================================

const char* ListeMilieu::source() const
{
    return R"(
NoeudListe* milieu()
{
    NoeudListe* lent = tete;
    NoeudListe* rapide = tete;

    while (rapide && rapide->suivant)
    {
        lent = lent->suivant;
        rapide = rapide->suivant->suivant;
    }

    return lent;
}
)";
}

void ListeMilieu::derouler(Traceur& t)
{
    NoeudListe*& tete = AccesInterne::tete(liste);

    Traceur::Cadre cadre(t, "milieu()");

    t.pas("NoeudListe* milieu()",
          E("On cherche le nœud du milieu en un seul parcours, sans connaître la taille.",
            "We look for the middle node in a single walk, without knowing the size."));

    auto executer = [&]() -> NoeudListe*
    {
        DECL(Noeud, E("lent avancera d'un nœud à la fois.", "lent will move one node at a time."),
             NoeudListe*, lent, tete);
        DECL(Noeud, E("rapide avancera de deux nœuds à la fois.", "rapide will move two nodes at a time."),
             NoeudListe*, rapide, tete);

        while (TEST(E("rapide peut encore avancer de deux nœuds.", "rapide can still move two nodes."),
                    rapide ? E("rapide est sur le dernier nœud.", "rapide is on the last node.")
                           : E("rapide est sorti de la liste.", "rapide has left the list."),
                    rapide && rapide->suivant))
        {
            INSTR(E("lent passe sur {0}.", "lent moves to {0}.", {t.s(lent->valeur)}), lent = lent->suivant;);
            INSTR(E("rapide a parcouru deux fois plus de chemin que lent.",
                    "rapide has covered twice the distance lent has."),
                  rapide = rapide->suivant->suivant;);
        }

        t.marquer(*t.cleConnue(lent), EtatVisuel::Trouve);
        SORTIR(E("Quand rapide est au bout, lent est à la moitié : le milieu est {0}.",
                 "When rapide is at the end, lent is halfway: the middle is {0}.", {t.s(lent->valeur)}),
               return lent;);
    };

    retour = executer()->valeur;
}

// ==========================================
// REVERSE
// ==========================================

const char* ListeInverser::source() const
{
    return R"(
void inverser()
{
    NoeudListe* precedent = nullptr;
    NoeudListe* courant = tete;

    while (courant != nullptr)
    {
        // Garder la suite avant de couper|Keep the rest first
        NoeudListe* suivant = courant->suivant;

        courant->suivant = precedent;
        precedent = courant;
        courant = suivant;
    }

    tete = precedent;
}
)";
}

void ListeInverser::derouler(Traceur& t)
{
    NoeudListe*& tete = AccesInterne::tete(liste);

    Traceur::Cadre cadre(t, "inverser()");
    OBSERVER(Noeud, tete);

    t.pas("void inverser()",
          E("On va retourner chaque lien. Les nœuds ne bougent pas en mémoire : seules les flèches changent.",
            "Every link will be turned around. The nodes do not move in memory: only the arrows change."));
    DECL(Noeud, E("Le premier nœud deviendra le dernier : il devra pointer vers nullptr.",
                  "The first node will become the last: it will have to point to nullptr."),
         NoeudListe*, precedent, nullptr);
    DECL(Noeud, E("On commence par le premier nœud.", "We start with the first node."), NoeudListe*, courant, tete);

    while (SI(E("Il reste un lien à retourner.", "There is a link left to turn around."),
              E("Tous les liens sont retournés.", "All the links have been turned around."), courant, !=, nullptr))
    {
        DECL(Noeud, suivant ? E("On retient {0}. Sans cela, on ne pourrait plus y accéder après la ligne suivante.",
                                "We remember {0}. Otherwise it would be unreachable after the next line.",
                                {t.s(suivant->valeur)})
                            : E("Il n'y a rien après {0} : c'est le dernier tour.",
                                "There is nothing after {0}: this is the last round.", {t.s(courant->valeur)}),
             NoeudListe*, suivant, courant->suivant);
        INSTR(precedent ? E("Le lien de {0} est retourné : il pointe maintenant vers {1}.",
                            "The link of {0} is turned around: it now points to {1}.",
                            {t.s(courant->valeur), t.s(precedent->valeur)})
                        : E("{0} pointe vers nullptr : ce sera la fin de la liste.",
                            "{0} points to nullptr: it will be the end of the list.", {t.s(courant->valeur)}),
              courant->suivant = precedent;);
        INSTR(E("precedent avance sur {0}.", "precedent moves to {0}.", {t.s(precedent->valeur)}),
              precedent = courant;);
        INSTR(E("courant avance grâce au pointeur gardé de côté.", "courant moves on thanks to the pointer we kept."),
              courant = suivant;);
    }

    INSTR(E("La liste commence maintenant par {0}, l'ancien dernier nœud.",
            "The list now starts with {0}, the former last node.", {t.s(tete->valeur)}),
          tete = precedent;);
}

// ==========================================
// STACK
// ==========================================

OperationPile::OperationPile(Stack& pile, int a)
    : pile(pile), a(a)
{
}

Instantane OperationPile::capturer(const Traceur&)
{
    return Instantane::lineaire(TypeStructure::Stack, pile.getElements());
}

const char* PileEmpiler::source() const
{
    return R"(
void push(int valeur)
{
    elements.push_back(valeur);
    taille++;
}
)";
}

void PileEmpiler::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(pile);
    int& taille = AccesInterne::taille(pile);
    int valeur = a;

    Traceur::Cadre cadre(t, "push(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);
    OBSERVER(Valeur, taille);

    t.pas("void push(int valeur)",
          E("Une pile n'a qu'un seul point d'accès : le sommet. {0} ne peut aller que là.",
            "A stack has a single access point: the top. {0} can only go there.", {t.s(valeur)}));
    INSTR((t.marquer(taille, EtatVisuel::Actif),
           E("La fin du vecteur joue le rôle du sommet. {0} est posé au-dessus des autres.",
             "The end of the vector acts as the top. {0} is placed above the others.", {t.s(valeur)})),
          elements.push_back(valeur););
    INSTR(E("La pile contient {0} élément(s).", "The stack holds {0} element(s).", {t.s(taille)}), taille++;);
}

const char* PileDepiler::source() const
{
    return R"(
bool pop()
{
    if (taille == 0)
        return false;

    elements.pop_back();
    taille--;
    return true;
}
)";
}

void PileDepiler::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(pile);
    int& taille = AccesInterne::taille(pile);

    Traceur::Cadre cadre(t, "pop()");
    OBSERVER(Valeur, taille);

    t.pas("bool pop()", E("On retire le dernier élément arrivé (LIFO).", "We remove the last element that arrived (LIFO)."));

    auto executer = [&]() -> bool
    {
        if (SI(E("La pile est vide : il n'y a rien à retirer.", "The stack is empty: there is nothing to remove."),
               E("La pile n'est pas vide : on peut dépiler.", "The stack is not empty: we can pop."), taille, ==, 0))
        {
            issue = TypeMessage::Erreur;
            SORTIR(E("On signale l'échec.", "We report the failure."), return false;);
        }

        INSTR(E("L'élément du sommet disparaît. Les autres ne bougent pas.",
                "The top element disappears. The others do not move."),
              elements.pop_back(););
        INSTR(E("Il reste {0} élément(s).", "{0} element(s) left.", {t.s(taille)}), taille--;);
        SORTIR(E("On signale que le retrait a réussi.", "We report that the removal succeeded."), return true;);
    };

    retour = executer();
}

const char* PileSommet::source() const
{
    return R"(
int peek()
{
    return elements.back();
}
)";
}

void PileSommet::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(pile);

    Traceur::Cadre cadre(t, "peek()");

    t.pas("int peek()", E("On veut lire le sommet sans le retirer.", "We want to read the top without removing it."));

    auto executer = [&]() -> int
    {
        t.marquer(static_cast<int>(elements.size()) - 1, EtatVisuel::Trouve);
        SORTIR(E("Le sommet vaut {0}. La pile n'est pas modifiée.", "The top is {0}. The stack is not modified.",
                 {t.s(elements.back())}),
               return elements.back(););
    };

    retour = executer();
}

// ==========================================
// QUEUE
// ==========================================

OperationFile::OperationFile(Queue& file, int a)
    : file(file), a(a)
{
}

Instantane OperationFile::capturer(const Traceur&)
{
    return Instantane::lineaire(TypeStructure::Queue, {file.getElements().begin(), file.getElements().end()});
}

const char* FileEnfiler::source() const
{
    return R"(
void enqueue(int valeur)
{
    elements.push_back(valeur);
    taille++;
}
)";
}

void FileEnfiler::derouler(Traceur& t)
{
    std::deque<int>& elements = AccesInterne::elements(file);
    int& taille = AccesInterne::taille(file);
    int valeur = a;

    Traceur::Cadre cadre(t, "enqueue(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);
    OBSERVER(Valeur, taille);

    t.pas("void enqueue(int valeur)",
          E("Comme dans une file d'attente, {0} se place derrière tous les autres.",
            "As in a waiting line, {0} goes behind all the others.", {t.s(valeur)}));
    INSTR((t.marquer(taille, EtatVisuel::Actif),
           E("{0} est ajouté à la fin. Il sortira après tous ceux qui sont devant lui.",
             "{0} is added at the rear. It will leave after everyone in front of it.", {t.s(valeur)})),
          elements.push_back(valeur););
    INSTR(E("La file contient {0} élément(s).", "The queue holds {0} element(s).", {t.s(taille)}), taille++;);
}

const char* FileDefiler::source() const
{
    return R"(
bool dequeue()
{
    if (taille == 0)
        return false;

    elements.pop_front();
    taille--;
    return true;
}
)";
}

void FileDefiler::derouler(Traceur& t)
{
    std::deque<int>& elements = AccesInterne::elements(file);
    int& taille = AccesInterne::taille(file);

    Traceur::Cadre cadre(t, "dequeue()");
    OBSERVER(Valeur, taille);

    t.pas("bool dequeue()", E("On retire le premier élément arrivé (FIFO).", "We remove the first element that arrived (FIFO)."));

    auto executer = [&]() -> bool
    {
        if (SI(E("La file est vide : il n'y a rien à retirer.", "The queue is empty: there is nothing to remove."),
               E("La file n'est pas vide : on peut défiler.", "The queue is not empty: we can dequeue."), taille, ==, 0))
        {
            issue = TypeMessage::Erreur;
            SORTIR(E("On signale l'échec.", "We report the failure."), return false;);
        }

        INSTR(E("Le premier sort. Le suivant devient le nouveau premier.",
                "The first one leaves. The next one becomes the new front."),
              elements.pop_front(););
        INSTR(E("Il reste {0} élément(s).", "{0} element(s) left.", {t.s(taille)}), taille--;);
        SORTIR(E("On signale que le retrait a réussi.", "We report that the removal succeeded."), return true;);
    };

    retour = executer();
}

const char* FilePremier::source() const
{
    return R"(
int front()
{
    return elements.front();
}
)";
}

void FilePremier::derouler(Traceur& t)
{
    std::deque<int>& elements = AccesInterne::elements(file);

    Traceur::Cadre cadre(t, "front()");

    t.pas("int front()", E("On veut lire le premier élément sans le retirer.", "We want to read the front element without removing it."));

    auto executer = [&]() -> int
    {
        t.marquer(0, EtatVisuel::Trouve);
        SORTIR(E("Le premier vaut {0}. La file n'est pas modifiée.", "The front is {0}. The queue is not modified.",
                 {t.s(elements.front())}),
               return elements.front(););
    };

    retour = executer();
}
