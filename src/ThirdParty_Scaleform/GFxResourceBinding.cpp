// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResourceHandle.h"
#include "gfx/GFxMovieDef.h"
#include "GFxString.h"
#include "GFxResource.h" // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include "GRefCountBaseImpl.h"             // verified class header (tools/adopt.py)
#include "GFxResourceData/DataInterface.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <windows.h>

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

// From src/ThirdParty_Scaleform/0x0091D8C0_FUN_0091D8C0.cpp
// FUNCTION: 0x0091D8C0
void GFxResourceBinding::SetBindData(UInt index, const GFxResourceBindData &value)
{
    ResourceLock.Lock();
    unsigned n = (index + 16) & ~15U;
    if (n > ResourceCount)
    {
        if (!pResources)
        {
            pResources = static_cast<GFxResourceBindData *>(GMemory::Alloc(n * sizeof(GFxResourceBindData)));
            GTL::gconstruct_array<GFxResourceBindData>(pResources, n);
        }
        else
        {
            GFxResourceBindData *a =
                static_cast<GFxResourceBindData *>(GMemory::Alloc(n * sizeof(GFxResourceBindData)));
            unsigned i = 0;
            GTL::gconstruct_array<GFxResourceBindData>(a, n);
            if (ResourceCount > 0)
            {
                do
                {
                    GFxResourceBindData *old = &pResources[i];
                    a[i] = *old;
                    ++i;
                } while (i < ResourceCount);
                n = (volatile unsigned &)n;
            }
            unsigned oldCount = ResourceCount;
            GTL::gdestruct_array(pResources, oldCount);
            GMemory::Free(pResources);
            pResources = a;
        }
        ResourceCount = n;
    }
    pResources[index] = value;
    ResourceLock.Unlock();
}

bool FUN_0090C600(GFxString *);

// From src/ThirdParty_Scaleform/0x0091DCE0_FUN_0091DCE0.cpp
// FUNCTION: 0x0091DCE0
void GFxLoadStates::SetRelativePathForDataDef(GFxMovieDataDef *pdef)
{
    RelativePath = pdef->GetFileURL();
    if (!FUN_0090C600(&RelativePath))
        RelativePath.Clear();
}
