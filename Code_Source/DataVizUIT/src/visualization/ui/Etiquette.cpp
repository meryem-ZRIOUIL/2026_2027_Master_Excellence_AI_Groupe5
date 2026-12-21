#include "dataviz/visualization/ui/Etiquette.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/Text.hpp>

Etiquette::Etiquette(const sf::Font& police, const Traduction& traduction, std::string cle,
                     unsigned int tailleTexte, sf::Color couleur)
    : police(police), traduction(traduction), cle(std::move(cle)),
      tailleTexte(tailleTexte), couleur(couleur)
{
}

void Etiquette::setPosition(sf::Vector2f nouvellePosition)
{
    position = nouvellePosition;
}

void Etiquette::setLargeurMax(float largeur)
{
    largeurMax = largeur;
}

float Etiquette::hauteur() const
{
    sf::String texte = traduction.texte(cle);

    if (largeurMax > 0.f)
        texte = couperLignes(police, texte, tailleTexte, largeurMax);

    std::size_t lignes = 1;

    for (char32_t c : texte)
    {
        if (c == U'\n')
            lignes++;
    }

    return static_cast<float>(lignes) * police.getLineSpacing(tailleTexte);
}

void Etiquette::gererEvenement(const sf::Event&)
{
}

void Etiquette::dessiner(sf::RenderTarget& cible) const
{
    sf::String contenu = traduction.texte(cle);

    if (largeurMax > 0.f)
        contenu = couperLignes(police, contenu, tailleTexte, largeurMax);

    sf::Text texte(police, contenu, tailleTexte);
    texte.setFillColor(couleur);
    texte.setPosition(position);
    cible.draw(texte);
}

sf::String Etiquette::couperLignes(const sf::Font& police, const sf::String& texte,
                                   unsigned int taille, float largeurMax)
{
    return Dessin::couperLignes(police, texte, taille, largeurMax);
}
