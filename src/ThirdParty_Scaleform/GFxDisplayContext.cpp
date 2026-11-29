#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxCharacter.h"

// FUNCTION: 0x009D69C0
void GFxDisplayContext::PushAndDrawMask(GFxCharacter *pmask)
{
    GRenderer *renderer = GetRenderer();
    renderer->BeginSubmitMask(MaskStackIndex != 0 ? GRenderer::Mask_Increment : GRenderer::Mask_Clear);
    if (MaskStackIndex < Mask_MaxStackSize)
        MaskStack[MaskStackIndex] = pmask;
    MaskStackIndex++;
    MaskStackIndexMax++;
    MaskRenderCount++;
    renderer->PushBlendMode(pmask->GetBlendMode());
    pmask->Display(*this);
    renderer->PopBlendMode();
    MaskRenderCount--;
    renderer->EndSubmitMask();
}

// FUNCTION: 0x009D6A40
void GFxDisplayContext::PopMask()
{
    if (--MaskStackIndex == 0)
    {
        GetRenderer()->DisableMask();
        MaskStackIndexMax = 0;
    }
}
