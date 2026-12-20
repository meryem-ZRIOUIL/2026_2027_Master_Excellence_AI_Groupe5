
#include "dataviz/application/Application.h"

#include <exception>
#include <iostream>

int main() {
    try {
        Application application;
        application.executer();
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }

    return 0;
}
