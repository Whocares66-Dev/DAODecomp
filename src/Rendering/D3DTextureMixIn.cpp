#include "D3DDriver/D3DTextureMixIn.h"

// From src/Rendering/0x008749C0_D3DDriver_D3DTextureMixIn_D3DTextureMixIn.cpp
// FUNCTION: 0x008749C0
inline __declspec(noinline) D3DDriver::D3DTextureMixIn::~D3DTextureMixIn()
{
}

void EmitD3DTextureMixInDestructor(D3DDriver::D3DTextureMixIn *p)
{
    p->D3DDriver::D3DTextureMixIn::~D3DTextureMixIn();
}
