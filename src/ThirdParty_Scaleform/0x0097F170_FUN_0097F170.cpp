// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxCharacter.h"

typedef GTL::ghash_node<GFxEventId, GTL::garray<GASValue>,
                        GFxEventIdHashFunctor>
    GFxEventHandlerNode;
typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>,
                   GFxEventIdHashFunctor>::container GFxEventHandlerSet;

// The exe calls check_expand out of line here (0x0097F560).
template <>
inline __declspec(noinline) void GFxEventHandlerSet::check_expand() {
  if (pTable == NULL) {
    set_raw_capacity(GFC_HASH_MIN_SIZE);
  } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
    set_raw_capacity((pTable->SizeMask + 1) * 2);
  }
}

// Adds a copy of an event-handler node to the set behind
// GFxASCharacter::EventHandlers (used when the hash is copied).
// FUNCTION: 0x0097F170 std::ghash_set::add
template void
GFxEventHandlerSet::add<GFxEventHandlerNode>(const GFxEventHandlerNode &,
                                             size_t);
