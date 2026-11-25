// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
// GFxTextAllocator::TextFormatStorage's type (a cached set of GFxTextFormatPtr): replaces a format or inserts it (AllocateTextFormat's set).
// FUNCTION: 0x0098B650 std::ghash_set::set
template void GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::set<GFxTextFormat*>(GFxTextFormat* const&);
