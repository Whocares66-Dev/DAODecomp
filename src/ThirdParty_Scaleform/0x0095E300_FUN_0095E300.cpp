#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct ResourceHandle {
    int unk0;
    int unk4;
    GFxResource* resource;
    ResourceHandle& operator=(const ResourceHandle& other);
};

// Copies a resource handle, retaining the incoming resource and releasing the old one.
// FUNCTION: 0x0095E300
ResourceHandle& ResourceHandle::operator=(const ResourceHandle& other) {
    unk0 = other.unk0;
    if (other.unk4 == 0 && other.resource != 0)
        ((GRefCountBaseImpl*)other.resource)->AddRef();
    if (unk4 == 0 && resource != 0)
        resource->Release();
    unk4 = other.unk4;
    resource = other.resource;
    return *this;
}
