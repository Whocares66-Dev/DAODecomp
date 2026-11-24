// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "../../include/GFxResource.h"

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
// GetKey is the class's inline virtual; constructing one here emits it with the vftable.
void ConstructGFxResource(GFxResource* p) { ::new (p) GFxResource; }
