#include "gfx/GRefCount.h"
#include <windows.h>
#include "GRefCountBaseImpl.h"

extern int PTR_NoOp_00bf0dc4;

// FUNCTION: 0x00418F60
void GFASTCALL GRefCountBaseImpl_AddRefNormal(GRefCountBaseImpl *pbase)
{
    pbase->RefCount++;
}

// From
// src/ThirdParty_Scaleform/0x00418F90_GRefCountBaseImpl_GRefCountBaseImpl.cpp
// FUNCTION: 0x00418F90
GRefCountBaseImpl::GRefCountBaseImpl()
{
    pWeakProxy = 0;
    if (RefCount == GFC_REFCOUNT_KEY1 && pRefCountImpl == (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2))
    {
        RefCount = 1;
        pRefCountImpl = (GRefCountImpl *)0xbf0dcc;
        return;
    }
    RefCount = 0;
    pRefCountImpl = (GRefCountImpl *)0xbf0dc4;
}

// From
// src/ThirdParty_Scaleform/0x00418FD0_GRefCountBaseImpl_GRefCountBaseImpl.cpp
// FUNCTION: 0x00418FD0
GRefCountBaseImpl::GRefCountBaseImpl(GRefCountImpl *a, GRefCountImpl *b)
{
    pWeakProxy = 0;
    if (RefCount == GFC_REFCOUNT_KEY1 && pRefCountImpl == (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2))
    {
        RefCount = 1;
        pRefCountImpl = a;
        return;
    }
    RefCount = 0;
    if (b == 0)
        b = (GRefCountImpl *)&PTR_NoOp_00bf0dc4;
    pRefCountImpl = b;
}

// From
// src/ThirdParty_Scaleform/0x00419020_GRefCountBaseImpl_GRefCountBaseImpl.cpp
// FUNCTION: 0x00419020
GRefCountBaseImpl::~GRefCountBaseImpl()
{
    int *ref = (int *)pWeakProxy;
    if (ref != 0)
    {
        *((char *)ref + 4) = 0;
        ref = (int *)pWeakProxy;
        --*ref;
        if (*ref == 0)
            GMemory::Free(ref);
    }
}

// From
// src/ThirdParty_Scaleform/0x00419040_GRefCountBaseImpl_SetRefCountMode.cpp
// FUNCTION: 0x00419040
bool GRefCountBaseImpl::SetRefCountMode(UInt mode)
{
    if (pRefCountImpl == (GRefCountImpl *)0xbf0dc4)
        return false;
    switch (mode)
    {
    case 1:
        pRefCountImpl = (GRefCountImpl *)0xbf0dd4;
        return true;
    case 0:
        pRefCountImpl = (GRefCountImpl *)0xbf0dcc;
        return true;
    }
    return false;
}

// The thread-safe add-reference of the reference-count implementation table;
// GFxResource::AddRef has the same body and shares its address.
// FUNCTION: 0x00419120
void GFASTCALL GRefCountBaseImpl_AddRef(GRefCountBaseImpl *object)
{
    InterlockedExchangeAdd((volatile LONG *)&object->RefCount, 1);
}
