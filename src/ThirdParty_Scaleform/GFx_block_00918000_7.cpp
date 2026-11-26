// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxString.h"
#include "gfx/GFxStringHash.h"

template<> template<> void GTL::ghash_set<GFxString, GFxString::HashFunctor>::add<GFxString>(const GFxString&);

// From src/ThirdParty_Scaleform/0x00918090_FUN_00918090.cpp
// FUNCTION: 0x00918090 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxString, GFxString::HashFunctor>::find_index_core<GFxString>(const GFxString&, size_t) const;

// From src/ThirdParty_Scaleform/0x00918A20_FUN_00918A20.cpp
// FUNCTION: 0x00918A20 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<UInt>::container::find_index_core<GFxString::NoCaseKey>(const GFxString::NoCaseKey&, size_t) const;

// From src/ThirdParty_Scaleform/0x00919680_FUN_00919680.cpp
// FUNCTION: 0x00919680 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxString, GFxString::HashFunctor>::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x009197F0_FUN_009197F0.cpp
// FUNCTION: 0x009197F0 std::ghash_set::set_raw_capacity
template void GFxStringHash<int>::container::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x00919FA0_FUN_00919FA0.cpp
// FUNCTION: 0x00919FA0 GFxStringHash::get_CaseInsensitive
template bool GFxStringHash<UInt>::get_CaseInsensitive(const GFxString&, UInt*) const;

// From src/ThirdParty_Scaleform/0x0091AE40_FUN_0091AE40.cpp
// FUNCTION: 0x0091AE40 std::ghash_set::add
template void GTL::ghash_set<GFxString, GFxString::HashFunctor>::add<GFxString>(const GFxString&, size_t);
