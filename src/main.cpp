#include <inspecta/application.hpp>

#include <cstdlib>
#include <exception>
#include <iostream>

int main()
{
    try {
        inspecta::Application application;
        application.run();
    }
    catch (const std::exception& exception) {
        std::cerr << exception.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
