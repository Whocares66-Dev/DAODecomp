// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRenderer.h"

// FUNCTION: 0x00A275F0 GTexture::~GTexture
#pragma inline_depth(0)
void Emit_GTexture_Dtor(GTexture* p)
{
    p->GTexture::~GTexture();
}
#pragma inline_depth()
