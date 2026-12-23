#pragma once

#include "dataviz/animation/EtapeAnimation.h"
#include "dataviz/pedagogie/CodeSource.h"
#include "dataviz/structures/NoeudArbre.h"
#include "dataviz/structures/NoeudListe.h"

#include <climits>
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <utility>
#include <vector>

struct Voisin
{
    int sommet;
    int poids;
};

inline constexpr int INFINI = INT_MAX;

// Explanation in both languages.
inline TexteBilingue E(std::string francais, std::string anglais, std::vector<std::string> arguments = {})
{
    return {std::move(francais), std::move(anglais), std::move(arguments)};
}

// Records what a program does while it really runs.
//
// Traced operations are ordinary C++ written with the macros below. Each one
// executes its statement AND hands the literal text of that statement to the
// tracer, which looks it up in the displayed listing. The highlighted line is
// therefore the code that ran, not a line number kept in step by hand: if the
// two ever differ, the tracer reports an error and the tests fail.
class Traceur
{
public:
    using Capture = std::function<Instantane()>;
    using Genre = GenreVariable;

    // Keeps a variable visible to the student until the end of its scope.
    class Garde
    {
    private:
        Traceur& traceur;

    public:
        template <typename T>
        Garde(Traceur& traceur, const char* nom, Genre genre, T& variable)
            : traceur(traceur)
        {
            Traceur* t = &traceur;
            T* v = &variable;
            traceur.observees.push_back({nom, genreDe(variable, genre), traceur.cadreCourant(),
                                         [t, v]() { return t->s(*v); },
                                         [t, v, genre]() { return t->cleDe(*v, genre); }});
        }

        ~Garde() { traceur.observees.pop_back(); }
        Garde(const Garde&) = delete;
        Garde& operator=(const Garde&) = delete;
    };

    // One function call: its own variables, one more line in the call stack.
    class Cadre
    {
    private:
        Traceur& traceur;

    public:
        Cadre(Traceur& traceur, std::string appel);
        ~Cadre();
        Cadre(const Cadre&) = delete;
        Cadre& operator=(const Cadre&) = delete;
    };

    Traceur(const CodeSource& code, Capture capture);

    // ---- recording (called by the macros) ----
    void pas(const std::string& instruction, TexteBilingue explication);
    bool comparer(const char* gauche, const char* operateur, const char* droite,
                  const std::string& valeurGauche, const std::string& valeurDroite, bool resultat);
    bool tester(const char* expression, bool resultat);
    bool entete(const std::string& texte, const char* condition, bool resultat);
    bool tour(const std::string& texte, TexteBilingue explication);
    bool expliquer(TexteBilingue explication);      // completes the last step, returns true

    // ---- annotations that are not part of the program ----
    void rang(int n);                               // which identical line runs next (1 = first)
    void marquer(int cle, EtatVisuel etat);         // stays until changed
    void demarquer(int cle);
    void etiqueter(int cle, const std::string& texte);
    void relier(int source, int destination);
    void delier(int source, int destination);
    void enregistrer(const void* noeud, int cle);   // node that existed before the operation
    void oublier(const void* noeud);                // about to be deleted

    // ---- text of a value ----
    std::string s(int valeur) const;
    std::string s(std::size_t valeur) const;
    std::string s(bool valeur) const;
    std::string s(std::nullptr_t) const;
    std::string s(const NoeudListe* noeud) const;
    std::string s(const NoeudArbre* noeud) const;
    std::string s(const Voisin& voisin) const;
    std::string s(const std::vector<int>& valeurs) const;
    std::string s(const std::set<int>& valeurs) const;
    std::string s(const std::map<int, int>& valeurs) const;
    std::string s(std::queue<int> file) const;
    std::string s(std::queue<NoeudArbre*> file) const;
    std::string s(std::stack<int> pile) const;

    // Nodes known to the tracer, in order of appearance, freed ones excluded.
    const std::vector<const void*>& getNoeuds() const;
    std::optional<int> cleConnue(const void* noeud) const;

    std::vector<EtapeAnimation> prendreEtapes();
    const std::vector<std::string>& getErreurs() const;

private:
    struct Observee
    {
        std::string nom;
        Genre genre;
        int cadre;
        std::function<std::string()> lire;
        std::function<std::optional<int>()> cle;
    };

    struct Appel
    {
        int numero;
        std::string texte;
    };

    const CodeSource& code;
    Capture capture;
    std::vector<EtapeAnimation> etapes;
    std::vector<std::string> erreurs;
    std::vector<Observee> observees;
    std::vector<Appel> appels;
    std::map<int, std::vector<VariableVue>> dernieresVariables;    // by call, to spot changes
    int prochainAppel = 1;
    int rangDemande = 0;
    int prochaineCle = 0;

    std::map<const void*, int> cles;
    std::vector<const void*> noeuds;
    std::set<const void*> liberes;
    Surbrillance durable;

    int cadreCourant() const;
    void enregistrerEtape(const std::vector<std::string>& formes, const std::string& instruction,
                          TexteBilingue explication, std::optional<ConditionVue> condition);
    void surligner(Surbrillance& surbrillance, const std::string& instruction, bool condition);
    std::optional<int> evaluerIndice(const std::string& expression) const;
    const Observee* trouver(const std::string& nom) const;
    std::string substituer(const std::string& expression) const;

    template <typename N>
    std::optional<int> cleNoeud(N* noeud);
    int nouvelleCle(const NoeudListe* noeud);
    int nouvelleCle(const NoeudArbre* noeud);

    std::optional<int> cleDe(int valeur, Genre genre) const;
    std::optional<int> cleDe(const Voisin& voisin, Genre genre) const;
    std::optional<int> cleDe(NoeudListe* noeud, Genre genre);
    std::optional<int> cleDe(NoeudArbre* noeud, Genre genre);
    template <typename T>
    std::optional<int> cleDe(const T&, Genre) const { return std::nullopt; }

    static Genre genreDe(NoeudListe*, Genre) { return Genre::Noeud; }
    static Genre genreDe(NoeudArbre*, Genre) { return Genre::Noeud; }
    template <typename T>
    static Genre genreDe(const T&, Genre genre) { return genre; }
};

// ------------------------------------------------------------------
// Vocabulary of traced operations. They all expect a Traceur named `t`.
// Explanations are evaluated after the statement, so they see its effect.
// ------------------------------------------------------------------
#define DV_COLLER2(a, b) a##b
#define DV_COLLER(a, b) DV_COLLER2(a, b)

#define OBSERVER(genre, var) Traceur::Garde DV_COLLER(garde_, var)(t, #var, Traceur::Genre::genre, var)

// A statement
#define INSTR(explication, ...) __VA_ARGS__ t.pas(#__VA_ARGS__, explication)

// type var = expression;
#define DECL(genre, explication, type, var, ...) \
    type var = __VA_ARGS__;                      \
    OBSERVER(genre, var);                        \
    t.pas(#type " " #var " = " #__VA_ARGS__ ";", explication)

// type var;
#define DECL_VIDE(explication, var, ...) \
    __VA_ARGS__ var;                     \
    OBSERVER(Valeur, var);               \
    t.pas(#__VA_ARGS__ " " #var ";", explication)

// a op b, inside an if or a while
#define SI(siVrai, siFaux, a, op, b)                                       \
    (t.comparer(#a, #op, #b, t.s(a), t.s(b), ((a) op (b))) ? t.expliquer(siVrai) \
                                                           : !t.expliquer(siFaux))

// any other condition
#define TEST(siVrai, siFaux, ...) \
    (t.tester(#__VA_ARGS__, static_cast<bool>(__VA_ARGS__)) ? t.expliquer(siVrai) : !t.expliquer(siFaux))

// for (int init; condition; pas)
#define POUR(genre, var, init, condition, suite, siVrai, siFaux)                            \
    int var = 0;                                                                            \
    OBSERVER(genre, var);                                                                   \
    for (init; (t.entete("for (int " #init "; " #condition "; " #suite ")", #condition,     \
                         (condition))                                                       \
                    ? t.expliquer(siVrai)                                                   \
                    : !t.expliquer(siFaux));                                                \
         suite)

// for (type var : ensemble)
#define POUR_CHAQUE(genre, explication, type, var, ensemble)                       \
    for (type var : ensemble)                                                      \
        if (Traceur::Garde garde(t, #var, Traceur::Genre::genre, var);             \
            t.tour("for (" #type " " #var " : " #ensemble ")", explication))

// return ...; or break;  Not wrapped in the usual do/while: a break would
// leave that loop instead of the traced one.
#define SORTIR(explication, ...)              \
    {                                         \
        t.pas(#__VA_ARGS__, explication);     \
        __VA_ARGS__                           \
    }

// A statement containing a traced call: shown when it is called, and again
// when the call has returned and its result has been used.
#define APPEL(avant, apres, ...)      \
    t.pas(#__VA_ARGS__, avant);       \
    __VA_ARGS__                       \
    t.pas(#__VA_ARGS__, apres)

#define DECL_APPEL(genre, avant, apres, type, var, ...)        \
    t.pas(#type " " #var " = " #__VA_ARGS__ ";", avant);       \
    type var = __VA_ARGS__;                                    \
    OBSERVER(genre, var);                                      \
    t.pas(#type " " #var " = " #__VA_ARGS__ ";", apres)
