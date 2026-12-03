// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxEditTextCharacter.h"

template <>
void GTL::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>,
                      GTL::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> > >::
    insert(UPInt, const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

// FUNCTION: 0x009270F0 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertBefore
template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertBefore(
    const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);
