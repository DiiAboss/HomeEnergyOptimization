#include <iostream>
#include "HomeEnergy.h"

#ifdef _DEBUG
#define ENERGY_DEBUG
#else
#define ENERGY_RELEASE
#endif

int main()
{
    // Create application
    auto app = HomeEnergy::CreateApplication();

    app->Run();

    return 0;
}
