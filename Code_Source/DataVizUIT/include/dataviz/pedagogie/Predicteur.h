#pragma once

#include "dataviz/animation/EtapeAnimation.h"

#include <map>
#include <optional>
#include <string>
#include <utility>

enum class TypeQuestion
{
    Condition,      // will this condition be true or false?
    LigneSuivante,  // which line runs next? (click on the code)
    Cible           // where will this variable point? (click on the drawing)
};

struct Question
{
    TypeQuestion type;
    std::string sujet;              // the condition, or the variable
    int ligneConcernee = -1;        // line the question is about
    bool reponseBool = false;
    int reponseLigne = -1;
    std::optional<int> reponseCible;    // nullopt means nullptr
    int essais = 0;                 // wrong answers so far
};

// Turns the trace into questions about the step that comes next. The answers
// come from the execution itself, so no question is written by hand and none
// can be wrong. A kind of question stops being asked about a line once it has
// been answered correctly twice.
class Predicteur
{
private:
    std::map<std::pair<TypeQuestion, int>, int> maitrise;
    int depuisDerniere = 0;     // steps shown since the last question
    int justes = 0;
    int posees = 0;

public:
    void recommencer();

    // Question to ask before showing `suivante`, if any.
    std::optional<Question> proposer(const EtapeAnimation& courante, const EtapeAnimation& suivante);

    // Counts the answer: right at the first try, or not.
    void noter(const Question& question, bool reussie);

    int getJustes() const;
    int getPosees() const;
};
