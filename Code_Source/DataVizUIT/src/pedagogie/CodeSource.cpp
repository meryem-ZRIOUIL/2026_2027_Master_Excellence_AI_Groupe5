#include "dataviz/pedagogie/CodeSource.h"

#include <algorithm>
#include <cctype>
#include <sstream>

CodeSource::CodeSource(const std::string& texte)
{
    std::istringstream flux(texte);
    std::string ligne;

    while (std::getline(flux, ligne))
    {
        if (!ligne.empty() && ligne.back() == '\r')
            ligne.pop_back();

        // Raw strings start with a line break.
        if (lignes.empty() && ligne.empty())
            continue;

        LigneCode l;
        l.texte = ligne;

        const std::size_t debut = ligne.find("//");

        if (debut != std::string::npos)
        {
            l.commentaire = true;
            const std::size_t barre = ligne.find('|');

            if (barre != std::string::npos)
            {
                l.texte = ligne.substr(0, barre);
                l.commentaireAnglais = ligne.substr(0, debut) + "// " + ligne.substr(barre + 1);
            }
        }
        else
        {
            l.normalise = normaliser(ligne);
        }

        lignes.push_back(l);
    }

    while (!lignes.empty() && !lignes.back().commentaire && lignes.back().normalise.empty())
        lignes.pop_back();
}

const std::vector<LigneCode>& CodeSource::getLignes() const
{
    return lignes;
}

bool CodeSource::estVide() const
{
    return lignes.empty();
}

std::vector<int> CodeSource::chercher(const std::vector<std::string>& formes) const
{
    std::vector<int> trouvees;

    for (std::size_t i = 0; i < lignes.size(); i++)
    {
        if (!lignes[i].normalise.empty() &&
            std::find(formes.begin(), formes.end(), lignes[i].normalise) != formes.end())
            trouvees.push_back(static_cast<int>(i));
    }

    return trouvees;
}

std::string CodeSource::normaliser(const std::string& code)
{
    std::string resultat;

    for (char c : code)
    {
        if (!std::isspace(static_cast<unsigned char>(c)))
            resultat += c;
    }

    return resultat;
}
