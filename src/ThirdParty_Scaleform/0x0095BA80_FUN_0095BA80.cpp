#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)


class GFxResource : public GRefCountBaseImpl {
public:
    void Release();
};

struct RefHandle {
    int flags;
    GFxResource* resource;

    RefHandle* Assign(const RefHandle& other);
};

// Adds a reference to the incoming handle, releases the current resource, then copies both words.
// FUNCTION: 0x0095BA80
RefHandle* RefHandle::Assign(const RefHandle& other)
{
    if (other.flags == 0 && other.resource != 0)
        other.resource->AddRef();
    if (flags == 0 && resource != 0)
        resource->Release();
    flags = other.flags;
    resource = other.resource;
    return this;
}
