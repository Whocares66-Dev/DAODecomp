// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxString.h"
#include "gfx/GFxStringHash.h"

template<> template<> void GTL::ghash_set<GFxString, GFxString::HashFunctor>::add<GFxString>(const GFxString&);

// From src/ThirdParty_Scaleform/0x00919680_FUN_00919680.cpp
// FUNCTION: 0x00919680 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxString, GFxString::HashFunctor>::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x009197F0_FUN_009197F0.cpp
// FUNCTION: 0x009197F0 std::ghash_set::set_raw_capacity
template void GFxStringHash<int>::container::set_raw_capacity(size_t);
