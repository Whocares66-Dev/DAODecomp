// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

typedef GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor> WatchpointHashNode;
template <> void WatchpointHashNode::operator=(const WatchpointHashNode::node_ref &source);

// From src/ThirdParty_Scaleform/0x00924F90_FUN_00924F90.cpp
// FUNCTION: 0x00924F90 std::ghash_set::clear
template void GASObject::MemberHash::container::clear();

// FUNCTION: 0x009252B0 std::ghashset_entry<std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor> >::clear

// From src/ThirdParty_Scaleform/0x00926390_FUN_00926390.cpp
// FUNCTION: 0x00926390 std::ghash_set::clear
template void GASObject::WatchpointHash::container::clear();
