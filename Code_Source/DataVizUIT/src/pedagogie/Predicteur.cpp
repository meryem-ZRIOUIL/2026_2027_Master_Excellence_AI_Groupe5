#include "dataviz/pedagogie/Predicteur.h"

#include "dataviz/pedagogie/CodeSource.h"

namespace
{
    constexpr int REUSSITES_SUFFISANTES = 2;

    // Variable designating an element that this line assigns, if any.
    const VariableVue* designationAffectee(const EtatProgramme& programme)
    {
        const std::string instruction = CodeSource::normaliser(programme.instruction);

        for (const VariableVue& v : programme.variables)
        {
            const bool designe = v.genre == GenreVariable::Noeud || v.genre == GenreVariable::Sommet;

            // A node being created is not on screen yet: it cannot be pointed at.
            if (designe && programme.instruction.find("new ") == std::string::npos && instruction.compare(0, v.nom.size() + 1, v.nom + "=") == 0)
                return &v;
        }

        return nullptr;
    }
}

void Predicteur::recommencer()
{
    maitrise.clear();
    depuisDerniere = 0;
    justes = 0;
    posees = 0;
}

std::optional<Question> Predicteur::proposer(const EtapeAnimation& courante, const EtapeAnimation& suivante)
{
    depuisDerniere++;

    // Never two questions in a row: the student needs to see the effect.
    if (!courante.programme || !suivante.programme || depuisDerniere < 2)
        return std::nullopt;

    const EtatProgramme& ici = *courante.programme;
    const EtatProgramme& apres = *suivante.programme;
    Question question{};

    if (apres.condition)
    {
        question.type = TypeQuestion::Condition;
        question.sujet = apres.condition->expression;
        question.ligneConcernee = apres.ligne;
        question.reponseBool = apres.condition->resultat;
    }
    else if (const VariableVue* v = designationAffectee(apres))
    {
        question.type = TypeQuestion::Cible;
        question.sujet = v->nom;
        question.ligneConcernee = apres.ligne;
        question.reponseCible = v->cible;
    }
    else if (ici.condition && apres.ligne != ici.ligne)
    {
        question.type = TypeQuestion::LigneSuivante;
        question.ligneConcernee = ici.ligne;
        question.reponseLigne = apres.ligne;
    }
    else
    {
        return std::nullopt;
    }

    if (maitrise[{question.type, question.ligneConcernee}] >= REUSSITES_SUFFISANTES)
        return std::nullopt;

    depuisDerniere = 0;
    return question;
}

void Predicteur::noter(const Question& question, bool reussie)
{
    posees++;

    if (reussie)
    {
        justes++;
        maitrise[{question.type, question.ligneConcernee}]++;
    }
}

int Predicteur::getJustes() const
{
    return justes;
}

int Predicteur::getPosees() const
{
    return posees;
}
