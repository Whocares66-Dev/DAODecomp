// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextDocView.h"

#pragma inline_depth(0)
void EmitTextDocViewRemoveText(GFxTextDocView *doc, UPInt startPos, UPInt endPos)
{
    doc->RemoveText(startPos, endPos);
}
#pragma inline_depth()

// FUNCTION: 0x00920660 GFxTextDocView::RemoveText

// FUNCTION: 0x0092A760 GFxTextDocView::GetBlurX
Float (GFxTextDocView::*EmitTextDocViewGetBlurX())() const
{
    return &GFxTextDocView::GetBlurX;
}

// FUNCTION: 0x0092A780 GFxTextDocView::GetBlurY
Float (GFxTextDocView::*EmitTextDocViewGetBlurY())() const
{
    return &GFxTextDocView::GetBlurY;
}

// FUNCTION: 0x0092A7A0 GFxTextDocView::GetBlurStrength
Float (GFxTextDocView::*EmitTextDocViewGetBlurStrength())() const
{
    return &GFxTextDocView::GetBlurStrength;
}

// FUNCTION: 0x0092A7C0 GFxTextDocView::GetShadowBlurX
Float (GFxTextDocView::*EmitTextDocViewGetShadowBlurX())() const
{
    return &GFxTextDocView::GetShadowBlurX;
}

// FUNCTION: 0x0092A7E0 GFxTextDocView::GetShadowBlurY
Float (GFxTextDocView::*EmitTextDocViewGetShadowBlurY())() const
{
    return &GFxTextDocView::GetShadowBlurY;
}

// FUNCTION: 0x0092A800 GFxTextDocView::GetShadowStrength
Float (GFxTextDocView::*EmitTextDocViewGetShadowStrength())() const
{
    return &GFxTextDocView::GetShadowStrength;
}

// FUNCTION: 0x0092A820 GFxTextDocView::SetKnockOut
void (GFxTextDocView::*EmitTextDocViewSetKnockOut())(bool)
{
    return &GFxTextDocView::SetKnockOut;
}

// FUNCTION: 0x0092A840 GFxTextDocView::SetHideObject
void (GFxTextDocView::*EmitTextDocViewSetHideObject())(bool)
{
    return &GFxTextDocView::SetHideObject;
}

// FUNCTION: 0x0092A860 GFxTextDocView::SetShadowQuality
void (GFxTextDocView::*EmitTextDocViewSetShadowQuality())(UInt)
{
    return &GFxTextDocView::SetShadowQuality;
}

// FUNCTION: 0x0092A880 GFxTextDocView::SetShadowAngle
void (GFxTextDocView::*EmitTextDocViewSetShadowAngle())(Float)
{
    return &GFxTextDocView::SetShadowAngle;
}

// FUNCTION: 0x0092A8C0 GFxTextDocView::GetShadowAngle
Float (GFxTextDocView::*EmitTextDocViewGetShadowAngle())() const
{
    return &GFxTextDocView::GetShadowAngle;
}

// FUNCTION: 0x0092A8E0 GFxTextDocView::SetShadowDistance
void (GFxTextDocView::*EmitTextDocViewSetShadowDistance())(Float)
{
    return &GFxTextDocView::SetShadowDistance;
}

// FUNCTION: 0x0092A910 GFxTextDocView::GetShadowDistance
Float (GFxTextDocView::*EmitTextDocViewGetShadowDistance())() const
{
    return &GFxTextDocView::GetShadowDistance;
}

// FUNCTION: 0x0092A930 GFxTextDocView::GetShadowAlpha
Float (GFxTextDocView::*EmitGetShadowAlpha())() const
{
    return &GFxTextDocView::GetShadowAlpha;
}

// FUNCTION: 0x0092A950 GFxTextDocView::SetVAlignment
void (GFxTextDocView::*EmitTextDocViewSetVAlignment())(GFxTextDocView::ViewVAlignment)
{
    return &GFxTextDocView::SetVAlignment;
}

// FUNCTION: 0x0092AB30 GFxTextDocView::SetShadowColor
void (GFxTextDocView::*EmitTextDocViewSetShadowColor())(UInt)
{
    return &GFxTextDocView::SetShadowColor;
}

// FUNCTION: 0x0092B560 GFxTextDocView::SetBlurX
void (GFxTextDocView::*EmitTextDocViewSetBlurX())(Float)
{
    return &GFxTextDocView::SetBlurX;
}

// FUNCTION: 0x0092B5B0 GFxTextDocView::SetBlurY
void (GFxTextDocView::*EmitTextDocViewSetBlurY())(Float)
{
    return &GFxTextDocView::SetBlurY;
}

// FUNCTION: 0x0092B600 GFxTextDocView::SetBlurStrength
void (GFxTextDocView::*EmitTextDocViewSetBlurStrength())(Float)
{
    return &GFxTextDocView::SetBlurStrength;
}

// FUNCTION: 0x0092B650 GFxTextDocView::SetShadowBlurX
void (GFxTextDocView::*EmitTextDocViewSetShadowBlurX())(Float)
{
    return &GFxTextDocView::SetShadowBlurX;
}

// FUNCTION: 0x0092B6A0 GFxTextDocView::SetShadowBlurY
void (GFxTextDocView::*EmitTextDocViewSetShadowBlurY())(Float)
{
    return &GFxTextDocView::SetShadowBlurY;
}

// FUNCTION: 0x0092B6F0 GFxTextDocView::SetShadowStrength
void (GFxTextDocView::*EmitTextDocViewSetShadowStrength())(Float)
{
    return &GFxTextDocView::SetShadowStrength;
}

// FUNCTION: 0x0092B740 GFxTextDocView::SetShadowAlpha
void (GFxTextDocView::*EmitTextDocViewSetShadowAlpha())(Float)
{
    return &GFxTextDocView::SetShadowAlpha;
}
