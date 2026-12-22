#include "dataviz/visualization/ui/BoiteDialogue.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/RectangleShape.hpp>

#include <algorithm>

namespace
{
    constexpr float LARGEUR = 400.f;
    constexpr float HAUTEUR_CHAMP = 36.f;
    constexpr float ESPACE_CHAMP = 56.f;     // label + field + gap
}

BoiteDialogue::BoiteDialogue(const Polices& polices, const Traduction& traduction)
    : polices(polices), traduction(traduction)
{
    boutonOk = std::make_unique<Bouton>(polices.texte, traduction, "bouton.valider",
                                        [this]() { valider(); }, StyleBouton::Primaire);
    boutonAnnuler = std::make_unique<Bouton>(polices.texte, traduction, "bouton.annuler",
                                             [this]() { fermer(); });
}

void BoiteDialogue::ouvrir(std::string cleDuTitre, std::vector<std::string> argumentsDuTitre,
                           const std::vector<ChampDialogue>& definitions,
                           std::function<void(const std::vector<int>&)> surValidation)
{
    cleTitre = std::move(cleDuTitre);
    argumentsTitre = std::move(argumentsDuTitre);
    auValidation = std::move(surValidation);

    champs.clear();

    for (const ChampDialogue& definition : definitions)
    {
        auto champ = std::make_unique<ChampTexte>(polices.texte, traduction, definition.cleLibelle,
                                                  definition.cleExemple);
        champ->setContenu(definition.valeurParDefaut);
        champ->setActionEntree([this]() { valider(); });
        champs.push_back(std::move(champ));
    }

    if (!champs.empty())
        champs.front()->setFocus(true);

    ouvert = true;
    age = 0.f;
    erreurChampManquant = false;
    validationDemandee = false;
    disposer();
}

void BoiteDialogue::fermer()
{
    ouvert = false;
    champs.clear();
    auValidation = nullptr;
}

bool BoiteDialogue::estOuvert() const
{
    return ouvert;
}

void BoiteDialogue::setTailleFenetre(sf::Vector2f taille)
{
    tailleFenetre = taille;

    if (ouvert)
        disposer();
}

void BoiteDialogue::disposer()
{
    const float hauteur = 112.f + static_cast<float>(champs.size()) * ESPACE_CHAMP + 40.f;
    rect = sf::FloatRect({(tailleFenetre.x - LARGEUR) / 2.f, std::max(20.f, (tailleFenetre.y - hauteur) / 2.f - 20.f)},
                         {LARGEUR, hauteur});

    float y = rect.position.y + 92.f;
    const float largeurChamp = LARGEUR - 56.f;

    for (auto& champ : champs)
    {
        champ->setRect({{rect.position.x + 28.f, y}, {largeurChamp, HAUTEUR_CHAMP}});
        y += ESPACE_CHAMP;
    }

    const float yBoutons = rect.position.y + rect.size.y - 62.f;
    const float largeurBouton = (LARGEUR - 56.f - 12.f) / 2.f;
    boutonAnnuler->setRect({{rect.position.x + 28.f, yBoutons}, {largeurBouton, 38.f}});
    boutonOk->setRect({{rect.position.x + 28.f + largeurBouton + 12.f, yBoutons}, {largeurBouton, 38.f}});
}

void BoiteDialogue::valider()
{
    // Runs after the current event is fully handled: validating closes the
    // dialog, which must not happen while one of its fields is still running.
    validationDemandee = true;
}

void BoiteDialogue::executerValidation()
{
    std::vector<int> valeurs;

    for (const auto& champ : champs)
    {
        const auto valeur = champ->getValeur();

        if (!valeur)
        {
            erreurChampManquant = true;
            return;
        }

        valeurs.push_back(*valeur);
    }

    auto action = auValidation;
    fermer();

    if (action)
        action(valeurs);
}

void BoiteDialogue::gererEvenement(const sf::Event& evenement)
{
    if (!ouvert)
        return;

    if (const auto* touche = evenement.getIf<sf::Event::KeyPressed>())
    {
        if (touche->code == sf::Keyboard::Key::Escape)
        {
            fermer();
            return;
        }

        if (touche->code == sf::Keyboard::Key::Tab && !champs.empty())
        {
            std::size_t courant = 0;

            for (std::size_t i = 0; i < champs.size(); i++)
            {
                if (champs[i]->aFocus())
                    courant = i;
                champs[i]->setFocus(false);
            }

            champs[(courant + 1) % champs.size()]->setFocus(true);
            return;
        }
    }

    // Clicking outside the window is ignored (it is modal).
    for (auto& champ : champs)
        champ->gererEvenement(evenement);

    if (const auto* saisie = evenement.getIf<sf::Event::TextEntered>())
    {
        (void)saisie;
        erreurChampManquant = false;
    }

    boutonOk->gererEvenement(evenement);
    boutonAnnuler->gererEvenement(evenement);

    if (validationDemandee)
    {
        validationDemandee = false;

        if (ouvert)
            executerValidation();
    }
}

void BoiteDialogue::mettreAJour(float dt)
{
    if (ouvert)
        age += dt;
}

void BoiteDialogue::dessiner(sf::RenderTarget& cible) const
{
    if (!ouvert)
        return;

    const float apparition = std::min(1.f, age / 0.15f);

    sf::RectangleShape voile(tailleFenetre);
    voile.setFillColor(Dessin::avecAlpha(Theme::voile, apparition));
    cible.draw(voile);

    const float echelle = 0.94f + 0.06f * apparition;
    const sf::Vector2f centre = rect.position + rect.size / 2.f;
    const sf::FloatRect fond(centre - rect.size * echelle / 2.f, rect.size * echelle);

    Dessin::lueurRect(cible, fond, 14.f, Theme::cyan, 0.7f * apparition, 22.f);
    Dessin::rectDegrade(cible, fond, 14.f, Dessin::avecAlpha(Theme::popupHaut, apparition),
                        Dessin::avecAlpha(Theme::popupBas, apparition),
                        Dessin::avecAlpha(Theme::estClair() ? Theme::elementBordure : Theme::cyan, 0.75f * apparition),
                        Theme::estClair() ? 1.f : 1.5f);

    // Neon header strip
    Dessin::rectArrondi(cible, {{fond.position.x + 28.f, fond.position.y + 24.f}, {4.f, 28.f}}, 2.f, Theme::cyan);

    Dessin::texteGauche(cible, polices.titre, traduction.formater(cleTitre, argumentsTitre), 17,
                        {fond.position.x + 44.f, fond.position.y + 38.f}, Dessin::avecAlpha(Theme::texte, apparition));

    Dessin::ligne(cible, {fond.position.x + 28.f, fond.position.y + 70.f},
                  {fond.position.x + fond.size.x - 28.f, fond.position.y + 70.f}, 1.f,
                  Dessin::avecAlpha(Theme::bordure, apparition));

    for (const auto& champ : champs)
        champ->dessiner(cible);

    if (erreurChampManquant)
    {
        Dessin::texteGauche(cible, polices.texte, traduction.texte("dialogue.champsManquants"), 12,
                            {fond.position.x + 28.f, fond.position.y + fond.size.y - 76.f}, Theme::rouge);
    }

    boutonAnnuler->dessiner(cible);
    boutonOk->dessiner(cible);
}
