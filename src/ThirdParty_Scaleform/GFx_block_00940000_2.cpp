// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxStaticTextCharacter.h"
#include "gfx/GFxText.h"
#include <new>

// Resizes an array of static text glyph entries and constructs newly added elements in place.
// From src/ThirdParty_Scaleform/0x00943320_FUN_00943320.cpp
// FUNCTION: 0x00943320 std::garray<GFxStaticTextRecord::GlyphEntry>::resize_impl
template void GTL::garray<GFxStaticTextRecord::GlyphEntry>::resize_impl(UPInt);

// Draws static text when its transformed bounds are visible or rendering is forced.
// From src/ThirdParty_Scaleform/0x00943B80_FUN_00943B80.cpp
// FUNCTION: 0x00943B80
void GFxStaticTextCharacter::Display(GFxDisplayContext &context)
{
    GFxStaticTextCharacterDef *pdef = static_cast<GFxStaticTextCharacterDef *>(pDef);
    UInt32 paramStorage[sizeof(GFxTextFieldParam) / sizeof(UInt32)];
    Matrix mat;
    GetWorldMatrix(&mat);
    bool visible;
    {
        GRectF bounds;
        mat.EncloseTransform(&bounds, pdef->TextRect);
        visible = GetMovieRoot()->VisibleFrameRect.Intersects(bounds);
    }
    if (visible || (context.GetRenderFlags() & GFxRenderConfig::RF_NoViewCull))
    {
        GFxTextFieldParam &param = *::new (paramStorage) GFxTextFieldParam();
        param.LoadFromTextFilter(Filter);
        if (pdef->IsAAForReadability())
        {
            param.TextParam.Flags |= GFxGlyphParam::OptRead | GFxGlyphParam::AutoFit;
            param.ShadowParam.Flags |= GFxGlyphParam::OptRead | GFxGlyphParam::AutoFit;
        }
        mat.Prepend(pdef->MatrixPriv);
        Cxform cx;
        GetWorldCxform(&cx);
        TextGlyphRecords.Display(context, mat, cx, (Flags & 2) != 0, param, 0);
        Flags &= ~2;
    }
}
