// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxResourceWeakLib.h"

// FUNCTION: 0x0090BD30
GFxResourceWeakLib::GFxResourceWeakLib(GFxResourceLib *pstrongLib)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pStrongLib = pstrongLib;
}

// FUNCTION: 0x0090BD70
GFxResourceWeakLib::~GFxResourceWeakLib()
{
    GLock::Locker lock(&ResourceLock);
    GTL::ghash_set<ResourceNode, ResourceNode::HashOp>::iterator ihash;
    for (ihash = Resources.begin(); ihash != Resources.end(); ++ihash)
        ihash->pResource->SetOwnerResourceLib(0);
}

// FUNCTION: 0x0090BFB0
void GFxResourceWeakLib::PinResource(GFxResource* pres)
{
    GLock::Locker lock(&ResourceLock);
    if (pStrongLib)
    {
        if (!pStrongLib->PinSet.get(pres))
        {
            pStrongLib->PinSet.add(pres);
            pres->AddRef();
        }
    }
}

// FUNCTION: 0x0090C030
void GFxResourceWeakLib::UnpinResource(GFxResource* pres)
{
    GLock::Locker lock(&ResourceLock);
    if (pStrongLib)
    {
        pStrongLib->PinSet.remove(pres);
        pres->Release();
    }
}

// FUNCTION: 0x0090C100
void GFxResourceWeakLib::RemoveResourceOnRelease(GFxResource *pres)
{
    GLock::Locker lock(&ResourceLock);
    ResourceNode* pnode = Resources.get(pres->GetKey());
    if (pnode && pnode->IsResource() && pnode->pResource == pres)
        Resources.remove(pres->GetKey());
}
