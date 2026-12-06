// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyledText.h"

UPInt (GRange::*EmitShrinkRange())(UPInt)
{
    return &GRange::ShrinkRange;
}

void EmitGFxStyledTextComdats(GTL::garray<GFxStyledText::HTMLImageTagInfo> *arr, UPInt n)
{
    arr->reserve(n);
    arr->resize(n);
}

// FUNCTION: 0x00922BC0 std::garray_base<GFxStyledText::HTMLImageTagInfo>::reserve

// FUNCTION: 0x00925160 std::garray<GFxStyledText::HTMLImageTagInfo>::resize_impl
