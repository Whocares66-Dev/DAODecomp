// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"

// FUNCTION: 0x00984D40 std::ghash<GASMember>::get_alt<GASString::RawCompareKey>
template bool GTL::ghash<GASString, GASMember, GASStringHashFunctor,
                         GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>,
                         GTL::ghashset_entry<GASString, GASStringHashFunctor> >::
    get_alt<GASString::RawCompareKey>(const GASString::RawCompareKey &, GASMember *) const;
