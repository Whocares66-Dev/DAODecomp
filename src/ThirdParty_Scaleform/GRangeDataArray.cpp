// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRange.h"
#include "gfx/Text/GFxTextCore.h"

typedef GRangeDataArray<GPtr<GFxTextFormat> > TextFormatRanges;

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

// FUNCTION: 0x00986170 GRangeDataArray<GPtr<GFxTextFormat> >::FindNearestRangeIndex
template UPInt TextFormatRanges::FindNearestRangeIndex(SPInt) const;

// FUNCTION: 0x00986DF0 GRangeDataArray<GPtr<GFxTextFormat> >::GetIteratorByNearestIndex
template TextFormatRanges::ConstIterator TextFormatRanges::GetIteratorByNearestIndex(SPInt) const;

// FUNCTION: 0x009886C0 GRangeDataArray<GPtr<GFxTextFormat> >::ExpandRange
template void TextFormatRanges::ExpandRange(SPInt, UPInt);
