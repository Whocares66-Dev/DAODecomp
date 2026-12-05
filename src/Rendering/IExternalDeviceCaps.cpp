#include "PCH/GraphicsPCH.h"
#include "IExternalDeviceCaps.h"

// From src/Rendering/0x00865850_IExternalDeviceCaps_IExternalDeviceCaps.cpp
// FUNCTION: 0x00865850
inline __declspec(noinline) IExternalDeviceCaps::~IExternalDeviceCaps()
{
}

void EmitIExternalDeviceCapsDestructor(IExternalDeviceCaps *p)
{
    p->IExternalDeviceCaps::~IExternalDeviceCaps();
}
