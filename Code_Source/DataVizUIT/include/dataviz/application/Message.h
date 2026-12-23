#pragma once

#include <optional>
#include <string>
#include <vector>

enum class TypeMessage
{
    Info,
    Succes,
    Erreur
};

// A sentence written in both languages next to the code it explains.
// {0}, {1}... are replaced with the arguments.
struct TexteBilingue
{
    std::string francais;
    std::string anglais;
    std::vector<std::string> arguments;
};

// Status-bar message, stored as a translation key plus arguments so it is
// re-rendered in the new language when the user switches. `texte`, when
// present, is used instead of the key.
struct Message
{
    std::string cle = "msg.pret";
    std::vector<std::string> arguments;
    TypeMessage type = TypeMessage::Info;
    std::optional<TexteBilingue> texte = std::nullopt;
};
