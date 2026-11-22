#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "ResourceHandle.h"

// Copies a resource handle, retaining the incoming resource and releasing the old one.
// FUNCTION: 0x0095E300
ResourceHandle& ResourceHandle::operator=(const ResourceHandle& other) {
    target = other.target;
    if (*reinterpret_cast<const int*>(&other.weak) == 0 && reinterpret_cast<GFxResource* const*>(&other)[2] != 0)
        ((GRefCountBaseImpl*)reinterpret_cast<GFxResource* const*>(&other)[2])->AddRef();
    if (*reinterpret_cast<const int*>(&weak) == 0 && reinterpret_cast<GFxResource**>(this)[2] != 0)
        reinterpret_cast<GFxResource**>(this)[2]->Release();
    *reinterpret_cast<int*>(&weak) = *reinterpret_cast<const int*>(&other.weak);
    reinterpret_cast<GFxResource**>(this)[2] = reinterpret_cast<GFxResource* const*>(&other)[2];
    return *this;
}
