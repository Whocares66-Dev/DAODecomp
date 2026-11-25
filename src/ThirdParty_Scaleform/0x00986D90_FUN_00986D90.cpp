// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
// GFxTextAllocator::TextFormatStorage's type (a cached set of GFxTextFormatPtr): finds a format in its chain (the find of AllocateTextFormat's get;
// set's GFxTextFormat* key compiles to the same code).
// FUNCTION: 0x00986D90 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::find_index_core<const GFxTextFormat*>(const GFxTextFormat* const&, size_t) const;
