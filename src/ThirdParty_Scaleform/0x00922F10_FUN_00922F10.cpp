#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


class SlotOwner;
struct ResourceRef { GFxResource* resource; SlotOwner* owner; };
struct ResourceSource { int type; GFxResource* resource; };
class SlotOwner { public: void FUN_0090D660(GFxResource**, unsigned); ResourceRef* FUN_00922F10(ResourceRef*, ResourceSource*); };
// Constructs a resource reference from a tagged source.
// FUNCTION: 0x00922F10
ResourceRef* SlotOwner::FUN_00922F10(ResourceRef* out, ResourceSource* source) {
    out->resource = 0;
    out->owner = 0;
    if (source->type == 1) {
        FUN_0090D660(&out->resource, (unsigned)source->resource);
        return out;
    }
    out->owner = this;
    GFxResource* resource = source->type == 0 ? source->resource : 0;
    if (resource) {
        reinterpret_cast<GRefCountBaseImpl*>(resource)->AddRef();
        if (out->resource) out->resource->Release();
    }
    out->resource = resource;
    return out;
}
