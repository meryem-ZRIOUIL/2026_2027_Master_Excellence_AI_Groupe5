#include "dataviz/visualization/PanneauLecon.h"

#include "dataviz/visualization/Dessin.h"
#include "dataviz/visualization/Theme.h"
#include "dataviz/visualization/Traduction.h"

#include <SFML/Graphics/Text.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <set>

namespace
{
    constexpr float MARGE = 16.f;
    constexpr float HAUTEUR_ENTETE = 92.f;
    constexpr float GOUTTIERE = 34.f;           // line numbers
    constexpr float HAUTEUR_VARIABLES = 196.f;  // kept for variables when the listing is long

    const std::set<std::string>& motsCles()
    {
        static const std::set<std::string> mots = {"void", "int", "bool", "auto", "for", "while", "if", "else",
                                                   "return", "break", "new", "delete", "true", "false", "nullptr"};
        return mots;
    }

    std::size_t longueur(const std::string& utf8)
    {
        return static_cast<std::size_t>(
            std::count_if(utf8.begin(), utf8.end(), [](char c) { return (c & 0xC0) != 0x80; }));
    }

    void section(sf::RenderTarget& cible, const Polices& polices, const sf::String& titre, sf::Vector2f position)
    {
        sf::Text texte(polices.titre, titre, 11);
        texte.setFillColor(Theme::titreSection);
        texte.setLetterSpacing(1.4f);
        texte.setPosition(position);
        cible.draw(texte);
    }

    // Cuts a value that is too long, keeping its end: the newest elements.
    std::string ajuster(const std::string& valeur, std::size_t maximum)
    {
        if (longueur(valeur) <= maximum)
            return valeur;

        std::size_t debut = valeur.size() - std::min(valeur.size(), maximum - 1);
        while (debut < valeur.size() && (valeur[debut] & 0xC0) == 0x80)
            debut++;

        return "…" + valeur.substr(debut);
    }
}

PanneauLecon::PanneauLecon(const Polices& polices, const Traduction& traduction, Actions actionsRecues)
    : polices(polices), traduction(traduction), actions(std::move(actionsRecues))
{
    auto creer = [&](const char* cle, std::function<void()> action, StyleBouton style, unsigned int taille)
    {
        auto bouton = std::make_unique<Bouton>(polices.texte, traduction, cle, std::move(action), style);
        bouton->setTailleTexte(taille);
        return bouton;
    };

    boutonFermer = creer("lecon.fermer", [this]() { actions.fermer(); }, StyleBouton::Normal, 12);
    boutonDetail = creer("lecon.detail.instructions", [this]() { actions.basculerDetail(); }, StyleBouton::Discret, 12);
    boutonPrediction = creer("lecon.prediction.non", [this]() { actions.basculerPrediction(); }, StyleBouton::Discret, 12);
    boutonVrai = creer("lecon.vrai", [this]() { actions.repondreCondition(true); }, StyleBouton::Primaire, 14);
    boutonFaux = creer("lecon.faux", [this]() { actions.repondreCondition(false); }, StyleBouton::Primaire, 14);
    boutonNul = creer("lecon.nul", [this]() { actions.repondreNul(); }, StyleBouton::Primaire, 13);
    boutonPasser = creer("lecon.passer", [this]() { actions.passerQuestion(); }, StyleBouton::Normal, 12);
}

void PanneauLecon::disposer(const sf::FloatRect& colonne, const sf::FloatRect& explication)
{
    zoneCode = colonne;
    zoneExplication = explication;

    const float x = colonne.position.x + MARGE;
    const float y = colonne.position.y + 52.f;
    const float largeurBouton = (colonne.size.x - 2.f * MARGE - 8.f) / 2.f;

    boutonFermer->setRect({{x, colonne.position.y + 12.f}, {std::max(96.f, boutonFermer->largeurIdeale()), 28.f}});
    boutonDetail->setRect({{x, y}, {largeurBouton, 28.f}});
    boutonPrediction->setRect({{x + largeurBouton + 8.f, y}, {largeurBouton, 28.f}});

    const float yReponse = explication.position.y + explication.size.y - 48.f;
    const float xReponse = explication.position.x + 24.f;
    boutonVrai->setRect({{xReponse, yReponse}, {100.f, 34.f}});
    boutonFaux->setRect({{xReponse + 110.f, yReponse}, {100.f, 34.f}});
    boutonNul->setRect({{xReponse, yReponse}, {std::max(120.f, boutonNul->largeurIdeale()), 34.f}});

    const float largeurPasser = boutonPasser->largeurIdeale();
    boutonPasser->setRect({{explication.position.x + explication.size.x - largeurPasser - 24.f, yReponse + 3.f},
                           {largeurPasser, 28.f}});
}

void PanneauLecon::setModes(bool operations, bool prediction)
{
    boutonDetail->setCle(operations ? "lecon.detail.operations" : "lecon.detail.instructions");
    boutonPrediction->setCle(prediction ? "lecon.prediction.oui" : "lecon.prediction.non");
}

void PanneauLecon::recommencer()
{
    defilement = 0.f;
    ligneSurvolee = -1;
    derniereLigne = -1;
}

// ==========================================
// LAYOUT OF THE LISTING
// ==========================================

PanneauLecon::Mesures PanneauLecon::mesurer(const CodeSource& code) const
{
    std::size_t maximum = 1;
    for (const LigneCode& ligne : code.getLignes())
        maximum = std::max({maximum, longueur(ligne.texte), longueur(ligne.commentaireAnglais)});

    Mesures m{};
    const float disponible = zoneCode.size.x - GOUTTIERE - 24.f;

    for (m.police = 14; m.police > 11; m.police--)
    {
        m.caractere = polices.code.getGlyph(U'0', m.police, false).advance;
        if (m.caractere * static_cast<float>(maximum) <= disponible)
            break;
    }

    m.caractere = polices.code.getGlyph(U'0', m.police, false).advance;
    m.ligne = static_cast<float>(m.police) + 5.f;
    m.haut = zoneCode.position.y + HAUTEUR_ENTETE + 6.f;

    const float possible = zoneCode.size.y - HAUTEUR_ENTETE - HAUTEUR_VARIABLES - 12.f;
    const float voulue = static_cast<float>(code.getLignes().size()) * m.ligne;
    m.visibles = std::max(3, static_cast<int>(std::min(possible, voulue) / m.ligne));
    m.hauteur = static_cast<float>(m.visibles) * m.ligne;
    return m;
}

int PanneauLecon::ligneA(const EtatLecon& etat, sf::Vector2f point) const
{
    const Mesures m = mesurer(etat.code);

    if (point.x < zoneCode.position.x || point.x > zoneCode.position.x + zoneCode.size.x || point.y < m.haut ||
        point.y >= m.haut + m.hauteur)
        return -1;

    const int ligne = static_cast<int>((point.y - m.haut) / m.ligne) + static_cast<int>(std::round(defilement));
    return ligne < static_cast<int>(etat.code.getLignes().size()) ? ligne : -1;
}

// ==========================================
// EVENTS
// ==========================================

void PanneauLecon::gererEvenement(const sf::Event& evenement, const EtatLecon& etat)
{
    // Read now: a button may close the question or the lesson.
    const std::optional<Question> question = etat.question;

    if (const auto* mouvement = evenement.getIf<sf::Event::MouseMoved>())
        ligneSurvolee = ligneA(etat, sf::Vector2f(mouvement->position));

    if (const auto* molette = evenement.getIf<sf::Event::MouseWheelScrolled>())
    {
        if (zoneCode.contains(sf::Vector2f(molette->position)))
        {
            const int total = static_cast<int>(etat.code.getLignes().size());
            defilement = std::clamp(defilement - molette->delta * 2.f, 0.f,
                                    static_cast<float>(std::max(0, total - mesurer(etat.code).visibles)));
        }
    }

    if (question)
    {
        if (question->type == TypeQuestion::Condition)
        {
            boutonVrai->gererEvenement(evenement);
            boutonFaux->gererEvenement(evenement);
        }
        else if (question->type == TypeQuestion::Cible)
        {
            boutonNul->gererEvenement(evenement);
        }
        else if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
        {
            const int ligne = ligneA(etat, sf::Vector2f(clic->position));

            if (clic->button == sf::Mouse::Button::Left && ligne >= 0 && !etat.code.getLignes()[ligne].normalise.empty())
                actions.repondreLigne(ligne);
        }

        boutonPasser->gererEvenement(evenement);
    }

    boutonDetail->gererEvenement(evenement);
    boutonPrediction->gererEvenement(evenement);
    boutonFermer->gererEvenement(evenement);
}

void PanneauLecon::mettreAJour(const EtatLecon& etat)
{
    int cible = etat.programme ? etat.programme->ligne : -1;

    if (etat.question && etat.question->type != TypeQuestion::LigneSuivante)
        cible = etat.question->ligneConcernee;

    // Keeps the current line in view, with some context around it. The wheel
    // moves freely until the next step.
    const Mesures m = mesurer(etat.code);
    const int total = static_cast<int>(etat.code.getLignes().size());
    const float maximum = static_cast<float>(std::max(0, total - m.visibles));

    if (cible >= 0 && cible != derniereLigne)
    {
        const float haut = static_cast<float>(cible) - 3.f;
        const float bas = static_cast<float>(cible) + 4.f - static_cast<float>(m.visibles);

        if (defilement > haut)
            defilement = haut;
        else if (defilement < bas)
            defilement = bas;

        derniereLigne = cible;
    }

    defilement = std::clamp(defilement, 0.f, maximum);
}

// ==========================================
// DRAWING
// ==========================================

void PanneauLecon::dessiner(sf::RenderTarget& cible, const EtatLecon& etat) const
{
    Dessin::degradeVertical(cible, zoneCode, Theme::panneau, Theme::barreBas);
    Dessin::ligne(cible, {zoneCode.position.x + zoneCode.size.x - 1.f, zoneCode.position.y},
                  {zoneCode.position.x + zoneCode.size.x - 1.f, zoneCode.position.y + zoneCode.size.y}, 1.f,
                  Theme::separateur);

    boutonFermer->dessiner(cible);
    boutonDetail->dessiner(cible);
    boutonPrediction->dessiner(cible);

    const sf::String nom = traduction.texte(etat.cleNom);
    const sf::String cout = traduction.texte(etat.cleNom + ".o");
    const float droite = zoneCode.position.x + zoneCode.size.x - MARGE;
    const float y = zoneCode.position.y + 26.f;
    const float largeurCout = Dessin::largeurTexte(polices.code, cout, 13);
    Dessin::texteGauche(cible, polices.code, cout, 13, {droite - largeurCout, y}, Theme::texteSecondaire);
    Dessin::texteGauche(cible, polices.titre, nom, 15,
                        {droite - largeurCout - 14.f - Dessin::largeurTexte(polices.titre, nom, 15), y}, Theme::texte);

    dessinerCode(cible, etat);

    if (etat.programme)
    {
        const Mesures m = mesurer(etat.code);
        dessinerVariables(cible, *etat.programme, m.haut + m.hauteur + 12.f);
    }

    Dessin::degradeVertical(cible, zoneExplication, Theme::panneau, Theme::barreBas);
    Dessin::ligne(cible, zoneExplication.position,
                  {zoneExplication.position.x + zoneExplication.size.x, zoneExplication.position.y}, 1.f,
                  Theme::separateur);

    if (etat.question)
        dessinerQuestion(cible, etat);
    else if (etat.programme)
        dessinerExplication(cible, etat);
}

void PanneauLecon::dessinerCode(sf::RenderTarget& cible, const EtatLecon& etat) const
{
    const Mesures m = mesurer(etat.code);
    const auto& lignes = etat.code.getLignes();
    const int premiere = static_cast<int>(std::round(defilement));
    const int courante = etat.programme ? etat.programme->ligne : -1;
    const bool choixLigne = etat.question && etat.question->type == TypeQuestion::LigneSuivante;
    const int interrogee = etat.question && !choixLigne ? etat.question->ligneConcernee : -1;
    const float gauche = zoneCode.position.x + 1.f;
    const float largeur = zoneCode.size.x - 3.f;

    for (int k = 0; k < m.visibles && premiere + k < static_cast<int>(lignes.size()); k++)
    {
        const int i = premiere + k;
        const float y = m.haut + static_cast<float>(k) * m.ligne;
        const sf::FloatRect bande({gauche, y}, {largeur, m.ligne});

        if (i == interrogee)
        {
            Dessin::degradeVertical(cible, bande, Dessin::avecAlpha(Theme::ambre, 0.2f), Dessin::avecAlpha(Theme::ambre, 0.2f));
            Dessin::degradeVertical(cible, {bande.position, {3.f, m.ligne}}, Theme::ambre, Theme::ambre);
            Dessin::texteCentre(cible, polices.code, "?", 15, {gauche + largeur - 16.f, y + m.ligne / 2.f}, Theme::ambre);
        }
        else if (i == courante)
        {
            Dessin::degradeVertical(cible, bande, Dessin::avecAlpha(Theme::cyan, 0.2f), Dessin::avecAlpha(Theme::cyan, 0.2f));
            Dessin::degradeVertical(cible, {bande.position, {3.f, m.ligne}}, Theme::cyan, Theme::cyan);
        }
        else if (choixLigne && i == ligneSurvolee && !lignes[i].normalise.empty())
        {
            Dessin::degradeVertical(cible, bande, Dessin::avecAlpha(Theme::ambre, 0.16f), Dessin::avecAlpha(Theme::ambre, 0.16f));
        }

        const std::string numero = std::to_string(i + 1);
        Dessin::texteGauche(cible, polices.code, numero, m.police - 2,
                            {gauche + GOUTTIERE - 10.f - Dessin::largeurTexte(polices.code, numero, m.police - 2),
                             y + m.ligne / 2.f},
                            Theme::texteDesactive);
        dessinerLigne(cible, lignes[i], {gauche + GOUTTIERE, y + m.ligne / 2.f}, m, i == courante);

        if (i == courante && i != interrogee && etat.programme->condition)
        {
            const bool vrai = etat.programme->condition->resultat;
            Dessin::badge(cible, polices.texte, traduction.brut(vrai ? "lecon.badgeVrai" : "lecon.badgeFaux"),
                          {gauche + largeur - 26.f, y + m.ligne / 2.f}, vrai ? Theme::vert : Theme::rouge);
        }
    }

    // Shows that the listing goes on, above or below.
    const float centre = zoneCode.position.x + zoneCode.size.x - 12.f;
    if (premiere > 0)
        Dessin::texteCentre(cible, polices.texte, Dessin::depuisUtf8("↑"), 13, {centre, m.haut + 6.f}, Theme::texteSecondaire);
    if (premiere + m.visibles < static_cast<int>(lignes.size()))
        Dessin::texteCentre(cible, polices.texte, Dessin::depuisUtf8("↓"), 13, {centre, m.haut + m.hauteur - 6.f},
                            Theme::texteSecondaire);
}

void PanneauLecon::dessinerLigne(sf::RenderTarget& cible, const LigneCode& ligne, sf::Vector2f position,
                                 const Mesures& m, bool active) const
{
    auto ecrire = [&](const std::string& texte, std::size_t colonne, sf::Color couleur)
    {
        Dessin::texteGauche(cible, polices.code, Dessin::depuisUtf8(texte), m.police,
                            {position.x + static_cast<float>(colonne) * m.caractere, position.y}, couleur);
    };

    if (ligne.commentaire)
    {
        const bool anglais = traduction.getLangue() == Langue::Anglais && !ligne.commentaireAnglais.empty();
        const std::string& texte = anglais ? ligne.commentaireAnglais : ligne.texte;
        const std::size_t debut = texte.find("//");
        ecrire(texte.substr(debut), debut, Theme::texteSecondaire);
        return;
    }

    const std::string& t = ligne.texte;

    for (std::size_t i = 0; i < t.size();)
    {
        if (t[i] == ' ')
        {
            i++;
            continue;
        }

        const bool nom = std::isalpha(static_cast<unsigned char>(t[i])) || t[i] == '_';
        const bool nombre = std::isdigit(static_cast<unsigned char>(t[i])) != 0;
        std::size_t fin = i + 1;

        while (fin < t.size() && t[fin] != ' ')
        {
            const bool suite = std::isalnum(static_cast<unsigned char>(t[fin])) || t[fin] == '_';
            if (suite != (nom || nombre))
                break;
            fin++;
        }

        const std::string mot = t.substr(i, fin - i);
        sf::Color couleur = Theme::texte;

        if (motsCles().count(mot))
            couleur = Theme::estClair() ? Theme::cyan : Theme::violet;
        else if (nombre)
            couleur = Theme::ambre;
        else if (nom && std::isupper(static_cast<unsigned char>(mot[0])))
            couleur = Theme::vert;
        else if (!nom)
            couleur = active ? Theme::texte : Theme::texteSecondaire;

        if (!Theme::estClair() && couleur == Theme::violet)
            couleur = Dessin::eclaircir(couleur, 0.35f);

        ecrire(mot, i, couleur);
        i = fin;
    }
}

void PanneauLecon::dessinerVariables(sf::RenderTarget& cible, const EtatProgramme& programme, float haut) const
{
    const bool avecPile = programme.pileAppels.size() > 1;
    const float x = zoneCode.position.x + MARGE;
    const float largeurTotale = zoneCode.size.x - 2.f * MARGE;
    const float largeurVariables = avecPile ? largeurTotale * 0.56f : largeurTotale;
    const float bas = zoneCode.position.y + zoneCode.size.y - 8.f;
    constexpr float pas = 21.f;

    Dessin::ligne(cible, {x, haut}, {x + largeurTotale, haut}, 1.f, Theme::separateur);
    section(cible, polices, traduction.texte("lecon.variables"), {x, haut + 10.f});

    std::size_t largeurNom = 0;
    for (const VariableVue& v : programme.variables)
        largeurNom = std::max(largeurNom, v.nom.size());

    const float caractere = polices.code.getGlyph(U'0', 13, false).advance;
    const float xValeur = x + 12.f + (static_cast<float>(largeurNom) + 2.f) * caractere;
    const auto place = static_cast<std::size_t>(std::max(4.f, (x + largeurVariables - xValeur) / caractere));
    float y = haut + 42.f;

    for (const VariableVue& v : programme.variables)
    {
        if (y > bas)
            break;

        const sf::Color couleur = v.change ? Theme::cyan : Theme::texte;

        if (v.change)
            Dessin::cercle(cible, {x + 3.f, y}, 3.f, Theme::cyan);

        Dessin::texteGauche(cible, polices.code, v.nom, 13, {x + 12.f, y}, v.change ? couleur : Theme::texteSecondaire);

        // The tracer marks a pointer to freed memory with this word.
        if (v.genre == GenreVariable::Noeud && v.valeur == "delete")
            Dessin::texteGauche(cible, polices.code, traduction.texte("lecon.libere"), 13, {xValeur, y}, Theme::rouge);
        else
            Dessin::texteGauche(cible, polices.code, Dessin::depuisUtf8(ajuster(v.valeur, place)), 13, {xValeur, y}, couleur);

        y += pas;
    }

    if (!avecPile)
        return;

    // Most recent call on top, like the real call stack.
    const float xPile = x + largeurVariables + 14.f;
    const float largeurPile = largeurTotale - largeurVariables - 14.f;
    section(cible, polices, traduction.texte("lecon.pile"), {xPile, haut + 10.f});

    const int capacite = std::max(1, static_cast<int>((bas - haut - 32.f) / 23.f));
    const int total = static_cast<int>(programme.pileAppels.size());
    y = haut + 32.f;

    for (int k = 0; k < total && k < capacite; k++)
    {
        const bool dernier = k == capacite - 1 && total > capacite;
        const std::string texte = dernier ? "+ " + std::to_string(total - k) : programme.pileAppels[total - 1 - k];
        const sf::FloatRect rect({xPile, y}, {largeurPile, 20.f});

        Dessin::rectArrondi(cible, rect, 4.f, Dessin::avecAlpha(Theme::cyan, k == 0 ? 0.2f : 0.05f),
                            k == 0 ? Theme::cyan : Theme::bordure, 1.f);
        const auto placeAppel = static_cast<std::size_t>((largeurPile - 12.f) / polices.code.getGlyph(U'0', 12, false).advance);
        Dessin::texteGauche(cible, polices.code, Dessin::depuisUtf8(texte).substring(0, placeAppel), 12,
                            {xPile + 6.f, y + 10.f}, k == 0 ? Theme::texte : Theme::texteSecondaire);
        y += 23.f;
    }
}

void PanneauLecon::dessinerExplication(sf::RenderTarget& cible, const EtatLecon& etat) const
{
    const EtatProgramme& p = *etat.programme;
    const float x = zoneExplication.position.x + 24.f;
    const float largeur = zoneExplication.size.x - 48.f;
    float y = zoneExplication.position.y + 24.f;

    if (etat.posees > 0)
    {
        const sf::String score = traduction.formater("lecon.score", {std::to_string(etat.justes), std::to_string(etat.posees)});
        Dessin::texteGauche(cible, polices.texte, score, 12,
                            {x + largeur - Dessin::largeurTexte(polices.texte, score, 12), y}, Theme::texteSecondaire);
    }

    float xLigne = x;

    if (etat.retour)
    {
        const sf::String retour = traduction.formater(*etat.retour);
        Dessin::texteGauche(cible, polices.titre, retour, 14, {xLigne, y}, etat.retourPositif ? Theme::vert : Theme::rouge);
        xLigne += Dessin::largeurTexte(polices.titre, retour, 14) + 22.f;
    }

    if (p.condition)
    {
        const std::string expression = p.condition->expression == p.condition->evaluee
                                           ? p.condition->expression
                                           : p.condition->expression + "   |   " + p.condition->evaluee;
        const sf::String texte = Dessin::depuisUtf8(expression + "   |");
        Dessin::texteGauche(cible, polices.code, texte, 13, {xLigne, y}, Theme::texteSecondaire);
        Dessin::texteGauche(cible, polices.code, traduction.texte(p.condition->resultat ? "lecon.badgeVrai" : "lecon.badgeFaux"), 13,
                            {xLigne + Dessin::largeurTexte(polices.code, texte, 13) + 24.f, y},
                            p.condition->resultat ? Theme::vert : Theme::rouge);
    }

    if (p.condition || etat.retour)
        y += 26.f;

    const sf::String explication = Dessin::couperLignes(polices.texte, traduction.formater(p.explication), 16, largeur);
    sf::Text texte(polices.texte, explication, 16);
    texte.setFillColor(Theme::texte);
    texte.setPosition({x, std::round(y - 9.f)});
    cible.draw(texte);
}

void PanneauLecon::dessinerQuestion(sf::RenderTarget& cible, const EtatLecon& etat) const
{
    const Question& q = *etat.question;
    const float x = zoneExplication.position.x + 24.f;
    const float largeur = zoneExplication.size.x - 48.f;
    const float y = zoneExplication.position.y + 24.f;

    const char* cle = q.type == TypeQuestion::Condition       ? "lecon.question.condition"
                      : q.type == TypeQuestion::LigneSuivante ? "lecon.question.ligne"
                                                              : "lecon.question.cible";
    const sf::String enonce = Dessin::couperLignes(polices.texte, traduction.formater(cle, {q.sujet}), 16, largeur);
    sf::Text texte(polices.texte, enonce, 16);
    texte.setFillColor(Theme::texte);
    texte.setPosition({x, std::round(y - 9.f)});
    cible.draw(texte);

    if (q.type == TypeQuestion::Condition)
    {
        boutonVrai->dessiner(cible);
        boutonFaux->dessiner(cible);
    }
    else if (q.type == TypeQuestion::Cible)
    {
        boutonNul->dessiner(cible);
    }

    boutonPasser->dessiner(cible);

    if (q.essais > 0)
    {
        const float xAide = q.type == TypeQuestion::Cible ? x + 170.f : x;
        Dessin::texteGauche(cible, polices.texte, traduction.texte("lecon.reessayer"), 13,
                            {xAide, zoneExplication.position.y + zoneExplication.size.y - 31.f}, Theme::rouge);
    }
}
