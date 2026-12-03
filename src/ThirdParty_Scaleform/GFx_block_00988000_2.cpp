// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyledText.h"

// From src/ThirdParty_Scaleform/0x00989790_FUN_00989790.cpp
// FUNCTION: 0x00989790 std::garray_base<GRangeData<GPtr<GFxTextFormat> > >::insert
template <>
inline __declspec(noinline) void GTL::garray_base<
    GRangeData<GPtr<GFxTextFormat> >,
    GTL::garray<GRangeData<GPtr<GFxTextFormat> > > >::insert(UPInt index, const GRangeData<GPtr<GFxTextFormat> > &val)
{
    resize(Size_ + 1);
    if (index < Size_ - 1)
    {
        memmove(Buffer + index + 1, Buffer + index, sizeof(GRangeData<GPtr<GFxTextFormat> >) * (Size_ - 1 - index));
    }
    GTL::gconstruct<GRangeData<GPtr<GFxTextFormat> > >(Buffer + index, val);
}

// From src/ThirdParty_Scaleform/0x00989AE0_FUN_00989AE0.cpp
// FUNCTION: 0x00989AE0 GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::InsertBefore
template void GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::InsertBefore(const GRangeData<GPtr<GFxTextFormat> > &);

// From src/ThirdParty_Scaleform/0x00989B00_FUN_00989B00.cpp
// FUNCTION: 0x00989B00 GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::InsertAfter
template void GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::InsertAfter(const GRangeData<GPtr<GFxTextFormat> > &);
