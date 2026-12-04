#include "Graphics/RenderFX.h"

// From src/Rendering/0x00873FB0_Graphics_RenderFX_RenderFX.cpp
// FUNCTION: 0x00873FB0
inline __declspec(noinline) Graphics::RenderFX::~RenderFX()
{
}

void EmitRenderFXDestructor(Graphics::RenderFX *p)
{
    p->Graphics::RenderFX::~RenderFX();
}
