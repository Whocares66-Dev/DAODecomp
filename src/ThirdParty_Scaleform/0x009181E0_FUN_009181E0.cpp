#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct ResourceRef {
    int unk0;
    GFxResource* resource;
    GFxResource* FUN_009181E0(void* owner, unsigned* out);
    void FUN_0090D660(GFxResource** result, unsigned value);
};

// FUNCTION: 0x009181E0
GFxResource* ResourceRef::FUN_009181E0(void* owner, unsigned* out) {
    if (unk0 == 0) { *out = (unsigned)owner; return resource; }
    volatile GFxResource* result = 0;
    volatile unsigned local = 0;
    ((ResourceRef*)owner)->FUN_0090D660((GFxResource**)&result, (unsigned)resource);
    int* __restrict outLocal = (int*)&local;
    *out = *outLocal;
    GFxResource* p = (GFxResource*)result;
    if (p) p->Release();
    return p;
}

