#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct GFxResource : GRefCountBaseImpl { void Release(); };

struct ResourceHandle {
    int refCount;
    GFxResource* ref;
    void Assign(ResourceHandle* other);
};

// Copies a reference-counted resource handle.
// FUNCTION: 0x00910240
void ResourceHandle::Assign(ResourceHandle* other) {
    if (other->refCount == 0 && other->ref != 0)
        other->ref->AddRef();
    if (refCount == 0 && ref != 0)
        ((GFxResource*)ref)->Release();
    refCount = other->refCount;
    ref = other->ref;
}
