// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GJPEGUtil.h"
#include "GJPEGSystem.h"
#include "GFile.h"

GJPEGSystem *GJPEGSystem::pSystem = 0;

// Destructor for GJPEGInput; restores the base vftable pointer.
// FUNCTION: 0x0041B7B0
GJPEGInput::~GJPEGInput()
{
}

// FUNCTION: 0x0041B7C0 GJPEGInput::`scalar deleting destructor'

// Destructor for GJPEGOutput; restores the base vftable pointer.
// FUNCTION: 0x0041B7E0
GJPEGOutput::~GJPEGOutput()
{
}

// FUNCTION: 0x0041B7F0 GJPEGOutput::`scalar deleting destructor'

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

// FUNCTION: 0x0041B870
GJPEGInput *GSTDCALL GJPEGInput::Create(GFile *pin)
{
    if (pin && pin->IsValid() && GJPEGSystem::pSystem)
        return GJPEGSystem::pSystem->CreateInput(pin);
    return 0;
}

// FUNCTION: 0x0041B8B0
GJPEGInput *GSTDCALL GJPEGInput::CreateSwfJpeg2HeaderOnly(GFile *pin)
{
    if (pin && pin->IsValid() && GJPEGSystem::pSystem)
        return GJPEGSystem::pSystem->CreateSwfJpeg2HeaderOnly(pin);
    return 0;
}
