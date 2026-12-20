#pragma once

#include <memory>

class LinkedList;

class NoeudListe {
private:
    friend class LinkedList;

    int valeur;
    std::unique_ptr<NoeudListe> suivant;

public:
    explicit NoeudListe(int valeur);

    int getValeur() const;

    NoeudListe* getSuivant() const;

    void setSuivant(std::unique_ptr<NoeudListe> noeud);
};