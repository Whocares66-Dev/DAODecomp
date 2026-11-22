// Candidate for 0x00964CA0 FUN_00964CA0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


class GFxInner {
public:
    void FUN_00963CF0(void* pair);
};

class GFxOwner {
public:
    char _pad[0x2c];
    GFxInner inner;
    void FUN_00964CA0(unsigned int p1, GFxResource* p2);
};

struct GFxPair {
    unsigned int* a;
    GFxResource** b;
};

// FUNCTION: 0x00964CA0
void GFxOwner::FUN_00964CA0(unsigned int p1, GFxResource* p2)
{
    struct Locals {
        GFxResource* out;
        GFxResource* res;
    } L;
    L.out = 0;
    L.res = p2;
    if (p2 != 0) {
        reinterpret_cast<GRefCountBaseImpl*>(p2)->AddRef();
    }
    GFxPair pr;
    pr.a = &p1;
    pr.b = &L.out;
    inner.FUN_00963CF0(&pr);
    if (L.out == 0 && L.res != 0) {
        L.res->Release();
    }
}
