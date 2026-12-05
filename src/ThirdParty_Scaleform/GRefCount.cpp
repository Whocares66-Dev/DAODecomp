// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// The reference-count implementations a GRefCountBaseImpl points at: none (an
// object not owned by counting), normal, and thread-safe.
#include "gfx/GRefCount.h"
#include <windows.h>

static void GFASTCALL GRefCountImpl_AddRefNull(GRefCountBaseImpl *pbase)
{
    GUNUSED(pbase);
}

static void GFASTCALL GRefCountImpl_ReleaseNull(GRefCountBaseImpl *pbase, UInt flags)
{
    GUNUSED2(pbase, flags);
}

static GRefCountImpl GRefCountImpl_Null = {GRefCountImpl_AddRefNull, GRefCountImpl_ReleaseNull};

// FUNCTION: 0x00418F60
void GFASTCALL GRefCountImpl_AddRefNormal(GRefCountBaseImpl *pbase)
{
    pbase->RefCount++;
}

// FUNCTION: 0x00418F70
void GFASTCALL GRefCountImpl_ReleaseNormal(GRefCountBaseImpl *pbase, UInt flags)
{
    GUNUSED(flags);
    pbase->RefCount--;
    if (pbase->RefCount == 0)
        delete pbase;
}

static GRefCountImpl GRefCountImpl_Normal = {GRefCountImpl_AddRefNormal, GRefCountImpl_ReleaseNormal};

// FUNCTION: 0x00418F90
GRefCountBaseImpl::GRefCountBaseImpl()
{
    pWeakProxy = 0;
    // operator new stamps the keys: a heap object starts owned by its creator.
    if (RefCount == GFC_REFCOUNT_KEY1 && pRefCountImpl == (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2))
    {
        RefCount = 1;
        pRefCountImpl = &GRefCountImpl_Normal;
        return;
    }
    RefCount = 0;
    pRefCountImpl = &GRefCountImpl_Null;
}

// FUNCTION: 0x00418FD0
GRefCountBaseImpl::GRefCountBaseImpl(GRefCountImpl *pnormalImpl, GRefCountImpl *pnullImpl)
{
    pWeakProxy = 0;
    if (RefCount == GFC_REFCOUNT_KEY1 && pRefCountImpl == (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2))
    {
        RefCount = 1;
        pRefCountImpl = pnormalImpl;
        return;
    }
    RefCount = 0;
    if (pnullImpl == 0)
        pnullImpl = &GRefCountImpl_Null;
    pRefCountImpl = pnullImpl;
}

void GFASTCALL GRefCountImpl_ReleaseThreadSafe(GRefCountBaseImpl *pbase, UInt flags);

void GFASTCALL GRefCountImpl_AddRefThreadSafe(GRefCountBaseImpl *pbase);

static GRefCountImpl GRefCountImpl_ThreadSafe = {GRefCountImpl_AddRefThreadSafe, GRefCountImpl_ReleaseThreadSafe};

// FUNCTION: 0x00419020
GRefCountBaseImpl::~GRefCountBaseImpl()
{
    if (pWeakProxy)
    {
        pWeakProxy->NotifyObjectDied();
        pWeakProxy->Release();
    }
}

// FUNCTION: 0x00419040
bool GRefCountBaseImpl::SetRefCountMode(UInt mode)
{
    if (pRefCountImpl == &GRefCountImpl_Null)
        return false;
    switch (mode)
    {
    case GFC_REFCOUNT_THREADSAFE:
        pRefCountImpl = &GRefCountImpl_ThreadSafe;
        return true;
    case GFC_REFCOUNT_NORMAL:
        pRefCountImpl = &GRefCountImpl_Normal;
        return true;
    }
    return false;
}

// FUNCTION: 0x00419080
GWeakPtrProxy *GRefCountBaseImpl::CreateWeakProxy() const
{
    if (!pWeakProxy)
    {
        pWeakProxy = new GWeakPtrProxy;
        if (!pWeakProxy)
            return 0;
    }
    pWeakProxy->AddRef();
    return pWeakProxy;
}

// FUNCTION: 0x004190C0 GRefCountBaseImpl::`vector deleting destructor'

// GFxResource::AddRef has the same body and shares this address.
// FUNCTION: 0x00419120
void GFASTCALL GRefCountImpl_AddRefThreadSafe(GRefCountBaseImpl *pbase)
{
    InterlockedExchangeAdd((volatile LONG *)&pbase->RefCount, 1);
}

// FUNCTION: 0x00419130
void GFASTCALL GRefCountImpl_ReleaseThreadSafe(GRefCountBaseImpl *pbase, UInt flags)
{
    GUNUSED(flags);
    if (InterlockedExchangeAdd((volatile LONG *)&pbase->RefCount, -1) - 1 == 0)
        delete pbase;
}
