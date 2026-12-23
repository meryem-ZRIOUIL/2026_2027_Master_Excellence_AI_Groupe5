#pragma once

#include "dataviz/application/Message.h"

#include <SFML/System/String.hpp>

#include <string>
#include <vector>

enum class Langue
{
    Francais,
    Anglais
};

// Every visible text goes through a key so the language can be switched
// at any time without rebuilding the interface.
class Traduction
{
private:
    Langue langue = Langue::Francais;

    sf::String remplacer(std::string texte, const std::vector<std::string>& arguments) const;

public:
    Langue getLangue() const;
    void setLangue(Langue nouvelleLangue);
    void basculer();

    std::string brut(const std::string& cle) const;
    sf::String texte(const std::string& cle) const;

    // Replaces {0}, {1}, ... with the arguments. An argument starting with
    // '@' is itself a key and is translated.
    sf::String formater(const std::string& cle, const std::vector<std::string>& arguments) const;

    // Text of a message or explanation, in the current language.
    sf::String formater(const TexteBilingue& texte) const;
    sf::String formater(const Message& message) const;

    static sf::String depuisUtf8(const std::string& texte);
};
