#include "dataviz/algorithms/Algorithme.h"

#include "dataviz/pedagogie/Traceur.h"

#include <functional>

void Algorithme::executer()
{
    code = CodeSource(source());

    if (!verifier())
        return;

    const Traceur* traceur = nullptr;
    Traceur t(code, [&]() { return capturer(*traceur); });
    traceur = &t;

    preparer(t);
    derouler(t);

    erreursTrace = t.getErreurs();
    etapes = t.prendreEtapes();

    if (!etapes.empty())
        etapes.back().message.type = issue;
}

const CodeSource& Algorithme::getCode() const
{
    return code;
}

const std::vector<EtapeAnimation>& Algorithme::obtenirEtapes() const
{
    return etapes;
}

std::vector<EtapeAnimation> Algorithme::prendreEtapes()
{
    return std::move(etapes);
}

bool Algorithme::aErreur() const
{
    return !cleErreur.empty();
}

const std::string& Algorithme::getCleErreur() const
{
    return cleErreur;
}

const std::vector<int>& Algorithme::getResultat() const
{
    return resultat;
}

int Algorithme::getRetour() const
{
    return retour;
}

const std::vector<std::string>& Algorithme::getErreursTrace() const
{
    return erreursTrace;
}
