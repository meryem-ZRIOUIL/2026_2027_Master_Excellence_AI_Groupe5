
#pragma once

class StructureDonnees {
protected:
    int taille = 0;

public:
    virtual ~StructureDonnees() = default;

    int getTaille() const {
        return taille;
    }

    bool estVide() const {
        return taille == 0;
    }

    virtual void vider() = 0;
};
