// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxCharacter.h"

// FUNCTION: 0x0097C010 find_index_core
typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container EventHandlersContainer;

ptrdiff_t EmitFindIndexCore(const EventHandlersContainer& c, const GFxEventId& key, size_t hash_value)
{
    return c.get_alt(key) != 0 ? 1 : 0;
}
