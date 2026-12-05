#include "GJPEGSystem.h"

GJPEGSystem *GJPEGSystem::pSystem = 0;

// Installs the system the jpeg readers use, keeping a reference.
// FUNCTION: 0x0041B810
void GJPEGSystem::SetSystem(GJPEGSystem *psystem)
{
    if (psystem)
        psystem->AddRef();
    if (pSystem)
        pSystem->Release();
    pSystem = psystem;
}

// FUNCTION: 0x0041B840
GJPEGSystem::~GJPEGSystem()
{
}
