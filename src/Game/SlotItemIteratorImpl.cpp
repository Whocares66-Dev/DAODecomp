#include "../../include/SlotItemIteratorImpl.h"

static __forceinline Pair64 Make(unsigned int lo, unsigned int hi)
{
    Pair64 p;
    p.lo = lo;
    p.hi = hi;
    return p;
}

// From src/Game/0x007F4DA0_SlotItemIteratorImpl_SlotItemIteratorImpl.cpp
// FUNCTION: 0x007F4DA0
SlotItemIteratorImpl::SlotItemIteratorImpl(void* map)
    : MapItemIteratorImpl(map)
{
}

// From src/Game/0x007F4E70_SlotItemIteratorImpl_CurrentLocation.cpp
// FUNCTION: 0x007F4E70
struct ItemLocation { Pair64 a, b, c; };

ItemLocation SlotItemIteratorImpl::CurrentLocation() {
    ItemLocation location;
    ItemLocation* out = &location;
    int k = MapItemIteratorImpl::Key();
    out->a.lo = 0;
    out->a.hi = 0;
    out->b = Make(k, 0xffffffff);
    out->c.lo = 0xffffffff;
    out->c.hi = 0xffffffff;
    return location;
}
