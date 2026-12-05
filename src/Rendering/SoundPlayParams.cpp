#include "PCH/GraphicsPCH.h"
#include "SoundPlayParams.h"

// From src/Rendering/0x0069F5C0_SoundPlayParams_SoundPlayParams.cpp
// FUNCTION: 0x0069F5C0
inline __declspec(noinline) SoundPlayParams::SoundPlayParams()
{
    flags = 0;
}

void dao_emit_SoundPlayParams_ctor(SoundPlayParams *p)
{
    p->SoundPlayParams::SoundPlayParams();
}
