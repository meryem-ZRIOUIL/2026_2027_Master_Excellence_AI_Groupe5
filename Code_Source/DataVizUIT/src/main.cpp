#include "dataviz/application/Application.h"

#include <cstring>

int main(int argc, char** argv)
{
    Application application;

    // Developer tool: `DataVizUIT --capture <folder>` saves screenshots of every screen.
    if (argc >= 3 && std::strcmp(argv[1], "--capture") == 0)
        return application.capturer(argv[2]);

    return application.demarrer();
}
