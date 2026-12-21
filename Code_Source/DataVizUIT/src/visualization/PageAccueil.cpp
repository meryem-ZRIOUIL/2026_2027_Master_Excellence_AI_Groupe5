#include "dataviz/visualization/PageAccueil.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace
{
    constexpr int NOMBRE_PARTICULES = 70;
    constexpr float PORTEE_LIEN = 150.f;

    float aleatoire(float minimum, float maximum)
    {
        return minimum + (maximum - minimum) * static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
    }
}

PageAccueil::PageAccueil(const Polices& polices, Traduction& traduction)
    : polices(polices), traduction(traduction)
{
    std::srand(7);

    const struct
    {
        TypeStructure type;
        const char* nom;
        const char* description;
        const char* algorithmes;
        sf::Color accent;
    } definitions[] = {
        {TypeStructure::Array, "onglet.array", "carte.array.desc", "carte.array.algos", Theme::cyan},
        {TypeStructure::LinkedList, "onglet.liste", "carte.liste.desc", "carte.liste.algos", Theme::violet},
        {TypeStructure::Stack, "onglet.pile", "carte.pile.desc", "carte.pile.algos", Theme::magenta},
        {TypeStructure::Queue, "onglet.file", "carte.file.desc", "carte.file.algos", Theme::ambre},
        {TypeStructure::BinarySearchTree, "onglet.arbre", "carte.arbre.desc", "carte.arbre.algos", Theme::vert},
        {TypeStructure::Graph, "onglet.graphe", "carte.graphe.desc", "carte.graphe.algos", sf::Color(90, 160, 255)},
    };

    for (const auto& d : definitions)
        cartes.push_back({d.type, {}, d.nom, d.description, d.algorithmes, d.accent});

    boutonLangue = std::make_unique<Bouton>(polices.texte, traduction, "langue.bouton",
                                            [this]() { this->traduction.basculer(); });
    boutonLangue->setTailleTexte(13);

    boutonGuide = std::make_unique<Bouton>(polices.texte, traduction, "accueil.guide",
                                           [this]() { guideOuvert = true; });
    boutonGuide->setTailleTexte(13);

    boutonQuitter = std::make_unique<Bouton>(polices.texte, traduction, "accueil.quitter",
                                             [this]() { if (surQuitter) surQuitter(); }, StyleBouton::Danger);
    boutonQuitter->setTailleTexte(13);
}

void PageAccueil::setTaille(sf::Vector2f nouvelleTaille)
{
    taille = nouvelleTaille;

    if (particules.empty())
    {
        for (int i = 0; i < NOMBRE_PARTICULES; i++)
        {
            particules.push_back({{aleatoire(0.f, taille.x), aleatoire(0.f, taille.y)},
                                  {aleatoire(-14.f, 14.f), aleatoire(-10.f, 10.f)},
                                  aleatoire(1.5f, 3.2f), aleatoire(0.f, 6.28f)});
        }
    }

    disposer();
}

void PageAccueil::setSurChoix(std::function<void(TypeStructure)> action)
{
    surChoix = std::move(action);
}

void PageAccueil::setSurQuitter(std::function<void()> action)
{
    surQuitter = std::move(action);
}

void PageAccueil::reinitialiser()
{
    age = 0.f;
    guideOuvert = false;
}

void PageAccueil::disposer()
{
    constexpr int colonnes = 3;
    constexpr float espace = 22.f;
    const float margeX = std::clamp(taille.x * 0.1f, 60.f, 150.f);
    const float debutY = 292.f;
    const float disponible = taille.y - debutY - 86.f;
    const float hauteurCarte = std::clamp((disponible - espace) / 2.f, 128.f, 176.f);
    const float largeurCarte = (taille.x - 2.f * margeX - (colonnes - 1) * espace) / colonnes;

    for (std::size_t i = 0; i < cartes.size(); i++)
    {
        const int colonne = static_cast<int>(i) % colonnes;
        const int ligne = static_cast<int>(i) / colonnes;
        cartes[i].rect = sf::FloatRect({margeX + colonne * (largeurCarte + espace), debutY + ligne * (hauteurCarte + espace)},
                                       {largeurCarte, hauteurCarte});
    }

    const float yBoutons = taille.y - 56.f;
    const float largeurQuitter = std::max(110.f, boutonQuitter->largeurIdeale());
    const float largeurGuide = std::max(110.f, boutonGuide->largeurIdeale());
    const float largeurLangue = std::max(110.f, boutonLangue->largeurIdeale());

    boutonQuitter->setRect({{taille.x - margeX - largeurQuitter, yBoutons}, {largeurQuitter, 36.f}});
    boutonLangue->setRect({{taille.x - margeX - largeurQuitter - 12.f - largeurLangue, yBoutons}, {largeurLangue, 36.f}});
    boutonGuide->setRect({{margeX, yBoutons}, {largeurGuide, 36.f}});
}

// ==========================================
// EVENTS
// ==========================================

void PageAccueil::gererEvenement(const sf::Event& evenement)
{
    if (guideOuvert)
    {
        if (evenement.is<sf::Event::MouseButtonPressed>())
            guideOuvert = false;
        else if (const auto* touche = evenement.getIf<sf::Event::KeyPressed>())
        {
            if (touche->code == sf::Keyboard::Key::Escape || touche->code == sf::Keyboard::Key::Enter)
                guideOuvert = false;
        }

        return;
    }

    boutonLangue->gererEvenement(evenement);
    boutonGuide->gererEvenement(evenement);
    boutonQuitter->gererEvenement(evenement);

    if (const auto* mouvement = evenement.getIf<sf::Event::MouseMoved>())
    {
        for (Carte& carte : cartes)
            carte.sousSouris = carte.rect.contains(sf::Vector2f(mouvement->position));
    }
    else if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
    {
        if (clic->button != sf::Mouse::Button::Left)
            return;

        for (const Carte& carte : cartes)
        {
            if (carte.rect.contains(sf::Vector2f(clic->position)) && surChoix)
            {
                surChoix(carte.type);
                return;
            }
        }
    }
    else if (const auto* touche = evenement.getIf<sf::Event::KeyPressed>())
    {
        const int indice = static_cast<int>(touche->code) - static_cast<int>(sf::Keyboard::Key::Num1);

        if (indice >= 0 && indice < static_cast<int>(cartes.size()) && surChoix)
            surChoix(cartes[indice].type);
        else if (touche->code == sf::Keyboard::Key::Enter && surChoix)
            surChoix(TypeStructure::Array);
    }
}

void PageAccueil::mettreAJour(float dt)
{
    dt = std::min(dt, 0.1f);
    temps += dt;
    age += dt;

    for (Particule& p : particules)
    {
        p.position += p.vitesse * dt;

        if (p.position.x < -10.f) p.position.x = taille.x + 10.f;
        if (p.position.x > taille.x + 10.f) p.position.x = -10.f;
        if (p.position.y < -10.f) p.position.y = taille.y + 10.f;
        if (p.position.y > taille.y + 10.f) p.position.y = -10.f;
    }

    for (Carte& carte : cartes)
    {
        const float cible = carte.sousSouris ? 1.f : 0.f;
        carte.survol += (cible - carte.survol) * (1.f - std::exp(-dt * 12.f));
    }
}

// ==========================================
// DRAWING
// ==========================================

void PageAccueil::dessinerFond(sf::RenderTarget& cible) const
{
    Dessin::degradeVertical(cible, {{0.f, 0.f}, taille}, Theme::fondHaut, Theme::fondBas);

    // Two big soft glows
    Dessin::lueurCercle(cible, {taille.x * 0.15f, taille.y * 0.2f}, 160.f, Theme::cyan, 0.25f, 260.f);
    Dessin::lueurCercle(cible, {taille.x * 0.88f, taille.y * 0.85f}, 180.f, Theme::violet, 0.3f, 300.f);

    for (std::size_t i = 0; i < particules.size(); i++)
    {
        for (std::size_t j = i + 1; j < particules.size(); j++)
        {
            const sf::Vector2f delta = particules[i].position - particules[j].position;
            const float distance = std::hypot(delta.x, delta.y);

            if (distance < PORTEE_LIEN)
            {
                const float force = 1.f - distance / PORTEE_LIEN;
                Dessin::ligne(cible, particules[i].position, particules[j].position, 1.f,
                              Dessin::avecAlpha(Theme::cyan, 0.22f * force));
            }
        }
    }

    for (const Particule& p : particules)
    {
        const float clignote = 0.55f + 0.45f * std::sin(temps * 1.8f + p.phase);
        Dessin::cercle(cible, p.position, p.rayon, Dessin::avecAlpha(Theme::cyan, 0.45f + 0.4f * clignote));
    }
}

void PageAccueil::dessinerLogo(sf::RenderTarget& cible) const
{
    const float centreX = taille.x / 2.f;
    const float entree = std::min(1.f, age / 0.7f);
    const float decalage = (1.f - entree) * -24.f;

    sf::Text partie1(polices.titre, "DATAVIZ", 62);
    sf::Text partie2(polices.titre, "UIT", 62);
    partie1.setLetterSpacing(3.f);
    partie2.setLetterSpacing(3.f);

    const float largeur1 = partie1.getLocalBounds().size.x;
    const float largeur2 = partie2.getLocalBounds().size.x;
    const float espace = 14.f;
    const float x = centreX - (largeur1 + espace + largeur2) / 2.f;
    const float y = 62.f + decalage;

    const float pulse = 0.5f + 0.5f * std::sin(temps * 2.f);

    // Glow: the same text drawn a few times, slightly offset and transparent.
    for (int k = 4; k >= 1; k--)
    {
        sf::Text halo = partie2;
        halo.setFillColor(Dessin::avecAlpha(Theme::cyan, (0.05f + 0.04f * pulse) * entree));
        halo.setOutlineColor(Dessin::avecAlpha(Theme::cyan, (0.04f + 0.03f * pulse) * entree));
        halo.setOutlineThickness(static_cast<float>(k) * 3.f);
        halo.setPosition({x + largeur1 + espace, y});
        cible.draw(halo);
    }

    partie1.setFillColor(Dessin::avecAlpha(Theme::texte, entree));
    partie1.setPosition({x, y});
    cible.draw(partie1);

    partie2.setFillColor(Dessin::avecAlpha(Theme::cyan, entree));
    partie2.setPosition({x + largeur1 + espace, y});
    cible.draw(partie2);

    // Underline that grows from the centre, with a light sweeping along it
    const float largeurLigne = (largeur1 + espace + largeur2) * entree;
    const float yLigne = y + 92.f;
    Dessin::ligneLueur(cible, {centreX - largeurLigne / 2.f, yLigne}, {centreX + largeurLigne / 2.f, yLigne}, 2.f,
                       Dessin::avecAlpha(Theme::cyan, 0.8f), 0.8f);

    const float balayage = std::fmod(temps * 0.45f, 1.4f) - 0.2f;
    const float xb = centreX - largeurLigne / 2.f + balayage * largeurLigne;
    Dessin::ligne(cible, {std::clamp(xb - 40.f, centreX - largeurLigne / 2.f, centreX + largeurLigne / 2.f), yLigne},
                  {std::clamp(xb + 40.f, centreX - largeurLigne / 2.f, centreX + largeurLigne / 2.f), yLigne},
                  3.f, Dessin::avecAlpha(sf::Color::White, 0.9f));

    Dessin::texteCentre(cible, polices.texte, traduction.texte("accueil.sousTitre"), 17,
                        {centreX, yLigne + 34.f}, Dessin::avecAlpha(Theme::texte, entree));
    Dessin::texteCentre(cible, polices.texte, traduction.texte("accueil.accroche"), 13,
                        {centreX, yLigne + 62.f}, Dessin::avecAlpha(Theme::texteSecondaire, entree));
}

void PageAccueil::dessinerIcone(sf::RenderTarget& cible, TypeStructure type, sf::Vector2f c, float t,
                                sf::Color accent, float animation) const
{
    const float pulse = 0.5f + 0.5f * std::sin(temps * 3.f);
    const sf::Color remplissage = Dessin::melanger(Theme::elementBas, accent, 0.25f + 0.2f * animation);
    const sf::Color contour = Dessin::avecAlpha(accent, 0.7f + 0.3f * animation);
    const float demi = t / 2.f;

    auto boite = [&](sf::Vector2f centre, float largeur, float hauteur, bool vive = false)
    {
        const sf::FloatRect r({centre.x - largeur / 2.f, centre.y - hauteur / 2.f}, {largeur, hauteur});
        if (vive)
            Dessin::lueurRect(cible, r, 4.f, accent, 0.7f, 8.f);
        Dessin::rectArrondi(cible, r, 4.f, vive ? Dessin::melanger(remplissage, accent, 0.4f) : remplissage, contour, 1.5f);
    };

    switch (type)
    {
        case TypeStructure::Array:
        {
            for (int i = 0; i < 4; i++)
                boite({c.x - demi * 0.75f + i * demi * 0.5f, c.y}, demi * 0.42f, demi * 0.42f,
                      i == static_cast<int>(temps * 2.f) % 4);
            break;
        }

        case TypeStructure::LinkedList:
        {
            for (int i = 0; i < 3; i++)
            {
                const float x = c.x - demi * 0.7f + i * demi * 0.7f;
                boite({x, c.y}, demi * 0.46f, demi * 0.34f, i == static_cast<int>(temps * 1.5f) % 3);
                if (i < 2)
                    Dessin::fleche(cible, {x + demi * 0.25f, c.y}, {x + demi * 0.45f, c.y}, 1.5f, accent, 5.f);
            }
            break;
        }

        case TypeStructure::Stack:
        {
            for (int i = 0; i < 3; i++)
                boite({c.x, c.y + demi * 0.45f - i * demi * 0.42f}, demi * 1.1f, demi * 0.34f,
                      i == 2 && pulse > 0.5f);
            Dessin::fleche(cible, {c.x + demi * 0.85f, c.y - demi * 0.9f}, {c.x + demi * 0.85f, c.y - demi * 0.25f},
                           1.5f, accent, 6.f);
            break;
        }

        case TypeStructure::Queue:
        {
            for (int i = 0; i < 3; i++)
                boite({c.x - demi * 0.5f + i * demi * 0.5f, c.y}, demi * 0.4f, demi * 0.4f,
                      i == static_cast<int>(temps * 1.5f) % 3);
            Dessin::fleche(cible, {c.x - demi * 1.1f, c.y + demi * 0.55f}, {c.x - demi * 0.7f, c.y + demi * 0.55f}, 1.5f, accent, 5.f);
            Dessin::fleche(cible, {c.x + demi * 0.7f, c.y - demi * 0.55f}, {c.x + demi * 1.1f, c.y - demi * 0.55f}, 1.5f, accent, 5.f);
            break;
        }

        case TypeStructure::BinarySearchTree:
        {
            const sf::Vector2f racine(c.x, c.y - demi * 0.65f);
            const sf::Vector2f g(c.x - demi * 0.6f, c.y);
            const sf::Vector2f d(c.x + demi * 0.6f, c.y);
            const sf::Vector2f gg(c.x - demi * 0.95f, c.y + demi * 0.7f);
            const sf::Vector2f gd(c.x - demi * 0.25f, c.y + demi * 0.7f);
            const sf::Vector2f dd(c.x + demi * 0.95f, c.y + demi * 0.7f);

            for (const auto& [a, b] : {std::pair{racine, g}, {racine, d}, {g, gg}, {g, gd}, {d, dd}})
                Dessin::ligne(cible, a, b, 1.5f, Dessin::avecAlpha(accent, 0.6f));

            for (const auto& p : {racine, g, d, gg, gd, dd})
                Dessin::cercle(cible, p, demi * 0.16f, remplissage, contour, 1.5f);
            Dessin::cercle(cible, racine, demi * 0.16f + pulse * 1.5f, Dessin::avecAlpha(accent, 0.35f));
            break;
        }

        case TypeStructure::Graph:
        {
            const sf::Vector2f p[4] = {{c.x - demi * 0.8f, c.y - demi * 0.3f}, {c.x + demi * 0.1f, c.y - demi * 0.75f},
                                       {c.x + demi * 0.85f, c.y + demi * 0.1f}, {c.x - demi * 0.1f, c.y + demi * 0.7f}};
            for (const auto& [a, b] : {std::pair{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}})
                Dessin::ligne(cible, p[a], p[b], 1.5f, Dessin::avecAlpha(accent, 0.6f));

            const int actif = static_cast<int>(temps * 1.6f) % 4;
            for (int i = 0; i < 4; i++)
            {
                if (i == actif)
                    Dessin::lueurCercle(cible, p[i], demi * 0.17f, accent, 0.8f, 8.f);
                Dessin::cercle(cible, p[i], demi * 0.17f, i == actif ? Dessin::melanger(remplissage, accent, 0.5f) : remplissage,
                               contour, 1.5f);
            }
            break;
        }
    }
}

void PageAccueil::dessinerCarte(sf::RenderTarget& cible, const Carte& carte, int numero) const
{
    const float entree = std::clamp((age - 0.25f - numero * 0.07f) / 0.45f, 0.f, 1.f);
    const float decalage = (1.f - entree) * 30.f - carte.survol * 5.f;

    sf::FloatRect rect = carte.rect;
    rect.position.y += decalage;

    const float alpha = entree;
    const sf::Color accent = carte.accent;

    if (carte.survol > 0.01f)
        Dessin::lueurRect(cible, rect, 14.f, accent, (0.35f + 0.5f * carte.survol) * alpha, 20.f);

    Dessin::rectDegrade(cible, rect, 14.f,
                        Dessin::avecAlpha(Dessin::melanger(sf::Color(18, 28, 60), accent, 0.07f + 0.1f * carte.survol), alpha),
                        Dessin::avecAlpha(sf::Color(9, 14, 34), alpha),
                        Dessin::avecAlpha(accent, (0.35f + 0.55f * carte.survol) * alpha), 1.5f);

    // Left accent bar
    Dessin::rectArrondi(cible, {{rect.position.x + 14.f, rect.position.y + 18.f}, {3.f, rect.size.y - 36.f}}, 1.5f,
                        Dessin::avecAlpha(accent, alpha));

    // Icon
    const float tailleIcone = std::min(rect.size.y - 44.f, 104.f);
    const sf::Vector2f centreIcone(rect.position.x + 36.f + tailleIcone / 2.f, rect.position.y + rect.size.y / 2.f);
    Dessin::cercle(cible, centreIcone, tailleIcone / 2.f + 4.f, Dessin::avecAlpha(accent, 0.07f * alpha));
    dessinerIcone(cible, carte.type, centreIcone, tailleIcone * 0.9f, Dessin::avecAlpha(accent, alpha), carte.survol);

    // Text
    const float xTexte = centreIcone.x + tailleIcone / 2.f + 24.f;
    const float largeurTexte = rect.position.x + rect.size.x - xTexte - 18.f;

    sf::Text titre(polices.titre, traduction.texte(carte.cleNom), 17);
    titre.setFillColor(Dessin::avecAlpha(Dessin::melanger(Theme::texte, accent, 0.35f + 0.4f * carte.survol), alpha));
    titre.setLetterSpacing(1.2f);
    titre.setPosition({std::round(xTexte), std::round(rect.position.y + 20.f)});
    cible.draw(titre);

    const sf::String description = Dessin::couperLignes(polices.texte, traduction.texte(carte.cleDescription), 12, largeurTexte);
    sf::Text texteDescription(polices.texte, description, 12);
    texteDescription.setFillColor(Dessin::avecAlpha(Theme::texteSecondaire, alpha));
    texteDescription.setPosition({std::round(xTexte), std::round(rect.position.y + 52.f)});
    cible.draw(texteDescription);

    const sf::String algos = Dessin::couperLignes(polices.texte, traduction.texte(carte.cleAlgorithmes), 11, largeurTexte);
    sf::Text texteAlgos(polices.texte, algos, 11);
    texteAlgos.setFillColor(Dessin::avecAlpha(accent, 0.85f * alpha));
    const float hauteurAlgos = texteAlgos.getLocalBounds().position.y + texteAlgos.getLocalBounds().size.y;
    texteAlgos.setPosition({std::round(xTexte), std::round(rect.position.y + rect.size.y - hauteurAlgos - 18.f)});
    cible.draw(texteAlgos);

    // Shortcut number
    Dessin::texteCentre(cible, polices.titre, std::to_string(numero + 1), 12,
                        {rect.position.x + rect.size.x - 20.f, rect.position.y + 20.f},
                        Dessin::avecAlpha(accent, 0.55f * alpha));
}

void PageAccueil::dessinerGuide(sf::RenderTarget& cible) const
{
    sf::RectangleShape voile(taille);
    voile.setFillColor(sf::Color(2, 4, 12, 200));
    cible.draw(voile);

    const float largeur = std::min(640.f, taille.x - 80.f);
    const sf::FloatRect fenetre({(taille.x - largeur) / 2.f, taille.y / 2.f - 210.f}, {largeur, 420.f});

    Dessin::lueurRect(cible, fenetre, 14.f, Theme::cyan, 0.7f, 24.f);
    Dessin::rectDegrade(cible, fenetre, 14.f, sf::Color(18, 30, 64), sf::Color(8, 13, 32),
                        Dessin::avecAlpha(Theme::cyan, 0.75f), 1.5f);

    Dessin::texteGauche(cible, polices.titre, traduction.texte("accueil.guide"), 19,
                        {fenetre.position.x + 32.f, fenetre.position.y + 38.f}, Theme::cyan);
    Dessin::ligne(cible, {fenetre.position.x + 32.f, fenetre.position.y + 64.f},
                  {fenetre.position.x + fenetre.size.x - 32.f, fenetre.position.y + 64.f}, 1.f, Theme::bordure);

    const char* lignes[] = {"guide.1", "guide.2", "guide.3", "guide.4", "guide.5", "guide.6"};
    float y = fenetre.position.y + 94.f;

    for (const char* cle : lignes)
    {
        Dessin::cercle(cible, {fenetre.position.x + 40.f, y + 2.f}, 3.5f, Theme::cyan);

        const sf::String texte = Dessin::couperLignes(polices.texte, traduction.texte(cle), 14, largeur - 110.f);
        sf::Text t(polices.texte, texte, 14);
        t.setFillColor(Theme::texte);
        t.setPosition({fenetre.position.x + 58.f, y - 9.f});
        cible.draw(t);

        y += 14.f + t.getLocalBounds().size.y + 22.f;
    }

    Dessin::texteCentre(cible, polices.texte, traduction.texte("guide.fermer"), 12,
                        {taille.x / 2.f, fenetre.position.y + fenetre.size.y - 22.f}, Theme::texteDesactive);
}

void PageAccueil::dessiner(sf::RenderTarget& cible) const
{
    dessinerFond(cible);
    dessinerLogo(cible);

    const float entree = std::clamp((age - 0.2f) / 0.5f, 0.f, 1.f);
    Dessin::texteGauche(cible, polices.titre, traduction.texte("accueil.choisir"), 12,
                        {cartes.front().rect.position.x, 268.f}, Dessin::avecAlpha(Theme::cyan, entree));
    Dessin::ligne(cible, {cartes.front().rect.position.x + 170.f + 12.f * static_cast<float>(traduction.brut("accueil.choisir").size()) / 2.f, 268.f},
                  {cartes.back().rect.position.x + cartes.back().rect.size.x, 268.f}, 1.f,
                  Dessin::avecAlpha(Theme::cyan, 0.2f * entree));

    for (std::size_t i = 0; i < cartes.size(); i++)
        dessinerCarte(cible, cartes[i], static_cast<int>(i));

    boutonGuide->dessiner(cible);
    boutonLangue->dessiner(cible);
    boutonQuitter->dessiner(cible);

    Dessin::texteCentre(cible, polices.texte, traduction.texte("accueil.credits"), 11,
                        {taille.x / 2.f, taille.y - 38.f}, Theme::texteDesactive);

    if (guideOuvert)
        dessinerGuide(cible);
}
