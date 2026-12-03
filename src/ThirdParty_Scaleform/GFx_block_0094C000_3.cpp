#include "gfx/GFxCharacter.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxShapeBase.h"

// From src/ThirdParty_Scaleform/0x0094C8F0_FUN_0094C8F0.cpp
// FUNCTION: 0x0094C8F0
void GFxShapeBase::FUN_0094C8F0(GFxDisplayContext &context, GFxCharacter *inst)
{
    GFxDisplayParams params(context, inst->GetWorldMatrix(), inst->GetWorldCxform(), inst->GetActiveBlendMode());
    if (Flags2C & Flags_ValidBounds)
    {
        GRectF rect;
        params.Mat.EncloseTransform(&rect, Bound);
        const GRectF &viewport = inst->GetMovieRoot()->VisibleFrameRect;
        if (!viewport.Intersects(rect) && !(context.GetRenderFlags() & GFxRenderConfig::RF_NoViewCull))
            return;
    }
    if (Flags2C & Flags_StylesSupport)
        vf13_00944590(&params.pFillStyles, &params.FillStylesNum, &params.pLineStyles, &params.LineStylesNum);
    Display(params, inst->GetClipDepth() > 0, inst);
}
