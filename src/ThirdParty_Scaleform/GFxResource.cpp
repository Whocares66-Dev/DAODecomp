// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "GFxResource.h"

// Shares 0x00419120 with GRefCountImpl_AddRefThreadSafe via /OPT:ICF.
void GFxResource::AddRef()
{
    RefCount.ExchangeAdd_NoSync(1);
}

// FUNCTION: 0x0090BB60
void GFxResource::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
    {
        if (pLib)
        {
            pLib->RemoveResourceOnRelease(this);
            pLib = 0;
        }
        delete this;
    }
}

// FUNCTION: 0x00910080 GFxResource::GetKey
// GetKey is the class's inline virtual; constructing one here emits it with the
// vftable.
void ConstructGFxResource(GFxResource *p)
{
    ::new (p) GFxResource;
}

// Increments the count unless it already dropped to 0 (the weak library uses this while locked).
// FUNCTION: 0x0090B7F0
bool GFxResource::AddRef_NotZero()
{
    while (1)
    {
        SInt32 refCount = RefCount;
        if (refCount == 0)
            return 0;
        if (RefCount.CompareAndSet_NoSync(refCount, refCount + 1))
            break;
    }
    return 1;
}
