#include "dataviz/algorithms/OperationsTableau.h"

#include "dataviz/pedagogie/AccesInterne.h"
#include "dataviz/pedagogie/Traceur.h"

#include <algorithm>
#include <utility>

OperationTableau::OperationTableau(Array& tableau, int a, int b)
    : tableau(tableau), a(a), b(b)
{
}

Instantane OperationTableau::capturer(const Traceur&)
{
    return Instantane::lineaire(TypeStructure::Array, tableau.getElements());
}

bool OperationTableauTrie::verifier()
{
    const std::vector<int>& v = tableau.getElements();

    if (std::is_sorted(v.begin(), v.end()))
        return true;

    cleErreur = "err.nonTrie";
    return false;
}

// ==========================================
// INSERT
// ==========================================

const char* TableauInserer::source() const
{
    return R"(
void inserer(int position, int valeur)
{
    // Agrandir le tableau d'une case|Grow the array by one slot
    elements.push_back(0);

    // Décaler vers la droite|Shift to the right
    for (int i = taille; i > position; i--)
        elements[i] = elements[i - 1];

    // Écrire la valeur|Write the value
    elements[position] = valeur;
    taille++;
}
)";
}

void TableauInserer::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);
    int& taille = AccesInterne::taille(tableau);
    int position = a;
    int valeur = b;

    Traceur::Cadre cadre(t, "inserer(" + t.s(position) + ", " + t.s(valeur) + ")");
    OBSERVER(Indice, position);
    OBSERVER(Valeur, valeur);
    OBSERVER(Valeur, taille);

    t.pas("void inserer(int position, int valeur)",
          E("On veut placer {0} à l'indice {1}. Les éléments qui suivent devront se décaler.",
            "We want to put {0} at index {1}. The elements after it will have to move.",
            {t.s(valeur), t.s(position)}));

    INSTR(E("Une case est ajoutée à la fin. Elle contient 0 : ce n'est qu'une valeur provisoire.",
            "A slot is added at the end. It holds 0, which is only a temporary value."),
          elements.push_back(0););

    {
        POUR(Indice, i, i = taille, i > position, i--,
             E("i = {0} est après la position {1} : il reste un élément à décaler.",
               "i = {0} is after position {1}: there is still an element to shift.", {t.s(i), t.s(position)}),
             E("i a atteint la position {0} : tous les éléments suivants sont décalés.",
               "i has reached position {0}: every following element has been shifted.", {t.s(position)}))
        {
            INSTR(E("{0} est copié de la case {1} vers la case {2}. L'ancienne case garde sa valeur : c'est une copie.",
                    "{0} is copied from slot {1} to slot {2}. The old slot keeps its value: it is a copy.",
                    {t.s(elements[i]), t.s(i - 1), t.s(i)}),
                  elements[i] = elements[i - 1];);
        }
    }

    INSTR(E("La case {0} peut être écrasée, car son ancienne valeur a déjà été copiée. On y écrit {1}.",
            "Slot {0} can be overwritten, because its old value has already been copied. We write {1}.",
            {t.s(position), t.s(valeur)}),
          elements[position] = valeur;);
    INSTR(E("Le tableau contient maintenant {0} éléments.", "The array now holds {0} elements.", {t.s(taille)}),
          taille++;);
}

// ==========================================
// DELETE
// ==========================================

const char* TableauSupprimer::source() const
{
    return R"(
void supprimer(int position)
{
    // Décaler vers la gauche|Shift to the left
    for (int i = position; i < taille - 1; i++)
        elements[i] = elements[i + 1];

    // Retirer la dernière case|Remove the last slot
    elements.pop_back();
    taille--;
}
)";
}

void TableauSupprimer::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);
    int& taille = AccesInterne::taille(tableau);
    int position = a;

    Traceur::Cadre cadre(t, "supprimer(" + t.s(position) + ")");
    OBSERVER(Indice, position);
    OBSERVER(Valeur, taille);

    t.pas("void supprimer(int position)",
          E("On veut retirer {0}, à l'indice {1}, sans laisser de trou.",
            "We want to remove {0}, at index {1}, without leaving a gap.",
            {t.s(elements[position]), t.s(position)}));

    {
        POUR(Indice, i, i = position, i < taille - 1, i++,
             E("Il y a un élément à droite de la case {0} : il va prendre sa place.",
               "There is an element to the right of slot {0}: it will take its place.", {t.s(i)}),
             E("i = {0} est la dernière case : plus rien à décaler.",
               "i = {0} is the last slot: nothing left to shift.", {t.s(i)}))
        {
            INSTR(E("{0} est copié de la case {1} vers la case {2}.", "{0} is copied from slot {1} to slot {2}.",
                    {t.s(elements[i]), t.s(i + 1), t.s(i)}),
                  elements[i] = elements[i + 1];);
        }
    }

    INSTR(E("La dernière case ne sert plus : sa valeur était périmée ou déjà copiée. On la retire.",
            "The last slot is no longer needed: its value was obsolete or already copied. We remove it."),
          elements.pop_back(););
    INSTR(E("Il reste {0} élément(s).", "{0} element(s) left.", {t.s(taille)}), taille--;);
}

// ==========================================
// READ
// ==========================================

const char* TableauLire::source() const
{
    return R"(
int obtenir(int position)
{
    return elements[position];
}
)";
}

void TableauLire::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);
    int position = a;

    Traceur::Cadre cadre(t, "obtenir(" + t.s(position) + ")");
    OBSERVER(Indice, position);

    t.pas("int obtenir(int position)",
          E("On veut lire la case {0}.", "We want to read slot {0}.", {t.s(position)}));

    auto executer = [&]() -> int
    {
        SORTIR(E("L'accès est direct : aucune autre case n'est parcourue. Le résultat est {0}.",
                 "Access is direct: no other slot is visited. The result is {0}.", {t.s(elements[position])}),
               return elements[position];);
    };

    retour = executer();
}

// ==========================================
// LINEAR SEARCH
// ==========================================

const char* TableauRechercher::source() const
{
    return R"(
int rechercher(int valeur)
{
    for (int i = 0; i < taille; i++)
    {
        if (elements[i] == valeur)
            return i;
    }

    return -1;
}
)";
}

void TableauRechercher::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);
    int& taille = AccesInterne::taille(tableau);
    int valeur = a;

    Traceur::Cadre cadre(t, "rechercher(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);
    OBSERVER(Valeur, taille);

    t.pas("int rechercher(int valeur)",
          E("On cherche {0}. Le tableau n'est pas supposé trié : il faut regarder les cases une par une.",
            "We look for {0}. The array is not assumed to be sorted: slots must be checked one by one.",
            {t.s(valeur)}));

    auto executer = [&]() -> int
    {
        POUR(Indice, i, i = 0, i < taille, i++,
             E("La case {0} existe : on peut la regarder.", "Slot {0} exists: we can check it.", {t.s(i)}),
             E("i = {0} dépasse la dernière case : tout a été regardé.",
               "i = {0} is past the last slot: everything has been checked.", {t.s(i)}))
        {
            if (SI(E("{0} est la valeur cherchée.", "{0} is the value we want.", {t.s(elements[i])}),
                   E("{0} n'est pas {1} : on continue avec la case suivante.",
                     "{0} is not {1}: go on with the next slot.", {t.s(elements[i]), t.s(valeur)}),
                   elements[i], ==, valeur))
            {
                t.marquer(i, EtatVisuel::Trouve);
                SORTIR(E("On renvoie l'indice {0}. La fonction s'arrête ici, sans regarder la suite.",
                         "We return index {0}. The function stops here, without checking the rest.", {t.s(i)}),
                       return i;);
            }

            t.marquer(i, EtatVisuel::Attenue);
        }

        issue = TypeMessage::Erreur;
        SORTIR(E("{0} n'est pas dans le tableau. -1 n'est jamais un indice valide : il signale l'échec.",
                 "{0} is not in the array. -1 is never a valid index: it signals failure.", {t.s(valeur)}),
               return -1;);
    };

    retour = executer();
}

// ==========================================
// BINARY SEARCH
// ==========================================

const char* RechercheDichotomique::source() const
{
    return R"(
int rechercheDichotomique(int valeur)
{
    int bas = 0;
    int haut = taille - 1;

    while (bas <= haut)
    {
        int milieu = (bas + haut) / 2;

        if (elements[milieu] == valeur)
            return milieu;

        // Éliminer une moitié|Discard one half
        if (elements[milieu] < valeur)
            bas = milieu + 1;
        else
            haut = milieu - 1;
    }

    return -1;
}
)";
}

void RechercheDichotomique::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);
    int& taille = AccesInterne::taille(tableau);
    int valeur = a;

    Traceur::Cadre cadre(t, "rechercheDichotomique(" + t.s(valeur) + ")");
    OBSERVER(Valeur, valeur);

    t.pas("int rechercheDichotomique(int valeur)",
          E("On cherche {0}. Le tableau est trié : une seule comparaison permet d'éliminer la moitié des cases.",
            "We look for {0}. The array is sorted: a single comparison can discard half of the slots.",
            {t.s(valeur)}));

    auto executer = [&]() -> int
    {
        DECL(Indice, E("La zone de recherche commence à la case 0.", "The search area starts at slot 0."),
             int, bas, 0);
        DECL(Indice, E("Elle se termine à la case {0}.", "It ends at slot {0}.", {t.s(haut)}),
             int, haut, taille - 1);

        while (SI(E("La zone [{0}, {1}] contient encore au moins une case.",
                    "The area [{0}, {1}] still holds at least one slot.", {t.s(bas), t.s(haut)}),
                  E("bas a dépassé haut : la zone est vide.", "bas has passed haut: the area is empty."),
                  bas, <=, haut))
        {
            DECL(Indice, E("On prend la case du milieu : {0}.", "We take the middle slot: {0}.", {t.s(milieu)}),
                 int, milieu, (bas + haut) / 2);

            if (SI(E("{0} est la valeur cherchée.", "{0} is the value we want.", {t.s(elements[milieu])}),
                   E("{0} n'est pas {1}.", "{0} is not {1}.", {t.s(elements[milieu]), t.s(valeur)}),
                   elements[milieu], ==, valeur))
            {
                t.marquer(milieu, EtatVisuel::Trouve);
                SORTIR(E("On renvoie l'indice {0}.", "We return index {0}.", {t.s(milieu)}), return milieu;);
            }

            if (SI(E("{0} est trop petit. Tout ce qui est à sa gauche l'est aussi.",
                     "{0} is too small. So is everything to its left.", {t.s(elements[milieu])}),
                   E("{0} est trop grand. Tout ce qui est à sa droite l'est aussi.",
                     "{0} is too large. So is everything to its right.", {t.s(elements[milieu])}),
                   elements[milieu], <, valeur))
            {
                for (int i = bas; i <= milieu; i++)
                    t.marquer(i, EtatVisuel::Attenue);

                INSTR(E("La moitié gauche est éliminée : la zone commence maintenant à {0}.",
                        "The left half is discarded: the area now starts at {0}.", {t.s(bas)}),
                      bas = milieu + 1;);
            }
            else
            {
                for (int i = milieu; i <= haut; i++)
                    t.marquer(i, EtatVisuel::Attenue);

                INSTR(E("La moitié droite est éliminée : la zone se termine maintenant à {0}.",
                        "The right half is discarded: the area now ends at {0}.", {t.s(haut)}),
                      haut = milieu - 1;);
            }
        }

        issue = TypeMessage::Erreur;
        SORTIR(E("{0} n'est pas dans le tableau.", "{0} is not in the array.", {t.s(valeur)}), return -1;);
    };

    retour = executer();
}

// ==========================================
// BUBBLE SORT (same algorithm as BubbleSort.cpp)
// ==========================================

const char* TriBulles::source() const
{
    return R"(
void triBulles()
{
    for (int i = 0; i < taille - 1; i++)
    {
        bool echange = false;

        // Faire remonter le plus grand|Move the largest up
        for (int j = 0; j < taille - i - 1; j++)
        {
            if (elements[j] > elements[j + 1])
            {
                std::swap(elements[j], elements[j + 1]);
                echange = true;
            }
        }

        if (echange == false)
            break;
    }
}
)";
}

void TriBulles::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);
    int& taille = AccesInterne::taille(tableau);

    Traceur::Cadre cadre(t, "triBulles()");
    OBSERVER(Valeur, taille);

    t.pas("void triBulles()",
          E("On compare les voisins deux à deux. À chaque passage, le plus grand élément restant arrive à la fin.",
            "Neighbours are compared two by two. On each pass, the largest remaining element reaches the end."));

    {
        POUR(Valeur, i, i = 0, i < taille - 1, i++,
             E("Passage n° {0}.", "Pass no. {0}.", {t.s(i + 1)}),
             E("Tous les passages sont faits.", "All the passes are done."))
        {
            DECL(Valeur, E("On retiendra si ce passage a modifié quelque chose.",
                           "We will remember whether this pass changed anything."),
                 bool, echange, false);

            {
                POUR(Indice, j, j = 0, j < taille - i - 1, j++,
                     E("On compare les cases {0} et {1}.", "We compare slots {0} and {1}.", {t.s(j), t.s(j + 1)}),
                     E("Fin du passage : la case {0} contient sa valeur définitive.",
                       "End of the pass: slot {0} holds its final value.", {t.s(taille - i - 1)}))
                {
                    if (SI(E("{0} > {1} : ils sont dans le mauvais ordre.", "{0} > {1}: they are in the wrong order.",
                             {t.s(elements[j]), t.s(elements[j + 1])}),
                           E("{0} et {1} sont déjà dans le bon ordre : on n'y touche pas.",
                             "{0} and {1} are already in order: leave them.", {t.s(elements[j]), t.s(elements[j + 1])}),
                           elements[j], >, elements[j + 1]))
                    {
                        INSTR(E("On échange : {0} passe devant {1}.", "Swap: {0} moves before {1}.",
                                {t.s(elements[j]), t.s(elements[j + 1])}),
                              std::swap(elements[j], elements[j + 1]););
                        INSTR(E("Ce passage a modifié le tableau : il faudra en refaire un.",
                                "This pass changed the array: another one will be needed."),
                              echange = true;);
                    }
                }
            }

            t.marquer(taille - i - 1, EtatVisuel::Trouve);

            if (SI(E("Aucun échange pendant ce passage : le tableau est déjà trié.",
                     "No swap during this pass: the array is already sorted."),
                   E("Il y a eu un échange : on ne peut pas encore conclure.",
                     "There was a swap: we cannot conclude yet."),
                   echange, ==, false))
            {
                for (int k = 0; k < taille; k++)
                    t.marquer(k, EtatVisuel::Trouve);

                SORTIR(E("On sort de la boucle sans faire les passages inutiles.",
                         "We leave the loop and skip the useless passes."),
                       break;);
            }

            if (i == taille - 2)
                t.marquer(0, EtatVisuel::Trouve);
        }
    }
}

// ==========================================
// SELECTION SORT
// ==========================================

const char* TriSelection::source() const
{
    return R"(
void triSelection()
{
    for (int i = 0; i < taille - 1; i++)
    {
        // Trouver le plus petit du reste|Find the smallest left
        int min = i;

        for (int j = i + 1; j < taille; j++)
        {
            if (elements[j] < elements[min])
                min = j;
        }

        // Le mettre à sa place|Put it in its place
        std::swap(elements[i], elements[min]);
    }
}
)";
}

void TriSelection::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);
    int& taille = AccesInterne::taille(tableau);

    Traceur::Cadre cadre(t, "triSelection()");
    OBSERVER(Valeur, taille);

    t.pas("void triSelection()",
          E("À chaque tour, on cherche le plus petit élément restant et on le place au début de la partie non triée.",
            "On each round, we find the smallest remaining element and put it at the start of the unsorted part."));

    {
        POUR(Indice, i, i = 0, i < taille - 1, i++,
             E("On cherche la valeur qui doit aller dans la case {0}.",
               "We look for the value that belongs in slot {0}.", {t.s(i)}),
             E("Il ne reste qu'un élément : il est forcément à sa place.",
               "Only one element is left: it must be in its place."))
        {
            DECL(Indice, E("Pour l'instant, le plus petit connu est {0}, dans la case {1}.",
                           "So far, the smallest known is {0}, in slot {1}.", {t.s(elements[min]), t.s(min)}),
                 int, min, i);

            {
                POUR(Indice, j, j = i + 1, j < taille, j++,
                     E("On examine la case {0}.", "We examine slot {0}.", {t.s(j)}),
                     E("Tout a été examiné : le plus petit est {0}.", "Everything was examined: the smallest is {0}.",
                       {t.s(elements[min])}))
                {
                    if (SI(E("{0} est plus petit que {1}.", "{0} is smaller than {1}.",
                             {t.s(elements[j]), t.s(elements[min])}),
                           E("{0} n'est pas plus petit que {1}.", "{0} is not smaller than {1}.",
                             {t.s(elements[j]), t.s(elements[min])}),
                           elements[j], <, elements[min]))
                    {
                        INSTR(E("On retient sa position. Seul min change : le tableau reste intact.",
                                "We remember its position. Only min changes: the array is untouched."),
                              min = j;);
                    }
                }
            }

            INSTR(E("{0} arrive dans la case {1}, sa place définitive.", "{0} reaches slot {1}, its final place.",
                    {t.s(elements[i]), t.s(i)}),
                  std::swap(elements[i], elements[min]););
            t.marquer(i, EtatVisuel::Trouve);

            if (i == taille - 2)
                t.marquer(taille - 1, EtatVisuel::Trouve);
        }
    }
}

// ==========================================
// INSERTION SORT
// ==========================================

const char* TriInsertion::source() const
{
    return R"(
void triInsertion()
{
    for (int i = 1; i < taille; i++)
    {
        int cle = elements[i];
        int j = i - 1;

        // Décaler les plus grands|Shift the larger ones
        while (j >= 0 && elements[j] > cle)
        {
            elements[j + 1] = elements[j];
            j--;
        }

        elements[j + 1] = cle;
    }
}
)";
}

void TriInsertion::derouler(Traceur& t)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);
    int& taille = AccesInterne::taille(tableau);

    Traceur::Cadre cadre(t, "triInsertion()");
    OBSERVER(Valeur, taille);

    t.pas("void triInsertion()",
          E("Comme avec des cartes en main : chaque nouvel élément est glissé à sa place parmi ceux déjà triés.",
            "Like cards in your hand: each new element is slid into place among those already sorted."));

    if (taille > 0)
        t.marquer(0, EtatVisuel::Trouve);

    {
        POUR(Indice, i, i = 1, i < taille, i++,
             E("Les cases 0 à {0} sont triées entre elles. On s'occupe de la case {1}.",
               "Slots 0 to {0} are sorted among themselves. We deal with slot {1}.", {t.s(i - 1), t.s(i)}),
             E("Tous les éléments ont été insérés : le tableau est trié.",
               "Every element has been inserted: the array is sorted."))
        {
            DECL(Valeur, E("On met {0} de côté : sa case pourra être écrasée.",
                           "We set {0} aside: its slot can now be overwritten.", {t.s(cle)}),
                 int, cle, elements[i]);
            DECL(Indice, E("On commence par le voisin de gauche.", "We start with the left neighbour."),
                 int, j, i - 1);

            while (TEST(E("{0} est plus grand que {1} : il doit se décaler.",
                          "{0} is larger than {1}: it must shift.", {t.s(elements[j]), t.s(cle)}),
                        j < 0 ? E("j = -1 : on est au bout du tableau. La deuxième condition n'est même pas évaluée.",
                                  "j = -1: we reached the end of the array. The second condition is not even evaluated.")
                              : E("{0} n'est pas plus grand que {1} : la place est trouvée.",
                                  "{0} is not larger than {1}: the place is found.", {t.s(elements[j]), t.s(cle)}),
                        j >= 0 && elements[j] > cle))
            {
                INSTR(E("{0} est copié une case plus à droite.", "{0} is copied one slot to the right.",
                        {t.s(elements[j])}),
                      elements[j + 1] = elements[j];);
                INSTR(E("On passe au voisin suivant, vers la gauche.", "Move on to the next neighbour, leftwards."),
                      j--;);
            }

            INSTR(E("On écrit {0} dans la case libérée, la case {1}.", "We write {0} in the freed slot, slot {1}.",
                    {t.s(cle), t.s(j + 1)}),
                  elements[j + 1] = cle;);
            t.marquer(i, EtatVisuel::Trouve);
        }
    }
}

// ==========================================
// MERGE SORT
// ==========================================

const char* TriFusion::source() const
{
    return R"(
void triFusion(int gauche, int droite)
{
    if (gauche >= droite)
        return;

    int milieu = (gauche + droite) / 2;
    triFusion(gauche, milieu);
    triFusion(milieu + 1, droite);
    fusionner(gauche, milieu, droite);
}

void fusionner(int gauche, int milieu, int droite)
{
    std::vector<int> copie;
    int i = gauche;
    int j = milieu + 1;

    // Prendre le plus petit des deux|Take the smaller of the two
    while (i <= milieu && j <= droite)
    {
        if (elements[i] <= elements[j])
            copie.push_back(elements[i++]);
        else
            copie.push_back(elements[j++]);
    }

    // Prendre ce qui reste|Take what is left
    while (i <= milieu)
        copie.push_back(elements[i++]);
    while (j <= droite)
        copie.push_back(elements[j++]);

    // Recopier dans le tableau|Copy back into the array
    for (int k = 0; k <= droite - gauche; k++)
        elements[gauche + k] = copie[k];
}
)";
}

void TriFusion::derouler(Traceur& t)
{
    triFusion(t, 0, AccesInterne::taille(tableau) - 1);

    // The last picture is taken once everything is in place.
}

void TriFusion::triFusion(Traceur& t, int gauche, int droite)
{
    Traceur::Cadre cadre(t, "triFusion(" + t.s(gauche) + ", " + t.s(droite) + ")");
    OBSERVER(Indice, gauche);
    OBSERVER(Indice, droite);

    for (int k = 0; k < AccesInterne::taille(tableau); k++)
    {
        if (k < gauche || k > droite)
            t.marquer(k, EtatVisuel::Attenue);
        else
            t.demarquer(k);
    }

    // Traced calls read like the listing: the tracer is passed implicitly.
    auto triFusion = [&](int g, int d) { this->triFusion(t, g, d); };
    auto fusionner = [&](int g, int m, int d) { this->fusionner(t, g, m, d); };

    t.pas("void triFusion(int gauche, int droite)",
          E("Trier les cases {0} à {1}.", "Sort slots {0} to {1}.", {t.s(gauche), t.s(droite)}));

    if (SI(E("Un seul élément est toujours trié : c'est le cas d'arrêt.",
             "A single element is always sorted: this is the base case."),
           E("Il y a plusieurs éléments : on va couper en deux.", "There are several elements: we will split in two."),
           gauche, >=, droite))
    {
        SORTIR(E("On revient à l'appel précédent, sans rien modifier.",
                 "We go back to the previous call, without changing anything."),
               return;);
    }

    DECL(Indice, E("La première moitié s'arrête à la case {0}.", "The first half ends at slot {0}.", {t.s(milieu)}),
         int, milieu, (gauche + droite) / 2);
    APPEL(E("On appelle triFusion sur la moitié gauche. L'appel en cours attend.",
            "We call triFusion on the left half. The current call waits."),
          E("Les cases {0} à {1} sont triées.", "Slots {0} to {1} are sorted.", {t.s(gauche), t.s(milieu)}),
          triFusion(gauche, milieu););
    APPEL(E("Même chose pour la moitié droite.", "Same thing for the right half."),
          E("Les cases {0} à {1} sont triées.", "Slots {0} to {1} are sorted.", {t.s(milieu + 1), t.s(droite)}),
          triFusion(milieu + 1, droite););
    APPEL(E("Il reste à fusionner les deux moitiés triées.", "The two sorted halves now have to be merged."),
          E("Les cases {0} à {1} sont triées.", "Slots {0} to {1} are sorted.", {t.s(gauche), t.s(droite)}),
          fusionner(gauche, milieu, droite););
}

void TriFusion::fusionner(Traceur& t, int gauche, int milieu, int droite)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);

    Traceur::Cadre cadre(t, "fusionner(" + t.s(gauche) + ", " + t.s(milieu) + ", " + t.s(droite) + ")");
    OBSERVER(Valeur, gauche);
    OBSERVER(Indice, milieu);
    OBSERVER(Indice, droite);

    for (int k = 0; k < static_cast<int>(elements.size()); k++)
    {
        if (k < gauche || k > droite)
            t.marquer(k, EtatVisuel::Attenue);
        else
            t.demarquer(k);
    }

    t.pas("void fusionner(int gauche, int milieu, int droite)",
          E("Les deux moitiés sont triées : leur plus petit élément est toujours au début.",
            "Both halves are sorted: their smallest element is always at the front."));

    DECL_VIDE(E("Le résultat est construit à part, pour ne pas écraser des valeurs encore utiles.",
                "The result is built separately, so that values still needed are not overwritten."),
              copie, std::vector<int>);
    DECL(Indice, E("i parcourt la moitié gauche.", "i walks through the left half."), int, i, gauche);
    DECL(Indice, E("j parcourt la moitié droite.", "j walks through the right half."), int, j, milieu + 1);

    while (TEST(E("Il reste des éléments des deux côtés.", "There are elements left on both sides."),
                E("Une des deux moitiés est épuisée.", "One of the halves is used up."),
                i <= milieu && j <= droite))
    {
        if (SI(E("{0} est le plus petit des deux.", "{0} is the smaller of the two.", {t.s(elements[i])}),
               E("{0} est le plus petit des deux.", "{0} is the smaller of the two.", {t.s(elements[j])}),
               elements[i], <=, elements[j]))
        {
            t.rang(1);
            INSTR(E("On prend {0} à gauche, puis i avance.", "We take {0} from the left, then i moves on.",
                    {t.s(copie.back())}),
                  copie.push_back(elements[i++]););
        }
        else
        {
            t.rang(1);
            INSTR(E("On prend {0} à droite, puis j avance.", "We take {0} from the right, then j moves on.",
                    {t.s(copie.back())}),
                  copie.push_back(elements[j++]););
        }
    }

    while (SI(E("Il reste {0} à gauche.", "{0} is left on the left side.", {t.s(elements[i])}),
              E("Plus rien à gauche.", "Nothing left on the left side."), i, <=, milieu))
    {
        t.rang(2);
        INSTR(E("On ajoute {0} : il est plus grand que tout ce qui est déjà pris.",
                "We add {0}: it is larger than everything already taken.", {t.s(copie.back())}),
              copie.push_back(elements[i++]););
    }

    while (SI(E("Il reste {0} à droite.", "{0} is left on the right side.", {t.s(elements[j])}),
              E("Plus rien à droite.", "Nothing left on the right side."), j, <=, droite))
    {
        t.rang(2);
        INSTR(E("On ajoute {0} : il est plus grand que tout ce qui est déjà pris.",
                "We add {0}: it is larger than everything already taken.", {t.s(copie.back())}),
              copie.push_back(elements[j++]););
    }

    {
        POUR(Valeur, k, k = 0, k <= droite - gauche, k++,
             E("On recopie l'élément n° {0} de copie.", "We copy back element no. {0} of copie.", {t.s(k)}),
             E("Tout est recopié.", "Everything has been copied back."))
        {
            INSTR(E("La case {0} reçoit {1}.", "Slot {0} receives {1}.",
                    {t.s(gauche + k), t.s(elements[gauche + k])}),
                  elements[gauche + k] = copie[k];);
        }
    }

    for (int k = gauche; k <= droite; k++)
        t.marquer(k, EtatVisuel::Trouve);
}

// ==========================================
// QUICK SORT
// ==========================================

const char* TriRapide::source() const
{
    return R"(
void triRapide(int bas, int haut)
{
    if (bas >= haut)
        return;

    int pivot = elements[haut];
    int i = bas;

    // Les plus petits que le pivot à gauche|Smaller ones to the left
    for (int j = bas; j < haut; j++)
    {
        if (elements[j] < pivot)
        {
            std::swap(elements[i], elements[j]);
            i++;
        }
    }

    // Le pivot entre les deux parties|The pivot in between
    std::swap(elements[i], elements[haut]);

    triRapide(bas, i - 1);
    triRapide(i + 1, haut);
}
)";
}

void TriRapide::derouler(Traceur& t)
{
    triRapide(t, 0, AccesInterne::taille(tableau) - 1);
}

void TriRapide::triRapide(Traceur& t, int bas, int haut)
{
    std::vector<int>& elements = AccesInterne::elements(tableau);

    Traceur::Cadre cadre(t, "triRapide(" + t.s(bas) + ", " + t.s(haut) + ")");
    OBSERVER(Indice, bas);
    OBSERVER(Indice, haut);

    auto triRapide = [&](int b, int h) { this->triRapide(t, b, h); };

    t.pas("void triRapide(int bas, int haut)",
          bas > haut ? E("La zone à trier est vide.", "The area to sort is empty.")
                     : E("Trier les cases {0} à {1}.", "Sort slots {0} to {1}.", {t.s(bas), t.s(haut)}));

    if (bas == haut)
        t.marquer(bas, EtatVisuel::Trouve);

    if (SI(E("Zéro ou un élément : c'est déjà trié. C'est le cas d'arrêt.",
             "Zero or one element: already sorted. This is the base case."),
           E("Il y a plusieurs éléments à trier.", "There are several elements to sort."), bas, >=, haut))
    {
        SORTIR(E("On revient à l'appel précédent.", "We go back to the previous call."), return;);
    }

    DECL(Valeur, E("Le dernier élément, {0}, sert de pivot : on va comparer les autres à lui.",
                   "The last element, {0}, is the pivot: the others will be compared with it.", {t.s(pivot)}),
         int, pivot, elements[haut]);
    DECL(Indice, E("i marque la place du prochain élément plus petit que le pivot.",
                   "i marks the place of the next element smaller than the pivot."),
         int, i, bas);

    {
        POUR(Indice, j, j = bas, j < haut, j++,
             E("On examine la case {0}.", "We examine slot {0}.", {t.s(j)}),
             E("Tous les éléments ont été comparés au pivot.", "Every element has been compared with the pivot."))
        {
            if (SI(E("{0} est plus petit que le pivot {1} : il va à gauche.",
                     "{0} is smaller than the pivot {1}: it goes left.", {t.s(elements[j]), t.s(pivot)}),
                   E("{0} n'est pas plus petit que le pivot {1} : il reste à droite.",
                     "{0} is not smaller than the pivot {1}: it stays right.", {t.s(elements[j]), t.s(pivot)}),
                   elements[j], <, pivot))
            {
                INSTR(i == j ? E("i et j désignent la même case : l'échange ne change rien ici.",
                                 "i and j are the same slot: the swap changes nothing here.")
                             : E("{0} rejoint la partie gauche, dans la case {1}.",
                                 "{0} joins the left part, in slot {1}.", {t.s(elements[i]), t.s(i)}),
                      std::swap(elements[i], elements[j]););
                INSTR(E("La partie gauche a grandi d'une case.", "The left part has grown by one slot."), i++;);
            }
        }
    }

    INSTR(E("Le pivot {0} prend la case {1}. À gauche, tout est plus petit ; à droite, rien ne l'est : il est à sa place définitive.",
            "The pivot {0} takes slot {1}. Everything on the left is smaller, nothing on the right is: it is in its final place.",
            {t.s(pivot), t.s(i)}),
          std::swap(elements[i], elements[haut]););
    t.marquer(i, EtatVisuel::Trouve);

    APPEL(E("On trie la partie gauche avec le même algorithme.", "We sort the left part with the same algorithm."),
          E("La partie gauche est triée.", "The left part is sorted."), triRapide(bas, i - 1););
    APPEL(E("On trie la partie droite.", "We sort the right part."),
          E("La partie droite est triée.", "The right part is sorted."), triRapide(i + 1, haut););
}
