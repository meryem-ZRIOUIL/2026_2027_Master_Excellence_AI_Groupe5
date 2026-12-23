#include "dataviz/application/Controleur.h"

#include "dataviz/structures/Array.h"
#include "dataviz/structures/BinarySearchTree.h"
#include "dataviz/structures/Graph.h"
#include "dataviz/structures/LinkedList.h"
#include "dataviz/structures/Queue.h"
#include "dataviz/structures/Stack.h"

#include <algorithm>
#include <cmath>

namespace
{
    std::unique_ptr<StructureDonnees> creerStructure(TypeStructure type)
    {
        switch (type)
        {
            case TypeStructure::Array:            return std::make_unique<Array>();
            case TypeStructure::LinkedList:       return std::make_unique<LinkedList>();
            case TypeStructure::Stack:            return std::make_unique<Stack>();
            case TypeStructure::Queue:            return std::make_unique<Queue>();
            case TypeStructure::BinarySearchTree: return std::make_unique<BinarySearchTree>();
            case TypeStructure::Graph:            return std::make_unique<Graph>();
        }
        return nullptr;
    }

    const char* cleNom(TypeStructure type)
    {
        switch (type)
        {
            case TypeStructure::Array:            return "@onglet.array";
            case TypeStructure::LinkedList:       return "@onglet.liste";
            case TypeStructure::Stack:            return "@onglet.pile";
            case TypeStructure::Queue:            return "@onglet.file";
            case TypeStructure::BinarySearchTree: return "@onglet.arbre";
            case TypeStructure::Graph:            return "@onglet.graphe";
        }
        return "";
    }

    std::string s(int valeur)
    {
        return std::to_string(valeur);
    }

    constexpr float PI = 3.14159265f;
}

Controleur::Controleur(const Polices& polices, Traduction& traduction, sf::Vector2u tailleFenetre)
    : traduction(traduction),
      structureActive(creerStructure(TypeStructure::Array)),
      visualiseur(polices, traduction),
      interface(polices, traduction, *this),
      generateur(std::random_device{}())
{
    redimensionner(tailleFenetre);
    interface.construirePanneau();
}

template <typename T>
T& Controleur::structure()
{
    return dynamic_cast<T&>(*structureActive);
}

// ==========================================
// GENERAL
// ==========================================

void Controleur::succes(const std::string& cle, std::vector<std::string> arguments)
{
    message = {cle, std::move(arguments), TypeMessage::Succes};
}

void Controleur::erreur(const std::string& cle, std::vector<std::string> arguments)
{
    message = {cle, std::move(arguments), TypeMessage::Erreur};
}

void Controleur::information(const std::string& cle, std::vector<std::string> arguments)
{
    message = {cle, std::move(arguments), TypeMessage::Info};
}

void Controleur::preparerOperation()
{
    if (lecon)
        fermerLecon();

    annulerGlisse();

    // An interrupted animation leaves one of its pictures on screen, and its
    // steps will not match the structure any more.
    if (moteur.estEnCours())
        visualiseur.afficher(instantaneVivant(), {});

    moteur.chargerEtapes({});
    etaitEnCours = false;

    selection.reset();
    visualiseur.setSelection(std::nullopt);
    visualiseur.definirSurbrillance({});
    cleAlgorithme.clear();
}

Instantane Controleur::instantaneVivant() const
{
    return Instantane::depuis(typeActif, *structureActive);
}

void Controleur::appliquerEtape()
{
    if (const EtapeAnimation* etape = moteur.etapeCourante())
    {
        // The dragged element may not exist in the new picture.
        annulerGlisse();
        etape->appliquer(visualiseur);
        message = etape->message;

        if (lecon)
        {
            lecon->programme = etape->programme;
            lecon->retour.reset();
        }

        // The run is over: back to the real structure, keeping the highlights.
        if (!moteur.estEnCours() && etape->programme)
        {
            const Instantane vivant = instantaneVivant();
            const Surbrillance traduite = traduireCles(etape->surbrillance, etape->etat, vivant);
            visualiseur.afficher(vivant, traduite);
        }
    }
}

void Controleur::jouer(std::vector<EtapeAnimation> etapes, const std::string& cleNomAlgorithme)
{
    if (etapes.empty())
        return;

    cleAlgorithme = cleNomAlgorithme;
    moteur.chargerEtapes(std::move(etapes));
    moteur.demarrer();
    etaitEnCours = true;
    appliquerEtape();
}

void Controleur::afficherDirect(const Surbrillance& surbrillance, const std::string& cle,
                                std::vector<std::string> arguments, TypeMessage type)
{
    EtapeAnimation etape;
    etape.type = TypeEtape::Visiter;
    etape.etat = instantaneVivant();
    etape.surbrillance = surbrillance;
    etape.message = {cle, std::move(arguments), type};
    etape.poids = 1.4f;
    jouer({etape});
}

int Controleur::aleatoire(int minimum, int maximum)
{
    return std::uniform_int_distribution<int>(minimum, maximum)(generateur);
}

void Controleur::setSurAccueil(std::function<void()> action)
{
    surAccueil = std::move(action);
}

void Controleur::retourAccueil()
{
    if (lecon)
        fermerLecon();

    moteur.arreter();

    if (surAccueil)
        surAccueil();
}

void Controleur::ouvrir(TypeStructure type)
{
    selectionnerStructure(type);
    visualiseur.reinitialiser();
    information("msg.pret");
}

void Controleur::redimensionner(sf::Vector2u taille)
{
    interface.disposer(sf::Vector2f(taille));
    visualiseur.setZone(interface.getZoneCanvas(), interface.getZoneCanvasLibre().size);
}

void Controleur::appliquerTheme()
{
    interface.demanderReconstruction();
    redimensionner(sf::Vector2u(interface.getTaille()));
}

void Controleur::mettreAJour(float dt)
{
    temps += dt;

    // While playing, a question may be asked just before the next step.
    if (moteur.vaAvancer(dt))
        poserQuestion();

    const bool changement = moteur.mettreAJour(dt);

    if (changement || (etaitEnCours && !moteur.estEnCours()))
        appliquerEtape();

    etaitEnCours = moteur.estEnCours();

    // Outside an animation the canvas always shows the real structure.
    if (!moteur.estEnCours())
        visualiseur.afficherVivant(instantaneVivant());

    visualiseur.mettreAJour(dt);
    interface.mettreAJour(dt);
}

void Controleur::dessiner(sf::RenderTarget& cible)
{
    visualiseur.dessiner(cible);
    interface.dessiner(cible);
}

void Controleur::dessinerPopups(sf::RenderTarget& cible) const
{
    interface.dessinerPopups(cible);
}

void Controleur::selectionnerStructure(TypeStructure type)
{
    if (type == typeActif)
        return;

    if (lecon)
        fermerLecon();

    moteur.arreter();
    moteur.chargerEtapes({});
    cleAlgorithme.clear();

    structuresEnAttente[typeActif] = std::move(structureActive);

    auto it = structuresEnAttente.find(type);
    if (it != structuresEnAttente.end() && it->second)
    {
        structureActive = std::move(it->second);
        structuresEnAttente.erase(it);
    }
    else
    {
        structureActive = creerStructure(type);
    }

    typeActif = type;
    debutGlisse.reset();
    sommetDeplace.reset();
    sourceNouvelleArete.reset();
    selection.reset();
    visualiseur.reinitialiser();
    visualiseur.definirSurbrillance({});
    information("msg.selectionStructure", {cleNom(type)});
    interface.demanderReconstruction();
}

TypeStructure Controleur::getTypeActif() const
{
    return typeActif;
}

const Message& Controleur::getMessage() const
{
    return message;
}

const MoteurAnimation& Controleur::getMoteur() const
{
    return moteur;
}

const std::string& Controleur::getCleAlgorithme() const
{
    return cleAlgorithme;
}

const StructureDonnees& Controleur::getStructureActive() const
{
    return *structureActive;
}

Traduction& Controleur::getTraduction()
{
    return traduction;
}

sf::Vector2f Controleur::positionElement(int cle) const
{
    return visualiseur.positionEcranSommet(cle);
}

void Controleur::champManquant(const std::string& cleChamp)
{
    erreur("err.champRequis", {"@" + cleChamp});
}

// ==========================================
// PLAYBACK
// ==========================================

void Controleur::basculerLecture()
{
    if (lecon && lecon->question)
        return;

    if (moteur.estEnCours())
    {
        moteur.basculerPause();
    }
    else if (moteur.aDesEtapes())
    {
        // Replay
        if (lecon)
        {
            predicteur.recommencer();
            lecon->justes = lecon->posees = 0;
            interface.nouvelleLecon();
        }

        moteur.demarrer();
        etaitEnCours = true;
        appliquerEtape();
    }
}

void Controleur::etapeSuivante()
{
    if (!moteur.aDesEtapes())
        return;

    // Asking for the next step instead of answering gives the answer.
    if (lecon && lecon->question)
    {
        passerQuestion();
        return;
    }

    if (poserQuestion())
        return;

    moteur.etapeSuivante();
    etaitEnCours = moteur.estEnCours();
    appliquerEtape();
}

void Controleur::etapePrecedente()
{
    if (!moteur.aDesEtapes())
        return;

    if (lecon)
        lecon->question.reset();

    moteur.etapePrecedente();
    etaitEnCours = moteur.estEnCours();
    appliquerEtape();
}

void Controleur::terminerAnimation()
{
    if (!moteur.estEnCours())
        return;

    if (lecon)
        lecon->question.reset();

    moteur.terminer();
    etaitEnCours = false;
    appliquerEtape();
}

void Controleur::reglerVitesse(float vitesse)
{
    moteur.reglerVitesse(vitesse);
}

// ==========================================
// COMMON OPERATIONS
// ==========================================

void Controleur::vider()
{
    preparerOperation();
    structureActive->vider();
    sourceNouvelleArete.reset();
    succes("msg.vide");
}

void Controleur::remplirAleatoirement()
{
    preparerOperation();
    structureActive->vider();

    switch (typeActif)
    {
        case TypeStructure::Array:
        {
            auto& tableau = structure<Array>();
            for (int i = 0; i < 8; i++)
                tableau.inserer(i, aleatoire(1, 99));
            break;
        }

        case TypeStructure::LinkedList:
        {
            auto& liste = structure<LinkedList>();
            for (int i = 0; i < 6; i++)
                liste.insererFin(aleatoire(1, 99));
            break;
        }

        case TypeStructure::Stack:
        {
            auto& pile = structure<Stack>();
            for (int i = 0; i < 6; i++)
                pile.push(aleatoire(1, 99));
            break;
        }

        case TypeStructure::Queue:
        {
            auto& file = structure<Queue>();
            for (int i = 0; i < 7; i++)
                file.enqueue(aleatoire(1, 99));
            break;
        }

        case TypeStructure::BinarySearchTree:
        {
            auto& arbre = structure<BinarySearchTree>();
            while (arbre.getTaille() < 10)
                arbre.inserer(aleatoire(1, 99));
            break;
        }

        case TypeStructure::Graph:
        {
            auto& graphe = structure<Graph>();
            const int n = 6;

            for (int id = 1; id <= n; id++)
                graphe.ajouterSommet(id);

            // A cycle keeps every vertex reachable, then a few random shortcuts.
            for (int id = 1; id <= n; id++)
                graphe.ajouterArete(id, id % n + 1, aleatoire(1, 15));

            for (int k = 0; k < 4; k++)
                graphe.ajouterArete(aleatoire(1, n), aleatoire(1, n), aleatoire(1, 15));

            grapheDisposerEnCercle();
            break;
        }
    }

    visualiseur.reinitialiser();
    succes("msg.aleatoire");
}

bool Controleur::lancerAlgorithme(IdAlgorithme id, std::optional<int> parametre)
{
    // Read before preparerOperation() clears the selection.
    if (GestionnaireAlgorithmes::aBesoinParametre(id) && !parametre && typeActif == TypeStructure::Graph)
        parametre = selection;

    if (GestionnaireAlgorithmes::aBesoinParametre(id) && !parametre)
    {
        champManquant(typeActif == TypeStructure::Graph ? "champ.source" : "champ.valeur");
        return false;
    }

    return lancer(id, parametre.value_or(0));
}

bool Controleur::lancer(IdAlgorithme id, int a, int b)
{
    preparerOperation();

    ResultatAlgorithme resultat = gestionnaire.executer(id, *structureActive, a, b);

    if (!resultat.ok)
    {
        message = resultat.erreur;
        return false;
    }

    // Reading a line, its effect and its explanation takes longer than
    // watching a box move.
    for (EtapeAnimation& etape : resultat.etapes)
        etape.poids = apprentissage ? 4.5f : 1.1f;

    moteur.setSeulementMajeures(!apprentissage || detailOperations);

    if (apprentissage)
    {
        lecon = EtatLecon{};
        lecon->cleNom = resultat.cleNom;
        lecon->code = std::move(resultat.code);
        predicteur.recommencer();
        visualiseur.setLecon(true);
        interface.nouvelleLecon();
        redimensionner(sf::Vector2u(interface.getTaille()));
    }

    jouer(std::move(resultat.etapes), resultat.cleNom);

    // The student sets the pace; Play is one key away.
    if (apprentissage)
        moteur.mettreEnPause();

    return true;
}

// ==========================================
// LEARNING
// ==========================================

const std::optional<EtatLecon>& Controleur::getLecon() const
{
    return lecon;
}

bool Controleur::estEnApprentissage() const
{
    return apprentissage;
}

bool Controleur::estEnPrediction() const
{
    return prediction;
}

bool Controleur::estEnDetailOperations() const
{
    return detailOperations;
}

void Controleur::basculerApprentissage()
{
    apprentissage = !apprentissage;
    information(apprentissage ? "msg.modeApprentissage" : "msg.modeLibre");
}

void Controleur::basculerPrediction()
{
    prediction = !prediction;

    if (lecon && !prediction)
        lecon->question.reset();

    redimensionner(sf::Vector2u(interface.getTaille()));
}

void Controleur::basculerDetail()
{
    detailOperations = !detailOperations;
    moteur.setSeulementMajeures(detailOperations);

    if (lecon)
        lecon->question.reset();

    redimensionner(sf::Vector2u(interface.getTaille()));
}

void Controleur::fermerLecon()
{
    lecon.reset();
    moteur.arreter();
    moteur.chargerEtapes({});
    etaitEnCours = false;
    cleAlgorithme.clear();
    visualiseur.setLecon(false);
    visualiseur.afficher(instantaneVivant(), {});
    redimensionner(sf::Vector2u(interface.getTaille()));
    interface.demanderReconstruction();
    information("msg.pret");
}

// Returns true when a question is now waiting for an answer.
bool Controleur::poserQuestion()
{
    if (!lecon || !prediction || lecon->question || !moteur.estEnCours())
        return false;

    const EtapeAnimation* courante = moteur.etapeCourante();
    const EtapeAnimation* suivante = moteur.etapeAVenir();

    if (!courante || !suivante)
        return false;

    std::optional<Question> question = predicteur.proposer(*courante, *suivante);

    // "Which line runs next?" has no fair answer when lines are skipped.
    if (!question || (detailOperations && question->type == TypeQuestion::LigneSuivante))
        return false;

    lectureAvantQuestion = !moteur.estEnPause();
    moteur.mettreEnPause();
    lecon->question = question;
    lecon->retour.reset();
    return true;
}

// Shows the step the question was about, with the verdict.
void Controleur::conclureQuestion(bool juste)
{
    const Question question = *lecon->question;
    lecon->question.reset();
    predicteur.noter(question, juste && question.essais == 0);

    moteur.etapeSuivante();
    etaitEnCours = moteur.estEnCours();
    appliquerEtape();

    lecon->justes = predicteur.getJustes();
    lecon->posees = predicteur.getPosees();
    lecon->retourPositif = juste;
    lecon->retour = juste ? TexteBilingue{"Exact !", "Correct!", {}}
                          : TexteBilingue{"La réponse :", "The answer:", {}};

    if (lectureAvantQuestion)
        moteur.reprendre();
}

void Controleur::refuserReponse()
{
    // Two mistakes: showing what happens teaches more than a third guess.
    if (++lecon->question->essais >= 2)
        conclureQuestion(false);
}

void Controleur::passerQuestion()
{
    if (lecon && lecon->question)
        conclureQuestion(false);
}

void Controleur::repondreCondition(bool reponse)
{
    if (lecon && lecon->question && lecon->question->type == TypeQuestion::Condition)
        conclureQuestion(reponse == lecon->question->reponseBool);
}

void Controleur::repondreLigne(int ligne)
{
    if (!lecon || !lecon->question || lecon->question->type != TypeQuestion::LigneSuivante)
        return;

    if (ligne == lecon->question->reponseLigne)
        conclureQuestion(true);
    else
        refuserReponse();
}

void Controleur::repondreCible(std::optional<int> cle)
{
    if (!lecon || !lecon->question || lecon->question->type != TypeQuestion::Cible)
        return;

    if (cle == lecon->question->reponseCible)
        conclureQuestion(true);
    else
        refuserReponse();
}

// ==========================================
// ARRAY
// ==========================================

bool Controleur::arrayInserer(std::optional<int> indice, int valeur)
{
    const int taille = structureActive->getTaille();
    const int position = indice.value_or(taille);

    if (taille >= LIMITE_TABLEAU)
    {
        erreur("err.plein", {s(LIMITE_TABLEAU)});
        return false;
    }

    if (position < 0 || position > taille)
    {
        erreur("err.indice", {s(position), s(taille)});
        return false;
    }

    return lancer(IdAlgorithme::TableauInserer, position, valeur);
}

bool Controleur::arraySupprimer(int indice)
{
    if (!structureActive->estVide() && (indice < 0 || indice >= structureActive->getTaille()))
    {
        erreur("err.indice", {s(indice), s(structureActive->getTaille() - 1)});
        return false;
    }

    return lancer(IdAlgorithme::TableauSupprimer, indice);
}

bool Controleur::arrayRechercher(int valeur)
{
    return lancer(IdAlgorithme::RechercheLineaire, valeur);
}

bool Controleur::arrayLire(int indice)
{
    if (!structureActive->estVide() && (indice < 0 || indice >= structureActive->getTaille()))
    {
        erreur("err.indice", {s(indice), s(structureActive->getTaille() - 1)});
        return false;
    }

    return lancer(IdAlgorithme::TableauLire, indice);
}

// ==========================================
// LINKED LIST
// ==========================================

bool Controleur::listeInsererTete(int valeur)
{
    return listeInsererPosition(0, valeur);
}

bool Controleur::listeInsererQueue(int valeur)
{
    if (structureActive->getTaille() >= LIMITE_LISTE)
    {
        erreur("err.plein", {s(LIMITE_LISTE)});
        return false;
    }

    return lancer(IdAlgorithme::ListeInsererQueue, 0, valeur);
}

bool Controleur::listeInsererPosition(int position, int valeur)
{
    const int taille = structureActive->getTaille();

    if (taille >= LIMITE_LISTE)
    {
        erreur("err.plein", {s(LIMITE_LISTE)});
        return false;
    }

    if (position < 0 || position > taille)
    {
        erreur("err.position", {s(position), s(taille)});
        return false;
    }

    return lancer(IdAlgorithme::ListeInserer, position, valeur);
}

bool Controleur::listeSupprimer(int position)
{
    if (!structureActive->estVide() && (position < 0 || position >= structureActive->getTaille()))
    {
        erreur("err.position", {s(position), s(structureActive->getTaille() - 1)});
        return false;
    }

    return lancer(IdAlgorithme::ListeSupprimer, position);
}

bool Controleur::listeRechercher(int valeur)
{
    return lancer(IdAlgorithme::RechercheLineaire, valeur);
}

// ==========================================
// STACK
// ==========================================

bool Controleur::pileEmpiler(int valeur)
{
    if (structureActive->getTaille() >= LIMITE_PILE)
    {
        erreur("err.plein", {s(LIMITE_PILE)});
        return false;
    }

    return lancer(IdAlgorithme::PileEmpiler, valeur);
}

bool Controleur::pileDepiler()
{
    return lancer(IdAlgorithme::PileDepiler);
}

bool Controleur::pileSommet()
{
    return lancer(IdAlgorithme::PileSommet);
}

// ==========================================
// QUEUE
// ==========================================

bool Controleur::fileEnfiler(int valeur)
{
    if (structureActive->getTaille() >= LIMITE_FILE)
    {
        erreur("err.plein", {s(LIMITE_FILE)});
        return false;
    }

    return lancer(IdAlgorithme::FileEnfiler, valeur);
}

bool Controleur::fileDefiler()
{
    return lancer(IdAlgorithme::FileDefiler);
}

bool Controleur::filePremier()
{
    return lancer(IdAlgorithme::FilePremier);
}

// ==========================================
// BINARY SEARCH TREE
// ==========================================

bool Controleur::arbreInserer(int valeur)
{
    if (structureActive->getTaille() >= LIMITE_ARBRE)
    {
        erreur("err.plein", {s(LIMITE_ARBRE)});
        return false;
    }

    return lancer(IdAlgorithme::ArbreInserer, valeur);
}

bool Controleur::arbreSupprimer(int valeur)
{
    return lancer(IdAlgorithme::ArbreSupprimer, valeur);
}

bool Controleur::arbreRechercher(int valeur)
{
    return lancer(IdAlgorithme::ArbreRechercher, valeur);
}

// ==========================================
// GRAPH
// ==========================================

int Controleur::plusPetitIdLibre() const
{
    const auto& graphe = dynamic_cast<const Graph&>(*structureActive);
    int id = 1;

    while (graphe.contientSommet(id))
        id++;

    return id;
}

sf::Vector2f Controleur::positionLibre(const Graph& graphe) const
{
    const sf::Vector2f taille = visualiseur.getTailleReference();
    const sf::Vector2f centre(taille.x / 2.f, taille.y / 2.f + 4.f);
    const float rayonMax = std::max(60.f, std::min(taille.x - 160.f, taille.y - 200.f) / 2.f);
    const float distanceMin = Visualiseur::RAYON_SOMMET * 3.f;

    auto estLibre = [&](sf::Vector2f p)
    {
        for (const auto& sommet : graphe.getSommets())
        {
            const sf::Vector2f autre = visualiseur.limiterAuCanvas({sommet->x, sommet->y});
            if (std::hypot(p.x - autre.x, p.y - autre.y) < distanceMin)
                return false;
        }
        return true;
    };

    // Try slots on concentric rings first, so new vertices land in a tidy pattern.
    const std::pair<float, int> anneaux[] = {{1.f, 12}, {0.55f, 8}, {0.f, 1}};

    for (const auto& [facteur, emplacements] : anneaux)
    {
        for (int k = 0; k < emplacements; k++)
        {
            const float angle = -PI / 2.f + 2.f * PI * static_cast<float>(k) / static_cast<float>(emplacements);
            const sf::Vector2f p = visualiseur.limiterAuCanvas(
                {centre.x + rayonMax * facteur * std::cos(angle),
                 centre.y + rayonMax * facteur * std::sin(angle)});

            if (estLibre(p))
                return p;
        }
    }

    for (int essai = 0; essai < 300; essai++)
    {
        std::mt19937 copie(static_cast<unsigned int>(essai * 7919 + graphe.getTaille()));
        std::uniform_real_distribution<float> x(0.f, taille.x);
        std::uniform_real_distribution<float> y(0.f, taille.y);
        const sf::Vector2f p = visualiseur.limiterAuCanvas({x(copie), y(copie)});

        if (estLibre(p))
            return p;
    }

    return centre;
}

bool Controleur::grapheAjouterSommet(int id, std::optional<sf::Vector2f> positionLocale)
{
    preparerOperation();
    auto& graphe = structure<Graph>();

    if (graphe.contientSommet(id))
    {
        Surbrillance surbrillance;
        surbrillance.elements[id] = EtatVisuel::Trouve;
        afficherDirect(surbrillance, "err.sommetExiste", {s(id)}, TypeMessage::Erreur);
        return false;
    }

    if (graphe.getTaille() >= LIMITE_GRAPHE)
    {
        erreur("err.plein", {s(LIMITE_GRAPHE)});
        return false;
    }

    const sf::Vector2f position = positionLocale ? *positionLocale : positionLibre(graphe);
    graphe.ajouterSommet(id, position.x, position.y);

    Surbrillance surbrillance;
    surbrillance.elements[id] = EtatVisuel::Actif;
    afficherDirect(surbrillance, "msg.sommetAjoute", {s(id)}, TypeMessage::Succes);
    return true;
}

bool Controleur::grapheSupprimerSommet(int id)
{
    preparerOperation();

    if (!structure<Graph>().supprimerSommet(id))
    {
        erreur("err.sommetAbsent", {s(id)});
        return false;
    }

    succes("msg.sommetSupprime", {s(id)});
    return true;
}

bool Controleur::grapheAjouterArete(int source, int destination, int poids)
{
    preparerOperation();
    auto& graphe = structure<Graph>();

    if (!graphe.contientSommet(source))
    {
        erreur("err.sommetAbsent", {s(source)});
        return false;
    }

    if (!graphe.contientSommet(destination))
    {
        erreur("err.sommetAbsent", {s(destination)});
        return false;
    }

    if (source == destination)
    {
        erreur("err.boucle");
        return false;
    }

    if (poids < 0)
    {
        erreur("err.poidsNegatif");
        return false;
    }

    if (graphe.contientArete(source, destination))
    {
        Surbrillance surbrillance;
        surbrillance.aretes.insert({source, destination});
        afficherDirect(surbrillance, "err.areteExiste", {s(source), s(destination)}, TypeMessage::Erreur);
        return false;
    }

    graphe.ajouterArete(source, destination, poids);

    Surbrillance surbrillance;
    surbrillance.aretes.insert({source, destination});
    surbrillance.elements[source] = EtatVisuel::Actif;
    surbrillance.elements[destination] = EtatVisuel::Actif;
    afficherDirect(surbrillance, "msg.areteAjoutee", {s(source), s(destination), s(poids)}, TypeMessage::Succes);
    return true;
}

bool Controleur::grapheSupprimerArete(int source, int destination)
{
    preparerOperation();

    if (!structure<Graph>().supprimerArete(source, destination))
    {
        erreur("err.areteAbsente", {s(source), s(destination)});
        return false;
    }

    succes("msg.areteSupprimee", {s(source), s(destination)});
    return true;
}

void Controleur::grapheDisposerEnCercle()
{
    if (lecon)
        fermerLecon();

    auto& graphe = structure<Graph>();

    std::vector<int> ids;
    for (const auto& sommet : graphe.getSommets())
        ids.push_back(sommet->id);

    std::sort(ids.begin(), ids.end());

    const sf::Vector2f taille = visualiseur.getTailleReference();
    const sf::Vector2f centre(taille.x / 2.f, taille.y / 2.f + 4.f);
    const float rayon = std::max(60.f, std::min(taille.x - 160.f, taille.y - 200.f) / 2.f);
    const std::size_t n = ids.size();

    for (std::size_t i = 0; i < n; i++)
    {
        const float angle = -PI / 2.f + 2.f * PI * static_cast<float>(i) / static_cast<float>(n);
        const sf::Vector2f p = n == 1
            ? centre
            : sf::Vector2f(centre.x + rayon * std::cos(angle), centre.y + rayon * std::sin(angle));
        const sf::Vector2f limite = visualiseur.limiterAuCanvas(p);
        graphe.deplacerSommet(ids[i], limite.x, limite.y);
    }

    information("msg.cercle");
}

bool Controleur::grapheModifierPoids(int source, int destination, int poids)
{
    preparerOperation();
    auto& graphe = structure<Graph>();

    if (poids < 0)
    {
        erreur("err.poidsNegatif");
        return false;
    }

    if (!graphe.supprimerArete(source, destination))
    {
        erreur("err.areteAbsente", {s(source), s(destination)});
        return false;
    }

    graphe.ajouterArete(source, destination, poids);

    Surbrillance surbrillance;
    surbrillance.aretes.insert({source, destination});
    afficherDirect(surbrillance, "msg.poidsModifie", {s(source), s(destination), s(poids)}, TypeMessage::Succes);
    return true;
}

// ==========================================
// MOUSE AND KEYBOARD ON THE CANVAS
// ==========================================

void Controleur::gererEvenement(const sf::Event& evenement)
{
    if (interface.gererEvenement(evenement))
        return;

    gererSourisCanvas(evenement);
    gererClavier(evenement);
}

void Controleur::selectionner(std::optional<int> cle)
{
    selection = cle;
    visualiseur.setSelection(cle);

    if (!cle)
        return;

    const Instantane& vue = visualiseur.getAffiche();

    switch (typeActif)
    {
        case TypeStructure::BinarySearchTree:
            information("msg.selArbre", {s(*cle)});
            break;

        case TypeStructure::Graph:
            information("msg.selSommet", {s(*cle)});
            break;

        default:
            if (*cle >= 0 && *cle < static_cast<int>(vue.valeurs.size()))
                information("msg.selLineaire", {s(*cle), s(vue.valeurs[*cle])});
            break;
    }
}

void Controleur::supprimerSelection()
{
    if (!selection)
        return;

    const int cle = *selection;

    switch (typeActif)
    {
        case TypeStructure::Array:            arraySupprimer(cle); break;
        case TypeStructure::LinkedList:       listeSupprimer(cle); break;
        case TypeStructure::BinarySearchTree: arbreSupprimer(cle); break;
        case TypeStructure::Graph:            grapheSupprimerSommet(cle); break;

        case TypeStructure::Stack:
            if (cle == structureActive->getTaille() - 1)
                pileDepiler();
            else
                erreur("err.pileSommetSeulement");
            break;

        case TypeStructure::Queue:
            if (cle == 0)
                fileDefiler();
            else
                erreur("err.fileDebutSeulement");
            break;
    }
}

bool Controleur::arrayDeplacer(int origine, int destination)
{
    preparerOperation();
    auto& tableau = structure<Array>();

    if (!tableau.deplacer(origine, destination))
        return false;

    visualiseur.permuter(origine, destination);

    Surbrillance surbrillance;
    surbrillance.elements[destination] = EtatVisuel::Actif;
    afficherDirect(surbrillance, "msg.deplace", {s(tableau.obtenir(destination)), s(origine), s(destination)},
                   TypeMessage::Succes);
    return true;
}

bool Controleur::listeDeplacer(int origine, int destination)
{
    preparerOperation();
    auto& liste = structure<LinkedList>();

    if (!liste.deplacer(origine, destination))
        return false;

    visualiseur.permuter(origine, destination);

    Surbrillance surbrillance;
    surbrillance.elements[destination] = EtatVisuel::Actif;
    afficherDirect(surbrillance, "msg.deplaceListe", {s(liste.obtenir(destination)), s(origine), s(destination)},
                   TypeMessage::Succes);
    return true;
}

// ==========================================
// DRAG AND DROP
// ==========================================

void Controleur::suivreGlisse(sf::Vector2f point)
{
    if (!visualiseur.getGlisse())
    {
        // A small movement is still a click.
        if (std::hypot(point.x - debutGlisse->point.x, point.y - debutGlisse->point.y) < 6.f)
            return;

        visualiseur.definirSurbrillance({});
        visualiseur.setSurvol(std::nullopt);
        visualiseur.commencerGlisse(debutGlisse->cle, debutGlisse->point);
    }

    visualiseur.deplacerGlisse(point);

    const auto& glisse = visualiseur.getGlisse();
    if (!glisse)
        return;

    const int cle = glisse->cle;
    const std::vector<int>& valeurs = visualiseur.getAffiche().valeurs;

    switch (typeActif)
    {
        case TypeStructure::Array:
        case TypeStructure::LinkedList:
            information("msg.glisse", {s(valeurs[cle]), s(cle), s(glisse->destination)});
            break;

        case TypeStructure::Stack:
            if (cle != static_cast<int>(valeurs.size()) - 1)
                information("err.pileSommetSeulement");
            else
                information(glisse->sorti ? "msg.glisseDepiler" : "msg.glissePile", {s(valeurs[cle])});
            break;

        case TypeStructure::Queue:
            if (cle != 0)
                information("err.fileDebutSeulement");
            else
                information(glisse->sorti ? "msg.glisseDefiler" : "msg.glisseFile", {s(valeurs[cle])});
            break;

        case TypeStructure::BinarySearchTree:
            information("msg.glisseArbre", {s(cle)});
            break;

        case TypeStructure::Graph:
            break;
    }
}

void Controleur::deposerGlisse()
{
    const Visualiseur::Glisse glisse = *visualiseur.getGlisse();
    annulerGlisse();

    switch (typeActif)
    {
        case TypeStructure::Array:
            if (glisse.destination != glisse.cle)
                arrayDeplacer(glisse.cle, glisse.destination);
            else
                information("msg.glisseAnnulee");
            break;

        case TypeStructure::LinkedList:
            if (glisse.destination != glisse.cle)
                listeDeplacer(glisse.cle, glisse.destination);
            else
                information("msg.glisseAnnulee");
            break;

        // The element was already taken out by hand, so it just disappears.
        case TypeStructure::Stack:
            if (glisse.sorti)
            {
                preparerOperation();
                const int valeur = structure<Stack>().peek();
                structure<Stack>().pop();
                visualiseur.retirer(glisse.cle);
                afficherDirect({}, "msg.depile", {s(valeur)}, TypeMessage::Succes);
            }
            break;

        case TypeStructure::Queue:
            if (glisse.sorti)
            {
                preparerOperation();
                const int valeur = structure<Queue>().front();
                structure<Queue>().dequeue();
                visualiseur.retirer(glisse.cle);
                afficherDirect({}, "msg.defile", {s(valeur)}, TypeMessage::Succes);
            }
            break;

        case TypeStructure::BinarySearchTree:
        {
            const std::vector<int> tries = structure<BinarySearchTree>().parcoursInfixe();
            const auto it = std::find(tries.begin(), tries.end(), glisse.cle);

            if (it == tries.end())
                break;

            information("msg.arbreFixe", {s(glisse.cle), it == tries.begin() ? "−∞" : s(*(it - 1)),
                                          it + 1 == tries.end() ? "+∞" : s(*(it + 1))});
            break;
        }

        case TypeStructure::Graph:
            break;
    }
}

void Controleur::annulerGlisse()
{
    debutGlisse.reset();
    visualiseur.terminerGlisse();
}

void Controleur::gererSourisCanvas(const sf::Event& evenement)
{
    const sf::FloatRect zone = visualiseur.getZone();

    if (evenement.is<sf::Event::FocusLost>())
    {
        annulerGlisse();
        sommetDeplace.reset();
        visualiseur.setSommetEnDeplacement(std::nullopt);
        return;
    }

    if (const auto* mouvement = evenement.getIf<sf::Event::MouseMoved>())
    {
        const sf::Vector2f point(mouvement->position);

        if (debutGlisse)
        {
            suivreGlisse(point);
            return;
        }

        if (sommetDeplace && typeActif == TypeStructure::Graph)
        {
            const sf::Vector2f local = visualiseur.limiterAuCanvas(visualiseur.versLocal(point) - decalageDeplacement);
            structure<Graph>().deplacerSommet(*sommetDeplace, local.x, local.y);
        }
        else if (zone.contains(point))
        {
            visualiseur.setSurvol(visualiseur.elementA(point));
        }
        else
        {
            visualiseur.setSurvol(std::nullopt);
        }

        visualiseur.setApercuArete(sourceNouvelleArete, point);
        return;
    }

    if (const auto* clic = evenement.getIf<sf::Event::MouseButtonPressed>())
    {
        const sf::Vector2f point(clic->position);

        // Any other button pressed during a drag cancels it.
        if (visualiseur.getGlisse())
        {
            annulerGlisse();
            information("msg.glisseAnnulee");
            return;
        }

        if (!zone.contains(point))
            return;

        // The picture on screen is an animation frame: finish it first so the
        // click lands on what is really there.
        if (moteur.estEnCours() && !lecon)
            terminerAnimation();

        if (!moteur.estEnCours())
            visualiseur.afficherVivant(instantaneVivant());

        if (!visualiseur.estAJour())
            return;

        if (moteur.estEnCours())
        {
            if (lecon->question && lecon->question->type == TypeQuestion::Cible)
            {
                if (const std::optional<int> element = visualiseur.elementA(point))
                    repondreCible(element);
            }
            return;
        }

        if (clic->button == sf::Mouse::Button::Right)
        {
            ouvrirMenuContextuel(point);
            return;
        }

        if (clic->button != sf::Mouse::Button::Left)
            return;

        const std::optional<int> cle = visualiseur.elementA(point);

        if (sourceNouvelleArete)
        {
            if (cle && *cle != *sourceNouvelleArete)
            {
                terminerArete(*cle);
            }
            else
            {
                sourceNouvelleArete.reset();
                visualiseur.setApercuArete(std::nullopt, point);
                information("msg.areteAnnulee");
            }
            return;
        }

        if (cle)
        {
            selectionner(cle);

            if (typeActif == TypeStructure::Graph)
            {
                sommetDeplace = cle;
                visualiseur.setSommetEnDeplacement(cle);

                const sf::Vector2f centre = visualiseur.positionEcranSommet(*cle);
                decalageDeplacement = visualiseur.versLocal(point) - visualiseur.versLocal(centre);
            }
            else
            {
                debutGlisse = DebutGlisse{*cle, point};
            }

            return;
        }

        selectionner(std::nullopt);

        const bool doubleClic = temps - tempsDernierClic < 0.35f &&
                                std::hypot(point.x - positionDernierClic.x, point.y - positionDernierClic.y) < 8.f;

        if (doubleClic && typeActif == TypeStructure::Graph)
            ajouterSommetIci(point);

        tempsDernierClic = temps;
        positionDernierClic = point;
        return;
    }

    if (const auto* relache = evenement.getIf<sf::Event::MouseButtonReleased>())
    {
        if (relache->button == sf::Mouse::Button::Left)
        {
            if (visualiseur.getGlisse())
                deposerGlisse();

            debutGlisse.reset();
            sommetDeplace.reset();
            visualiseur.setSommetEnDeplacement(std::nullopt);
        }
    }
}

void Controleur::gererClavier(const sf::Event& evenement)
{
    const auto* touche = evenement.getIf<sf::Event::KeyPressed>();

    if (!touche || interface.champActif())
        return;

    if (visualiseur.getGlisse())
    {
        if (touche->code == sf::Keyboard::Key::Escape)
        {
            annulerGlisse();
            information("msg.glisseAnnulee");
        }
        return;
    }

    switch (touche->code)
    {
        case sf::Keyboard::Key::Space:     basculerLecture(); break;
        case sf::Keyboard::Key::Right:     etapeSuivante(); break;
        case sf::Keyboard::Key::Left:      etapePrecedente(); break;
        case sf::Keyboard::Key::Delete:
        case sf::Keyboard::Key::Backspace:
            if (!moteur.estEnCours())
                supprimerSelection();
            break;

        case sf::Keyboard::Key::Escape:
            if (lecon)
            {
                fermerLecon();
            }
            else if (sourceNouvelleArete)
            {
                sourceNouvelleArete.reset();
                visualiseur.setApercuArete(std::nullopt, {});
                information("msg.areteAnnulee");
            }
            else
            {
                selectionner(std::nullopt);
            }
            break;

        default:
            break;
    }
}

// ==========================================
// CONTEXT MENUS AND DIALOGS
// ==========================================

void Controleur::demanderValeur(const std::string& cleTitre, std::vector<std::string> argumentsTitre,
                                std::function<void(int)> action, const std::string& valeurParDefaut)
{
    interface.ouvrirDialogue(cleTitre, std::move(argumentsTitre),
                             {{"champ.valeur", "exemple.valeur", valeurParDefaut}},
                             [action](const std::vector<int>& valeurs) { action(valeurs[0]); });
}

void Controleur::ouvrirMenuContextuel(sf::Vector2f position)
{
    const std::optional<int> element = visualiseur.elementA(position);
    std::optional<std::pair<int, int>> arete;

    if (!element && typeActif == TypeStructure::Graph)
        arete = visualiseur.areteA(position);

    sourceNouvelleArete.reset();
    visualiseur.setApercuArete(std::nullopt, position);

    if (element)
        selectionner(element);
    else
        selectionner(std::nullopt);

    std::vector<ItemMenu> items;

    switch (typeActif)
    {
        case TypeStructure::Array:            items = menuTableau(element); break;
        case TypeStructure::LinkedList:       items = menuListe(element); break;
        case TypeStructure::Stack:            items = menuPile(element); break;
        case TypeStructure::Queue:            items = menuFile(element); break;
        case TypeStructure::BinarySearchTree: items = menuArbre(element); break;
        case TypeStructure::Graph:            items = menuGraphe(element, arete, position); break;
    }

    interface.ouvrirMenu(position, std::move(items));
}

namespace
{
    // Items shared by every "empty canvas" menu.
    void ajouterOutilsCommuns(std::vector<ItemMenu>& items, Controleur* controleur)
    {
        items.push_back(ItemMenu::separateur());
        items.push_back(ItemMenu::commande("menu.aleatoire", [controleur]() { controleur->remplirAleatoirement(); }));
        items.push_back(ItemMenu::danger("menu.vider", [controleur]() { controleur->vider(); }));
    }
}

std::vector<ItemMenu> Controleur::menuTableau(std::optional<int> element)
{
    std::vector<ItemMenu> items;
    const std::vector<int>& valeurs = visualiseur.getAffiche().valeurs;

    if (element && *element >= 0 && *element < static_cast<int>(valeurs.size()))
    {
        const int i = *element;
        const int v = valeurs[i];

        items.push_back(ItemMenu::titre("menu.titre.element", {s(i), s(v)}));
        items.push_back(ItemMenu::commande("menu.insererAvant", [this, i]()
        {
            demanderValeur("dialogue.insererIndice", {s(i)}, [this, i](int valeur) { arrayInserer(i, valeur); });
        }));
        items.push_back(ItemMenu::commande("menu.insererApres", [this, i]()
        {
            demanderValeur("dialogue.insererIndice", {s(i + 1)}, [this, i](int valeur) { arrayInserer(i + 1, valeur); });
        }));
        items.push_back(ItemMenu::separateur());
        items.push_back(ItemMenu::commande("menu.rechercherValeur", [this, v]() { arrayRechercher(v); }, true, {s(v)}));
        items.push_back(ItemMenu::danger("menu.supprimerElement", [this, i]() { arraySupprimer(i); }));
    }
    else
    {
        items.push_back(ItemMenu::titre("menu.titre.canvas"));
        items.push_back(ItemMenu::commande("menu.insererFin", [this]()
        {
            demanderValeur("dialogue.insererFin", {}, [this](int valeur) { arrayInserer(std::nullopt, valeur); });
        }));
        items.push_back(ItemMenu::commande("menu.insererDebut", [this]()
        {
            demanderValeur("dialogue.insererIndice", {"0"}, [this](int valeur) { arrayInserer(0, valeur); });
        }));
        items.push_back(ItemMenu::commande("menu.rechercher", [this]()
        {
            demanderValeur("dialogue.rechercher", {}, [this](int valeur) { arrayRechercher(valeur); });
        }));
        ajouterOutilsCommuns(items, this);
    }

    return items;
}

std::vector<ItemMenu> Controleur::menuListe(std::optional<int> element)
{
    std::vector<ItemMenu> items;
    const std::vector<int>& valeurs = visualiseur.getAffiche().valeurs;

    if (element && *element >= 0 && *element < static_cast<int>(valeurs.size()))
    {
        const int i = *element;
        const int v = valeurs[i];

        items.push_back(ItemMenu::titre("menu.titre.noeudListe", {s(i), s(v)}));
        items.push_back(ItemMenu::commande("menu.insererAvant", [this, i]()
        {
            demanderValeur("dialogue.insererPosition", {s(i)}, [this, i](int valeur) { listeInsererPosition(i, valeur); });
        }));
        items.push_back(ItemMenu::commande("menu.insererApres", [this, i]()
        {
            demanderValeur("dialogue.insererPosition", {s(i + 1)}, [this, i](int valeur) { listeInsererPosition(i + 1, valeur); });
        }));
        items.push_back(ItemMenu::separateur());
        items.push_back(ItemMenu::commande("menu.rechercherValeur", [this, v]() { listeRechercher(v); }, true, {s(v)}));
        items.push_back(ItemMenu::danger("menu.supprimerElement", [this, i]() { listeSupprimer(i); }));
    }
    else
    {
        items.push_back(ItemMenu::titre("menu.titre.canvas"));
        items.push_back(ItemMenu::commande("menu.insererTete", [this]()
        {
            demanderValeur("dialogue.insererTete", {}, [this](int valeur) { listeInsererTete(valeur); });
        }));
        items.push_back(ItemMenu::commande("menu.insererQueue", [this]()
        {
            demanderValeur("dialogue.insererQueue", {}, [this](int valeur) { listeInsererQueue(valeur); });
        }));
        items.push_back(ItemMenu::commande("menu.rechercher", [this]()
        {
            demanderValeur("dialogue.rechercher", {}, [this](int valeur) { listeRechercher(valeur); }) ;
        }));
        ajouterOutilsCommuns(items, this);
    }

    return items;
}

std::vector<ItemMenu> Controleur::menuPile(std::optional<int> element)
{
    std::vector<ItemMenu> items;
    const std::vector<int>& valeurs = visualiseur.getAffiche().valeurs;
    const bool aElement = element && *element >= 0 && *element < static_cast<int>(valeurs.size());
    const bool estSommet = aElement && *element == static_cast<int>(valeurs.size()) - 1;

    if (aElement)
        items.push_back(ItemMenu::titre("menu.titre.element", {s(*element), s(valeurs[*element])}));
    else
        items.push_back(ItemMenu::titre("menu.titre.canvas"));

    items.push_back(ItemMenu::commande("menu.empiler", [this]()
    {
        demanderValeur("dialogue.empiler", {}, [this](int valeur) { pileEmpiler(valeur); });
    }));
    items.push_back(ItemMenu::commande("menu.depiler", [this]() { pileDepiler(); }, !aElement || estSommet));
    items.push_back(ItemMenu::commande("menu.sommetPile", [this]() { pileSommet(); }));
    ajouterOutilsCommuns(items, this);
    return items;
}

std::vector<ItemMenu> Controleur::menuFile(std::optional<int> element)
{
    std::vector<ItemMenu> items;
    const std::vector<int>& valeurs = visualiseur.getAffiche().valeurs;
    const bool aElement = element && *element >= 0 && *element < static_cast<int>(valeurs.size());
    const bool estDebut = aElement && *element == 0;

    if (aElement)
        items.push_back(ItemMenu::titre("menu.titre.element", {s(*element), s(valeurs[*element])}));
    else
        items.push_back(ItemMenu::titre("menu.titre.canvas"));

    items.push_back(ItemMenu::commande("menu.enfiler", [this]()
    {
        demanderValeur("dialogue.enfiler", {}, [this](int valeur) { fileEnfiler(valeur); });
    }));
    items.push_back(ItemMenu::commande("menu.defiler", [this]() { fileDefiler(); }, !aElement || estDebut));
    items.push_back(ItemMenu::commande("menu.premier", [this]() { filePremier(); }));
    ajouterOutilsCommuns(items, this);
    return items;
}

std::vector<ItemMenu> Controleur::menuArbre(std::optional<int> element)
{
    std::vector<ItemMenu> items;

    if (element)
    {
        const int v = *element;

        items.push_back(ItemMenu::titre("menu.titre.noeud", {s(v)}));
        items.push_back(ItemMenu::commande("menu.insererValeur", [this]()
        {
            demanderValeur("dialogue.insererArbre", {}, [this](int valeur) { arbreInserer(valeur); });
        }));
        items.push_back(ItemMenu::commande("menu.rechercherValeur", [this, v]() { arbreRechercher(v); }, true, {s(v)}));
        items.push_back(ItemMenu::separateur());
        items.push_back(ItemMenu::commande("algo.infixe", [this]() { lancerAlgorithme(IdAlgorithme::ArbreInfixe, std::nullopt); }));
        items.push_back(ItemMenu::commande("algo.largeur", [this]() { lancerAlgorithme(IdAlgorithme::ArbreLargeur, std::nullopt); }));
        items.push_back(ItemMenu::separateur());
        items.push_back(ItemMenu::danger("menu.supprimerElement", [this, v]() { arbreSupprimer(v); }));
    }
    else
    {
        items.push_back(ItemMenu::titre("menu.titre.canvas"));
        items.push_back(ItemMenu::commande("menu.insererValeur", [this]()
        {
            demanderValeur("dialogue.insererArbre", {}, [this](int valeur) { arbreInserer(valeur); });
        }));
        items.push_back(ItemMenu::commande("menu.rechercher", [this]()
        {
            demanderValeur("dialogue.rechercher", {}, [this](int valeur) { arbreRechercher(valeur); });
        }));
        ajouterOutilsCommuns(items, this);
    }

    return items;
}

std::vector<ItemMenu> Controleur::menuGraphe(std::optional<int> sommet, std::optional<std::pair<int, int>> arete,
                                             sf::Vector2f position)
{
    std::vector<ItemMenu> items;

    if (sommet)
    {
        const int id = *sommet;

        items.push_back(ItemMenu::titre("menu.titre.sommet", {s(id)}));
        items.push_back(ItemMenu::commande("menu.ajouterArete", [this, id]() { commencerArete(id); }));
        items.push_back(ItemMenu::separateur());
        items.push_back(ItemMenu::commande("menu.lancerBFS", [this, id]() { lancerAlgorithme(IdAlgorithme::GrapheBFS, id); }));
        items.push_back(ItemMenu::commande("menu.lancerDFS", [this, id]() { lancerAlgorithme(IdAlgorithme::GrapheDFS, id); }));
        items.push_back(ItemMenu::commande("menu.lancerDijkstra", [this, id]() { lancerAlgorithme(IdAlgorithme::GrapheDijkstra, id); }));
        items.push_back(ItemMenu::separateur());
        items.push_back(ItemMenu::danger("menu.supprimerSommet", [this, id]() { grapheSupprimerSommet(id); }));
    }
    else if (arete)
    {
        const auto [source, destination] = *arete;
        int poids = 0;

        for (const AreteVue& a : visualiseur.getAffiche().aretes)
        {
            if (a.source == source && a.destination == destination)
                poids = a.poids;
        }

        items.push_back(ItemMenu::titre("menu.titre.arete", {s(source), s(destination), s(poids)}));
        items.push_back(ItemMenu::commande("menu.modifierPoids", [this, source, destination, poids]()
        {
            demanderValeur("dialogue.modifierPoids", {s(source), s(destination)},
                           [this, source, destination](int valeur) { grapheModifierPoids(source, destination, valeur); },
                           s(poids));
        }));
        items.push_back(ItemMenu::danger("menu.supprimerArete", [this, source, destination]()
        {
            grapheSupprimerArete(source, destination);
        }));
    }
    else
    {
        items.push_back(ItemMenu::titre("menu.titre.canvas"));
        items.push_back(ItemMenu::commande("menu.ajouterSommetIci", [this, position]() { ajouterSommetIci(position); }));
        items.push_back(ItemMenu::commande("menu.cercle", [this]() { grapheDisposerEnCercle(); }));
        items.push_back(ItemMenu::commande("algo.topologique", [this]()
        {
            lancerAlgorithme(IdAlgorithme::GrapheTopologique, std::nullopt);
        }));
        ajouterOutilsCommuns(items, this);
    }

    return items;
}

void Controleur::ajouterSommetIci(sf::Vector2f positionEcran)
{
    const sf::Vector2f local = visualiseur.limiterAuCanvas(visualiseur.versLocal(positionEcran));

    demanderValeur("dialogue.nouveauSommet", {}, [this, local](int id) { grapheAjouterSommet(id, local); },
                   s(plusPetitIdLibre()));
}

void Controleur::commencerArete(int source)
{
    sourceNouvelleArete = source;
    information("msg.areteDebut", {s(source)});
}

void Controleur::terminerArete(int destination)
{
    const int source = *sourceNouvelleArete;
    sourceNouvelleArete.reset();
    visualiseur.setApercuArete(std::nullopt, {});

    interface.ouvrirDialogue("dialogue.poids", {s(source), s(destination)},
                             {{"champ.poids", "exemple.un", "1"}},
                             [this, source, destination](const std::vector<int>& valeurs)
                             {
                                 grapheAjouterArete(source, destination, valeurs[0]);
                             });
}
