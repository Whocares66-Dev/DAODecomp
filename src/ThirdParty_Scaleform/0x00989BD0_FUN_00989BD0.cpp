// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
// GFxTextAllocator::TextFormatStorage's type (a cached set of GFxTextFormatPtr): resizes the table.
// The exe calls clear out of line here (0x009151B0, the code the cached GPtr sets share).
template<> void GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::clear();
// FUNCTION: 0x00989BD0 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::set_raw_capacity(size_t);
