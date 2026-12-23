#include "dataviz/pedagogie/Traceur.h"

#include <algorithm>
#include <cctype>

namespace
{
    template <typename Conteneur>
    std::string liste(const Conteneur& valeurs)
    {
        std::string resultat = "[";

        for (int valeur : valeurs)
            resultat += (resultat.size() > 1 ? ", " : "") + std::to_string(valeur);

        return resultat + "]";
    }

    bool debutNom(char c)
    {
        return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
    }

    bool dansNom(char c)
    {
        return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
    }

    bool commencePar(const std::string& texte, const std::string& debut)
    {
        return texte.compare(0, debut.size(), debut) == 0;
    }
}

// ==========================================
// SCOPES
// ==========================================

Traceur::Cadre::Cadre(Traceur& traceur, std::string appel)
    : traceur(traceur)
{
    traceur.appels.push_back({traceur.prochainAppel++, std::move(appel)});
}

Traceur::Cadre::~Cadre()
{
    traceur.appels.pop_back();
}

Traceur::Traceur(const CodeSource& code, Capture capture)
    : code(code), capture(std::move(capture))
{
}

int Traceur::cadreCourant() const
{
    return appels.empty() ? 0 : appels.back().numero;
}

// ==========================================
// RECORDING
// ==========================================

void Traceur::pas(const std::string& instruction, TexteBilingue explication)
{
    enregistrerEtape({CodeSource::normaliser(instruction)}, instruction, std::move(explication), std::nullopt);
}

bool Traceur::comparer(const char* gauche, const char* operateur, const char* droite,
                       const std::string& valeurGauche, const std::string& valeurDroite, bool resultat)
{
    const std::string expression = std::string(gauche) + " " + operateur + " " + droite;
    const std::string n = CodeSource::normaliser(expression);

    enregistrerEtape({"if(" + n + ")", "while(" + n + ")", "elseif(" + n + ")"}, expression, {},
                     ConditionVue{expression, valeurGauche + " " + operateur + " " + valeurDroite, resultat});
    return resultat;
}

bool Traceur::tester(const char* expression, bool resultat)
{
    const std::string n = CodeSource::normaliser(expression);

    enregistrerEtape({"if(" + n + ")", "while(" + n + ")", "elseif(" + n + ")"}, expression, {},
                     ConditionVue{expression, substituer(expression), resultat});
    return resultat;
}

bool Traceur::entete(const std::string& texte, const char* condition, bool resultat)
{
    enregistrerEtape({CodeSource::normaliser(texte)}, texte, {},
                     ConditionVue{condition, substituer(condition), resultat});
    return resultat;
}

bool Traceur::tour(const std::string& texte, TexteBilingue explication)
{
    enregistrerEtape({CodeSource::normaliser(texte)}, texte, std::move(explication), std::nullopt);
    return true;
}

bool Traceur::expliquer(TexteBilingue explication)
{
    EtapeAnimation& etape = etapes.back();
    etape.programme->explication = explication;
    etape.message.texte = std::move(explication);
    return true;
}

void Traceur::enregistrerEtape(const std::vector<std::string>& formes, const std::string& instruction,
                               TexteBilingue explication, std::optional<ConditionVue> condition)
{
    EtatProgramme programme;
    programme.instruction = instruction;
    programme.explication = explication;
    programme.condition = condition;

    const std::vector<int> lignes = code.chercher(formes);

    if (lignes.empty())
        erreurs.push_back("not in the listing: " + instruction);
    else if (lignes.size() > 1 && rangDemande == 0)
        erreurs.push_back("ambiguous line, use rang(): " + instruction);
    else if (rangDemande > static_cast<int>(lignes.size()))
        erreurs.push_back("rang() too large: " + instruction);
    else
        programme.ligne = lignes[std::max(0, rangDemande - 1)];

    rangDemande = 0;

    // Reading the variables first lets newly created nodes be discovered
    // before the picture is taken.
    const EtapeAnimation* precedente = etapes.empty() ? nullptr : &etapes.back();
    const std::vector<VariableVue>& avant = dernieresVariables[cadreCourant()];
    bool designationChangee = false;

    for (const Observee& o : observees)
    {
        if (o.cadre != cadreCourant())
            continue;

        VariableVue v{o.nom, "", o.genre, o.cle(), false};
        v.valeur = o.lire();
        v.change = true;

        for (const VariableVue& ancienne : avant)
        {
            if (ancienne.nom == v.nom)
                v.change = ancienne.valeur != v.valeur || ancienne.cible != v.cible;
        }

        if (v.change && (v.genre == Genre::Noeud || v.genre == Genre::Sommet))
            designationChangee = true;

        programme.variables.push_back(v);
    }

    dernieresVariables[cadreCourant()] = programme.variables;

    for (const Appel& appel : appels)
        programme.pileAppels.push_back(appel.texte);

    EtapeAnimation etape;
    etape.type = condition ? TypeEtape::Comparer : TypeEtape::Visiter;
    etape.etat = capture();
    etape.surbrillance = durable;

    for (const VariableVue& v : programme.variables)
    {
        if (v.genre != Genre::Valeur && v.cible)
            etape.surbrillance.pointeurs[*v.cible].push_back(v.nom);
    }

    surligner(etape.surbrillance, instruction, condition.has_value());

    const bool litDonnees = condition && (instruction.find("->valeur") != std::string::npos ||
                                          instruction.find("elements[") != std::string::npos ||
                                          instruction.find("distance[") != std::string::npos);
    programme.majeure = !precedente || !(precedente->etat == etape.etat) || litDonnees || designationChangee ||
                        precedente->surbrillance.etiquettes != etape.surbrillance.etiquettes;

    etape.message.texte = std::move(explication);
    etape.programme = std::move(programme);
    etapes.push_back(std::move(etape));
}

// Highlights the elements named by the line: node pointers, vertices, and
// the slots of `elements[...]`.
void Traceur::surligner(Surbrillance& surbrillance, const std::string& instruction, bool condition)
{
    const EtatVisuel etat = condition ? EtatVisuel::Compare : EtatVisuel::Actif;

    for (std::size_t i = 0; i < instruction.size();)
    {
        if (!debutNom(instruction[i]))
        {
            i++;
            continue;
        }

        std::size_t fin = i;
        while (fin < instruction.size() && dansNom(instruction[fin]))
            fin++;

        const std::string nom = instruction.substr(i, fin - i);

        if (nom == "elements" && fin < instruction.size() && instruction[fin] == '[')
        {
            const std::size_t crochet = instruction.find(']', fin);

            if (const auto indice = evaluerIndice(instruction.substr(fin + 1, crochet - fin - 1)))
                surbrillance.elements[*indice] = etat;

            i = crochet + 1;
            continue;
        }

        const Observee* o = trouver(nom);

        if (o && (o->genre == Genre::Noeud || o->genre == Genre::Sommet))
        {
            if (const auto cle = o->cle())
                surbrillance.elements[*cle] = etat;
        }

        i = fin;
    }
}

const Traceur::Observee* Traceur::trouver(const std::string& nom) const
{
    for (auto it = observees.rbegin(); it != observees.rend(); ++it)
    {
        if (it->cadre == cadreCourant() && it->nom == nom)
            return &*it;
    }

    return nullptr;
}

// Sums and differences of variables and numbers: j + 1, gauche + k.
std::optional<int> Traceur::evaluerIndice(const std::string& expression) const
{
    int total = 0;
    int signe = 1;

    for (std::size_t i = 0; i < expression.size();)
    {
        const char c = expression[i];

        if (c == ' ' || c == '+' || c == '-')
        {
            if (c != ' ')
                signe = c == '-' ? -1 : 1;
            i++;
            continue;
        }

        if (!dansNom(c))
            return std::nullopt;

        std::size_t fin = i;
        while (fin < expression.size() && dansNom(expression[fin]))
            fin++;

        const std::string mot = expression.substr(i, fin - i);
        i = fin;

        if (!debutNom(mot[0]))
        {
            total += signe * std::stoi(mot);
            continue;
        }

        const Observee* o = trouver(mot);
        const std::string valeur = o ? o->lire() : "";

        if (valeur.empty() || (!std::isdigit(static_cast<unsigned char>(valeur[0])) && valeur[0] != '-'))
            return std::nullopt;

        total += signe * std::stoi(valeur);
    }

    // elements[i++] read the slot i had before moving on.
    if (expression.find("++") != std::string::npos)
        total--;

    return total;
}

std::string Traceur::substituer(const std::string& expression) const
{
    std::string resultat;

    for (std::size_t i = 0; i < expression.size();)
    {
        if (!debutNom(expression[i]))
        {
            resultat += expression[i++];
            continue;
        }

        std::size_t fin = i;
        while (fin < expression.size() && dansNom(expression[fin]))
            fin++;

        const std::string nom = expression.substr(i, fin - i);
        const bool membre = fin < expression.size() &&
                            (expression[fin] == '.' || expression[fin] == '[' || expression[fin] == '(' ||
                             commencePar(expression.substr(fin), "->"));
        const bool apresPoint = i > 0 && (expression[i - 1] == '.' || expression[i - 1] == '>');
        const Observee* o = membre || apresPoint ? nullptr : trouver(nom);

        resultat += o ? o->lire() : nom;
        i = fin;
    }

    return resultat;
}

// ==========================================
// ANNOTATIONS
// ==========================================

void Traceur::rang(int n)
{
    rangDemande = n;
}

void Traceur::marquer(int cle, EtatVisuel etat)
{
    durable.elements[cle] = etat;
}

void Traceur::demarquer(int cle)
{
    durable.elements.erase(cle);
}

void Traceur::etiqueter(int cle, const std::string& texte)
{
    durable.etiquettes[cle] = texte;
}

void Traceur::relier(int source, int destination)
{
    durable.aretes.insert({source, destination});
}

void Traceur::delier(int source, int destination)
{
    durable.aretes.erase({source, destination});
}

void Traceur::enregistrer(const void* noeud, int cle)
{
    cles[noeud] = cle;
    noeuds.push_back(noeud);
    prochaineCle = std::max(prochaineCle, cle + 1);
}

void Traceur::oublier(const void* noeud)
{
    if (const auto cle = cleConnue(noeud))
        demarquer(*cle);

    cles.erase(noeud);
    noeuds.erase(std::remove(noeuds.begin(), noeuds.end(), noeud), noeuds.end());
    liberes.insert(noeud);
}

const std::vector<const void*>& Traceur::getNoeuds() const
{
    return noeuds;
}

std::optional<int> Traceur::cleConnue(const void* noeud) const
{
    auto it = cles.find(noeud);
    return it == cles.end() ? std::nullopt : std::optional<int>(it->second);
}

int Traceur::nouvelleCle(const NoeudListe*)
{
    return prochaineCle;
}

int Traceur::nouvelleCle(const NoeudArbre* noeud)
{
    return noeud->valeur;
}

template <typename N>
std::optional<int> Traceur::cleNoeud(N* noeud)
{
    if (noeud == nullptr || liberes.count(noeud))
        return std::nullopt;

    if (!cleConnue(noeud))
        enregistrer(noeud, nouvelleCle(noeud));

    return cles[noeud];
}

std::optional<int> Traceur::cleDe(NoeudListe* noeud, Genre)
{
    return cleNoeud(noeud);
}

std::optional<int> Traceur::cleDe(NoeudArbre* noeud, Genre)
{
    return cleNoeud(noeud);
}

std::optional<int> Traceur::cleDe(int valeur, Genre genre) const
{
    return genre == Genre::Valeur ? std::nullopt : std::optional<int>(valeur);
}

std::optional<int> Traceur::cleDe(const Voisin& voisin, Genre) const
{
    return voisin.sommet;
}

// ==========================================
// VALUES AS TEXT
// ==========================================

std::string Traceur::s(int valeur) const
{
    return valeur == INFINI ? "∞" : std::to_string(valeur);
}

std::string Traceur::s(std::size_t valeur) const
{
    return std::to_string(valeur);
}

std::string Traceur::s(bool valeur) const
{
    return valeur ? "true" : "false";
}

std::string Traceur::s(std::nullptr_t) const
{
    return "nullptr";
}

// A freed node must not be read: its address is all that is left.
std::string Traceur::s(const NoeudListe* noeud) const
{
    if (noeud == nullptr)
        return "nullptr";

    return liberes.count(noeud) ? "delete" : "→ " + std::to_string(noeud->valeur);
}

std::string Traceur::s(const NoeudArbre* noeud) const
{
    if (noeud == nullptr)
        return "nullptr";

    return liberes.count(noeud) ? "delete" : "→ " + std::to_string(noeud->valeur);
}

std::string Traceur::s(const Voisin& voisin) const
{
    return "{" + std::to_string(voisin.sommet) + ", " + std::to_string(voisin.poids) + "}";
}

std::string Traceur::s(const std::vector<int>& valeurs) const
{
    return liste(valeurs);
}

std::string Traceur::s(const std::set<int>& valeurs) const
{
    return liste(valeurs);
}

std::string Traceur::s(const std::map<int, int>& valeurs) const
{
    std::string resultat = "{";

    for (const auto& [cle, valeur] : valeurs)
        resultat += (resultat.size() > 1 ? ", " : "") + std::to_string(cle) + ":" + s(valeur);

    return resultat + "}";
}

std::string Traceur::s(std::queue<int> file) const
{
    std::vector<int> valeurs;

    for (; !file.empty(); file.pop())
        valeurs.push_back(file.front());

    return liste(valeurs);
}

std::string Traceur::s(std::queue<NoeudArbre*> file) const
{
    std::vector<int> valeurs;

    for (; !file.empty(); file.pop())
        valeurs.push_back(file.front()->valeur);

    return liste(valeurs);
}

std::string Traceur::s(std::stack<int> pile) const
{
    std::vector<int> valeurs;

    for (; !pile.empty(); pile.pop())
        valeurs.push_back(pile.top());

    std::reverse(valeurs.begin(), valeurs.end());
    return liste(valeurs);
}

std::vector<EtapeAnimation> Traceur::prendreEtapes()
{
    if (!etapes.empty())
    {
        etapes.back().programme->majeure = true;
        etapes.back().type = TypeEtape::Terminer;
    }

    return std::move(etapes);
}

const std::vector<std::string>& Traceur::getErreurs() const
{
    return erreurs;
}
