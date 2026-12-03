// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextHighlight.h"

// From src/ThirdParty_Scaleform/0x009DC4C0_FUN_009DC4C0.cpp
// FUNCTION: 0x009DC4C0
GFxTextHighlighterRangeIterator GFxTextHighlighter::GetRangeIterator(UPInt startPos, UInt flags) const
{
    return GFxTextHighlighterRangeIterator(this, startPos, flags);
}

// From src/ThirdParty_Scaleform/0x009DC4E0_FUN_009DC4E0.cpp
// FUNCTION: 0x009DC4E0 std::garray_base<GFxTextHighlightDesc,std::garray<GFxTextHighlightDesc> >::insert
template void GTL::garray_base<GFxTextHighlightDesc, GTL::garray<GFxTextHighlightDesc> >::insert(
    UPInt, const GFxTextHighlightDesc &);
