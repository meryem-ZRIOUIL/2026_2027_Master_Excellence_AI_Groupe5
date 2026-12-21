#include "dataviz/algorithms/Algorithme.h"

void Algorithme::ajouter(TypeEtape type, const Instantane& etat, Surbrillance surbrillance,
                         const std::string& cle, std::vector<std::string> arguments,
                         TypeMessage typeMessage, float poids)
{
    EtapeAnimation etape;
    etape.type = type;
    etape.etat = etat;
    etape.surbrillance = std::move(surbrillance);
    etape.message = {cle, std::move(arguments), typeMessage};
    etape.poids = poids;
    etapes.push_back(std::move(etape));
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

std::string joindreValeurs(const std::vector<int>& valeurs, const std::string& separateur)
{
    std::string resultat;

    for (std::size_t i = 0; i < valeurs.size(); i++)
    {
        if (i > 0)
            resultat += separateur;
        resultat += std::to_string(valeurs[i]);
    }

    return resultat;
}
