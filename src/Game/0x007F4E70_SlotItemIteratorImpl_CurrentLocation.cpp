class MapItemIteratorImpl {
public:
    int Key();
};

struct Pair64 {
    unsigned int lo;
    unsigned int hi;
};

struct SlotLocation {
    Pair64 a;
    Pair64 b;
    Pair64 c;
};

class SlotItemIteratorImpl : public MapItemIteratorImpl {
public:
    SlotLocation* CurrentLocation(SlotLocation* out);
};

static __forceinline Pair64 Make(unsigned int lo, unsigned int hi)
{
    Pair64 p;
    p.lo = lo;
    p.hi = hi;
    return p;
}

// FUNCTION: 0x007F4E70
SlotLocation* SlotItemIteratorImpl::CurrentLocation(SlotLocation* out) {
    int k = MapItemIteratorImpl::Key();
    out->a.lo = 0;
    out->a.hi = 0;
    out->b = Make(k, 0xffffffff);
    out->c.lo = 0xffffffff;
    out->c.hi = 0xffffffff;
    return out;
}
