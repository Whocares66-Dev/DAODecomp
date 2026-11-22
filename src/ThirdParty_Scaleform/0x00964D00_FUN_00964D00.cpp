#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct ResourceRef { int type; GFxResource* resource; };
struct Pair { void* key; ResourceRef* value; };
void __fastcall FUN_00963CF0(void*, void*, Pair*);
// Copies a resource reference into the collection at offset 0x2c.
// FUNCTION: 0x00964D00
void __fastcall FUN_00964D00(char* self, void*, int key, ResourceRef* ref) {
    ResourceRef local = {0, 0};
    if (ref->type == 0 && ref->resource) {
        reinterpret_cast<GRefCountBaseImpl*>(ref->resource)->AddRef();
        if (local.type == 0 && local.resource) local.resource->Release();
    }
    local = *ref;
    Pair pair = { &key, &local };
    FUN_00963CF0(self + 0x2c, &key, &pair);
    if (local.type == 0 && local.resource) local.resource->Release();
}


