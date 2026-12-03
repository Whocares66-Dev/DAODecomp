#include "Eclipse/IPlatform.h"

Eclipse::IPlatform *g_platform;

// From src/App/0x00413780_Eclipse_IPlatform_IPlatform.cpp
// FUNCTION: 0x00413780
Eclipse::IPlatform::IPlatform()
{
    g_platform = this;
}

// From src/App/0x00413790_Eclipse_IPlatform_IPlatform.cpp
// FUNCTION: 0x00413790
Eclipse::IPlatform::~IPlatform()
{
    if (g_platform == this)
    {
        g_platform = 0;
    }
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::CreateMainWindow()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::DestroyMainWindow()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::IsSSESupported()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::IsWindowActive()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::PumpSplashScreenMessages()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool Eclipse::IPlatform::SetPendingDisplayMode(int,int,bool)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void Eclipse::IPlatform::SetCursorClientPosition(int,int)
{}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Eclipse::IPlatform::GetCursorEdge(int *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Eclipse::IPlatform::PumpMessages(int *)
{
    return 0;
}
