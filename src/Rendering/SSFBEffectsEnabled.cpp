#include "Renderer/SSFBEffectsEnabled.h"

extern bool g_frameEffectsEnabled;

// From src/Rendering/0x0046F670_Renderer_SSFBEffectsEnabled_IsEnabled.cpp
// FUNCTION: 0x0046F670
bool Renderer::SSFBEffectsEnabled::IsEnabled()
{
    return g_frameEffectsEnabled;
}

Renderer::SSFBEffectsEnabled *CreateSSFBEffectsEnabledForVtable()
{
    return new Renderer::SSFBEffectsEnabled;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void Renderer::SSFBEffectsEnabled::vf08()
{

}
