#include <iostream>
#include <windows.h>
#include "HomeEnergy.h"
#ifdef _DEBUG
#define ENERGY_DEBUG
#else
#define ENERGY_RELEASE
#endif



#ifdef ENERGY_DEBUG
int main()
#else
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
#endif
{
    // Create application
    auto app = HomeEnergy::CreateApplication();
    app->Run();

    return 0;
}
