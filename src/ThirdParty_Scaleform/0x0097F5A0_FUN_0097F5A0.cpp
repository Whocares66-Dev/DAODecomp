// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxCharacter.h"

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor> EventHandlersHash;

// Inserts a GFxEventId -> garray<GASValue> entry into GFxASCharacter::EventHandlers hash table.
// FUNCTION: 0x0097F5A0 std::ghash_set::add
template void EventHandlersHash::container::add<GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::node_ref>(const GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::node_ref&, size_t);
