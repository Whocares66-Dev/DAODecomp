#include "GFxResource.h"  // verified class header (tools/adopt.py)

class SlotOwner { public: void FUN_0090D660(GFxResource**, unsigned); };
// Resolves a resource through the supplied binding and releases its temporary reference.
// FUNCTION: 0x00918190
GFxResource* __fastcall FUN_00918190(unsigned* self, void*, SlotOwner* arg)
{
    GFxResource* resource;
    if (self[0]) {
        resource = (GFxResource*)self[1];
        GFxResource* local[2] = {0, 0};
        arg->FUN_0090D660(local, (unsigned)resource);
        resource = local[0];
        if (resource) resource->Release();
    }
    else resource = (GFxResource*)self[1];
    return resource;
}
