// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxCharacter.h"

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container GFxEventHandlerSet;
typedef GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor> GFxEventHandlerNode;

// The exe calls check_expand out of line here (0x0097F560, defined in GFxASCharacter.cpp).
template <> void GFxEventHandlerSet::check_expand();

// Adds a copy of an event-handler node to the set behind
// GFxASCharacter::EventHandlers (used when the hash is copied).
// From src/ThirdParty_Scaleform/0x0097F170_FUN_0097F170.cpp
// FUNCTION: 0x0097F170 std::ghash_set::add
template void GFxEventHandlerSet::add<GFxEventHandlerNode>(const GFxEventHandlerNode &, size_t);
