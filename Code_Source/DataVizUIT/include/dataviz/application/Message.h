#pragma once

#include <string>
#include <vector>

enum class TypeMessage
{
    Info,
    Succes,
    Erreur
};

// Status-bar message, stored as a translation key plus arguments so it is
// re-rendered in the new language when the user switches.
struct Message
{
    std::string cle = "msg.pret";
    std::vector<std::string> arguments;
    TypeMessage type = TypeMessage::Info;
};
