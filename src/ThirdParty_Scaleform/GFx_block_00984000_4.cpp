// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextCore.h"

// From src/ThirdParty_Scaleform/0x00986D30_FUN_00986D30.cpp
// FUNCTION: 0x00986D30 std::ghash_set<GFxTextFormatPtrWrapper<GFxTextFormat>,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor,std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextFormat>,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor> >::find_index<GFxTextFormat const *>
template ptrdiff_t GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::find_index<const GFxTextFormat *>(
    const GFxTextFormat *const &) const;
