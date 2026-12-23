#pragma once

#include "dataviz/animation/EtapeAnimation.h"
#include "dataviz/pedagogie/CodeSource.h"

#include <string>
#include <vector>

class Traceur;

// Common contract of every operation and algorithm. The data is injected
// through the constructor of the concrete class. executer() runs the traced
// C++ once, on the real structure, and records one step per executed line.
class Algorithme
{
private:
    CodeSource code;
    std::vector<EtapeAnimation> etapes;
    std::vector<std::string> erreursTrace;

protected:
    std::string cleErreur;
    std::vector<int> resultat;      // visiting order, for traversals
    int retour = 0;                 // returned value, when there is one
    TypeMessage issue = TypeMessage::Succes;

    virtual const char* source() const = 0;     // listing shown to the student
    virtual void derouler(Traceur& t) = 0;      // the same code, traced
    virtual Instantane capturer(const Traceur& t) = 0;
    virtual void preparer(Traceur&) {}
    virtual bool verifier() { return true; }    // false + cleErreur to refuse to run

public:
    virtual ~Algorithme() = default;

    void executer();
    virtual std::string cleNom() const = 0;     // translation key of the name

    const CodeSource& getCode() const;
    const std::vector<EtapeAnimation>& obtenirEtapes() const;
    std::vector<EtapeAnimation> prendreEtapes();

    bool aErreur() const;
    const std::string& getCleErreur() const;

    const std::vector<int>& getResultat() const;
    int getRetour() const;
    // Lines that ran but are not in the listing. Must always be empty.
    const std::vector<std::string>& getErreursTrace() const;
};

// Declares a concrete operation: DECLARER_OPERATION(class, base, name key)
#define DECLARER_OPERATION(Classe, Base, cle)                 \
    class Classe : public Base                                \
    {                                                         \
    protected:                                                \
        const char* source() const override;                  \
        void derouler(Traceur& t) override;                   \
                                                              \
    public:                                                   \
        using Base::Base;                                     \
        std::string cleNom() const override { return cle; }   \
    }
