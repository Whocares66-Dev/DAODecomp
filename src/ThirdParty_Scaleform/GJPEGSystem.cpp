// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GJPEGUtil.h"
#include "GJPEGSystem.h"
#include "GFile.h"

// FUNCTION: 0x00ACE410 `dynamic initializer for 's_pSystem''
// FUNCTION: 0x00AD5330 `dynamic atexit destructor for 's_pSystem''
static GPtr<GJPEGSystem> s_pSystem;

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
    s_pSystem = psystem;
}

// FUNCTION: 0x0041B840
GJPEGSystem::~GJPEGSystem()
{
}

// FUNCTION: 0x0041B850 GJPEGSystem::`scalar deleting destructor'

// FUNCTION: 0x0041B870
GJPEGInput *GSTDCALL GJPEGInput::Create(GFile *pin)
{
    if (pin && pin->IsValid() && s_pSystem)
        return s_pSystem->CreateInput(pin);
    return 0;
}

// FUNCTION: 0x0041B8B0
GJPEGInput *GSTDCALL GJPEGInput::CreateSwfJpeg2HeaderOnly(GFile *pin)
{
    if (pin && pin->IsValid() && s_pSystem)
        return s_pSystem->CreateSwfJpeg2HeaderOnly(pin);
    return 0;
}
