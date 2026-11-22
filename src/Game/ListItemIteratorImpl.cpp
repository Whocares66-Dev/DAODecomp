#include "../../include/ListItemIteratorImpl.h"

struct Pair64 {
    unsigned int lo;
    unsigned int hi;
};

struct ListLocation {
    Pair64 a;
    unsigned int c;
    int d;
    int e;
    int f;
};

static __forceinline Pair64 Make(unsigned int lo, unsigned int hi)
{
    Pair64 p;
    p.lo = lo;
    p.hi = hi;
    return p;
}

// From src/Game/0x007CA4D0_ListItemIteratorImpl_ListItemIteratorImpl.cpp
// FUNCTION: 0x007CA4D0
ListItemIteratorImpl::ListItemIteratorImpl(void* itemVector) : ArrayItemIteratorImpl(itemVector) {
}

// From src/Game/0x007CA590_ListItemIteratorImpl_CurrentLocation.cpp
// FUNCTION: 0x007CA590
void* ListItemIteratorImpl::CurrentLocation(void* outLocation)
{
    ListLocation* out = (ListLocation*)outLocation;
    out->a = Make(index, 0);
    out->c = 0xff;
    out->d = -1;
    out->e = -1;
    out->f = -1;
    return outLocation;
}
