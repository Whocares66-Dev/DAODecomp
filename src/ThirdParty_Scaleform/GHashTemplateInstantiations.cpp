// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
#include "gfx/GFxString.h"
#include "gfx/GFxStringHash.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxFontResource.h"

template<> void GASStringHash<SByte>::container::clear();

// From src/ThirdParty_Scaleform/0x00918BE0_FUN_00918BE0.cpp
// FUNCTION: 0x00918BE0 std::ghash_set::clear
template void GTL::ghash<GFxResourceId, GFxString>::container::clear();

// From src/ThirdParty_Scaleform/0x00918EF0_FUN_00918EF0.cpp
// FUNCTION: 0x00918EF0 std::ghash_set::clear
template void GFxStringHash<UInt>::container::clear();

// From src/ThirdParty_Scaleform/0x00919500_FUN_00919500.cpp
// FUNCTION: 0x00919500 std::ghash_set::set_raw_capacity
template void GFxStringHash<UInt>::container::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x00926310_FUN_00926310.cpp
// FUNCTION: 0x00926310 std::ghash_set::clear
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::clear();

// From src/ThirdParty_Scaleform/0x00926410_FUN_00926410.cpp
// FUNCTION: 0x00926410 std::ghash_set::set_raw_capacity
template void GTL::ghash_uncached<GASBuiltinType, GPtr<GASObject> >::container::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x009616A0_FUN_009616A0.cpp
// FUNCTION: 0x009616A0 std::ghash_set::set_raw_capacity
template void GTL::ghash<GFxFontData::KerningPair, Float>::container::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x0097E1A0_FUN_0097E1A0.cpp
// FUNCTION: 0x0097E1A0 std::ghash_set::set_raw_capacity
template void GASStringHash<SByte>::container::set_raw_capacity(size_t);
