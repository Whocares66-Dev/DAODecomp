#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)

// Scaleform stores a resource kind followed by a resource pointer or binding index.
struct GFxResourceHandle {
    int kind;
    union {
        GFxResource* resource;
        unsigned index;
    };

    void Assign(const GFxResourceHandle& other);
};

// Copies a reference-counted resource handle.
// FUNCTION: 0x00910240
void GFxResourceHandle::Assign(const GFxResourceHandle& other) {
    if (other.kind == 0 && other.resource)
        reinterpret_cast<GRefCountBaseImpl*>(other.resource)->AddRef();
    if (kind == 0 && resource)
        resource->Release();
    kind = other.kind;
    index = other.index;
}
