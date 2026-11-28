// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResourceHandle.h"

// FUNCTION: 0x0090D660 GFxResourceBinding::GetResourceData
extern void (GFxResourceBinding::*const EmitIndexedResourceData)(GFxResourceBindData *,
                                                                 UInt) const = &GFxResourceBinding::GetResourceData;

// FUNCTION: 0x0091D7C0
GFxResourceBinding::GFxResourceBinding() : ResourceLock(0)
{
    pResources = 0;
    ResourceCount = 0;
    Frozen = false;
    pOwnerDefRes = 0;
}

// FUNCTION: 0x0091D7F0
void GFxResourceBinding::GetResourceData_Locked(GFxResourceBindData *out, UInt index) const
{
    GLock::Locker lock(&ResourceLock);
    *out = index < ResourceCount ? pResources[index] : GFxResourceBindData();
}

// FUNCTION: 0x0091D880
void GFxResourceBinding::Destroy()
{
    if (pResources)
    {
        GTL::gdestruct_array(pResources, ResourceCount);
        GMemory::Free(pResources);
        pResources = 0;
    }
}

// FUNCTION: 0x0091DA20
GFxResourceBinding::~GFxResourceBinding()
{
    Destroy();
}

// FUNCTION: 0x00922F10 GFxResourceBinding::GetResourceData
extern GFxResourceBindData (GFxResourceBinding::*const EmitResourceData)(const GFxResourceHandle &) =
    &GFxResourceBinding::GetResourceData;
