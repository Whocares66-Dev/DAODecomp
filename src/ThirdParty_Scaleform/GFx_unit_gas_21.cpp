// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0097F7A0
GFxASCharacter::GFxASCharacter(GFxMovieDefImpl *pbindingDefImpl, GFxASCharacter *pparent, GFxResourceId id)
    : GFxCharacter(pparent, id), pDefImpl(pbindingDefImpl), TabIndex(0), pGeomData(0)
{
    unk8E = 0;
    RollOverCnt = 0;
    pDisplayCallback = 0;
    DisplayCallbackUserPtr = 0;
    BlendMode = GRenderer::Blend_None;
    CreateFrame = 0;
    Flags = 0x5011;
}
