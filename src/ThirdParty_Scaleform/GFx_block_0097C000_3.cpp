// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxASString.h"

template<> void GASStringHash<SByte>::container::check_expand();

// From src/ThirdParty_Scaleform/0x0097C110_FUN_0097C110.cpp
// FUNCTION: 0x0097C110 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<SByte>::container::find_index_core<GASString::NoCaseKey>(const GASString::NoCaseKey&,
size_t) const;

// From src/ThirdParty_Scaleform/0x0097C2A0_FUN_0097C2A0.cpp
// FUNCTION: 0x0097C2A0
void GFxASCharacter::SetAcceptAnimMoves(bool accept)
{
    if (!pGeomData)
    {
        GeomDataType geomData;
        SetGeomData(GetGeomData(geomData));
    }
    SetAcceptAnimMovesFlag(accept);
    SetDirtyFlag();
}

// From src/ThirdParty_Scaleform/0x0097DA00_FUN_0097DA00.cpp
// FUNCTION: 0x0097DA00 std::ghash_set::add
template void GASStringHash<SByte>::container::add<GTL::ghash_node<GASString, SByte, GASStringHashFunctor> >(const GTL::ghash_node<GASString, SByte, GASStringHashFunctor>&, size_t);

// From src/ThirdParty_Scaleform/0x0097E140_FUN_0097E140.cpp
// FUNCTION: 0x0097E140 GASStringHash::get_CaseInsensitive
template bool GASStringHash<SByte>::get_CaseInsensitive(const GASString&, SByte*) const;

// From src/ThirdParty_Scaleform/0x0097FFD0_FUN_0097FFD0.cpp
// FUNCTION: 0x0097FFD0 std::ghash_set::remove_alt
template void GASStringNodeHash::base_class::remove_alt<GASStringNode*>(GASStringNode* const&);
