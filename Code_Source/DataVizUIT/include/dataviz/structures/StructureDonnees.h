#pragma once

class StructureDonnees
{
public:
    virtual ~StructureDonnees() = default;

    int getTaille() const;
    bool estVide() const;

    virtual void vider() = 0;

protected:
    int taille = 0;
};