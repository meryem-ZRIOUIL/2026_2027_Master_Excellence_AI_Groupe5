#pragma once

class StructureDonnees
{
    friend struct AccesInterne;     // traced operations (pedagogie/) work on the real data

public:
    virtual ~StructureDonnees() = default;

    int getTaille() const;
    bool estVide() const;

    virtual void vider() = 0;

protected:
    int taille = 0;
};