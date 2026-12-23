#pragma once

#include <string>
#include <vector>

struct LigneCode
{
    std::string texte;          // as displayed (French for comments)
    std::string commentaireAnglais;     // only for comment lines
    std::string normalise;      // without spaces, used to recognise executed code
    bool commentaire = false;
};

// Listing shown to the student. A comment line may carry both languages:
//     // Chercher la place|Find the place
class CodeSource
{
private:
    std::vector<LigneCode> lignes;

public:
    CodeSource() = default;
    explicit CodeSource(const std::string& texte);

    const std::vector<LigneCode>& getLignes() const;
    bool estVide() const;

    // Lines whose code is exactly one of `formes` (already normalised).
    std::vector<int> chercher(const std::vector<std::string>& formes) const;

    static std::string normaliser(const std::string& code);
};
