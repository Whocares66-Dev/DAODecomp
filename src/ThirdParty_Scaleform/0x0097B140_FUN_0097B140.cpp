// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// Walks up the character parent chain until finding a blend mode above Blend_Layer.
// FUNCTION: 0x0097B140
GRenderer::BlendType GFxCharacter::GetActiveBlendMode() const
{
    GRenderer::BlendType blend = GRenderer::Blend_None;
    const GFxCharacter* pchar = this;
    while (pchar)
    {
        blend = pchar->GetBlendMode();
        if (blend > GRenderer::Blend_Layer)
            return blend;
        pchar = pchar->GetParent();
    }
    return blend;
}
