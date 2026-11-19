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

class ListItemIteratorImpl {
public:
    char pad0[0x14];
    unsigned int index;
    void* CurrentLocation(void* outLocation);
};

static __forceinline Pair64 Make(unsigned int lo, unsigned int hi)
{
    Pair64 p;
    p.lo = lo;
    p.hi = hi;
    return p;
}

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
