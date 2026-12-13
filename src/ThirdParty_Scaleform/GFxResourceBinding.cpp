// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxResourceHandle.h"
#include "gfx/GFxMovieDef.h"
#include "GFxString.h"
#include "GFxResource.h"
#include "gfx/GRefCount.h"
#include "GRefCountBaseImpl.h"
#include "GFxResourceData/DataInterface.h"
#include <string.h>
#include <windows.h>

// FUNCTION: 0x0091D7C0
GFxResourceBinding::GFxResourceBinding() : ResourceLock(0)
{
    pResources = 0;
    ResourceCount = 0;
    Frozen = false;
    pOwnerDefImpl = 0;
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

// From src/ThirdParty_Scaleform/0x0091D8C0_FUN_0091D8C0.cpp
// FUNCTION: 0x0091D8C0
void GFxResourceBinding::SetBindData(UInt index, const GFxResourceBindData &value)
{
    GLock::Locker lock(&ResourceLock);
    const UInt newCount = (index + 16) & ~15U;
    if (newCount > ResourceCount)
    {
        if (!pResources)
        {
            pResources = static_cast<GFxResourceBindData *>(GMemory::Alloc(newCount * sizeof(GFxResourceBindData)));
            GTL::gconstruct_array<GFxResourceBindData>(pResources, newCount);
            ResourceCount = newCount;
        }
        else
        {
            GFxResourceBindData *newResources =
                static_cast<GFxResourceBindData *>(GMemory::Alloc(newCount * sizeof(GFxResourceBindData)));
            GTL::gconstruct_array<GFxResourceBindData>(newResources, newCount);
            for (UInt i = 0; i < ResourceCount; ++i)
                newResources[i] = pResources[i];
            GTL::gdestruct_array(pResources, ResourceCount);
            GMemory::Free(pResources);
            pResources = newResources;
            ResourceCount = newCount;
        }
    }
    pResources[index] = value;
}

// FUNCTION: 0x0091DA20
GFxResourceBinding::~GFxResourceBinding()
{
    Destroy();
}
