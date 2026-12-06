// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxResourceLib/ResourceSlot.h"
#include "GFxResourceLib.h"
#include "GFxResourceWeakLib.h"
#include "gfx/GFxResource.h"

// === FROM GFxResourceLib.cpp ===

// FUNCTION: 0x0090B0F0 GFxResourceKey::~GFxResourceKey

// FUNCTION: 0x0090B110 GFxResourceWeakLib::ResourceNode::operator==

// FUNCTION: 0x0090B1A0 GFxResourceWeakLib::ResourceNode::HashOp::operator()

// FUNCTION: 0x0090B240
const char *GFxResourceLib::ResourceSlot::GetError() const
{
    return ErrorMessage.ToCStr();
}

// From src/ThirdParty_Scaleform/0x0090B250_FUN_0090B250.cpp
// FUNCTION: 0x0090B250 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxResourceWeakLib::ResourceNode, GFxResourceWeakLib::ResourceNode::HashOp>::
    find_index_core<GFxResourceKey>(const GFxResourceKey &, size_t) const;

// FUNCTION: 0x0090B2B0 std::ghash_set<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc,GFxResourceLib::GFxResourcePtrHashFunc,std::ghashset_entry<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc> >::find_index_core<GFxResource *>

// FUNCTION: 0x0090B310 GFxString::~GFxString

// FUNCTION: 0x0090B330
GFxResourceLib::ResourceSlot::ResourceSlot(GFxResourceWeakLib *plib, const GFxResourceKey &key)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pLib = plib;
    State = Resolve_InProgress;
    pResource = 0;
    Key = key;
}

// FUNCTION: 0x0090B3D0 std::ghash_set<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc,GFxResourceLib::GFxResourcePtrHashFunc,std::ghashset_entry<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc> >::clear

// === FROM GFxResourceWeakLib.cpp ===

// FUNCTION: 0x0090B410 std::ghash_set<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp,GFxResourceWeakLib::ResourceNode::HashOp,std::ghashset_cached_entry<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp> >::remove_alt<GFxResourceKey>

// FUNCTION: 0x0090B500 std::ghash_set<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp,GFxResourceWeakLib::ResourceNode::HashOp,std::ghashset_cached_entry<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp> >::add<GFxResourceWeakLib::ResourceNode>

// From src/ThirdParty_Scaleform/0x0090B620_FUN_0090B620.cpp
// FUNCTION: 0x0090B620 std::ghash_set::add
template void GTL::ghash_set<
    GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc,
    GTL::ghashset_entry<GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc> >::add<GFxResource *>(GFxResource *const
                                                                                                         &,
                                                                                                     size_t);

// FUNCTION: 0x0090B720 remove_alt
template void GTL::ghash_set<GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc>::remove_alt<GFxResource *>(
    GFxResource *const &);

// Shares 0x00419120 with GRefCountImpl_AddRefThreadSafe via /OPT:ICF.
void GFxResource::AddRef()
{
    RefCount.ExchangeAdd_NoSync(1);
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

// FUNCTION: 0x0090B830
GFxResource *GFxResourceLib::ResourceSlot::WaitForResolve()
{
    ResolveComplete.Wait();
    if (pResource)
        pResource->AddRef();
    return pResource;
}

// FUNCTION: 0x0090B860
GFxResource *GFxResourceLib::BindHandle::WaitForResolve()
{
    if (State == RS_Available)
    {
        pResource->AddRef();
        return pResource;
    }
    if (State == RS_Error)
        return 0;

    ResourceSlot *slotVar = pSlot;
    GFxResource *resVar = slotVar->WaitForResolve();
    if (resVar)
    {
        State = RS_Available;
        pResource = resVar;
        resVar->AddRef();
        slotVar->Release();
        return resVar;
    }
    State = RS_Error;
    return 0;
}

// FUNCTION: 0x0090B8C0 std::ghash_set<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc,GFxResourceLib::GFxResourcePtrHashFunc,std::ghashset_entry<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc> >::begin

// From src/ThirdParty_Scaleform/0x0090B900_FUN_0090B900.cpp
// FUNCTION: 0x0090B900 std::ghash_set<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc,GFxResourceLib::GFxResourcePtrHashFunc,std::ghashset_entry<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc> >::set_raw_capacity

// From src/ThirdParty_Scaleform/0x0090BA30_FUN_0090BA30.cpp
// FUNCTION: 0x0090BA30 std::ghash_set<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp,GFxResourceWeakLib::ResourceNode::HashOp,std::ghashset_cached_entry<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp> >::set_raw_capacity
template void GTL::ghash_set<GFxResourceWeakLib::ResourceNode,
                             GFxResourceWeakLib::ResourceNode::HashOp>::set_raw_capacity(size_t);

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

// FUNCTION: 0x0090BBA0
GFxResourceLib::ResourceSlot::~ResourceSlot()
{
    GLock::Locker lock(&pLib->ResourceLock);
    if (State == Resolve_InProgress)
        pLib->Resources.remove(Key);
    else if (pResource)
        pResource->Release();
}

// From src/ThirdParty_Scaleform/0x0090BC40_FUN_0090BC40.cpp
// FUNCTION: 0x0090BC40
void GFxResourceLib::ResourceSlot::Resolve(GFxResource *pres)
{
    GLock::Locker lock(&pLib->ResourceLock);

    pres->AddRef();
    pResource = pres;
    State = Resolve_Success;

    GFxResourceWeakLib::ResourceNode *pnode = pLib->Resources.get(Key);
    pnode->pResource = pres;
    pnode->Type = GFxResourceWeakLib::ResourceNode::Node_Resource;
    pres->SetOwnerResourceLib(pLib);

    ResolveComplete.SetEvent();
}

// FUNCTION: 0x0090BCE0
void GFxResourceLib::ResourceSlot::CancelResolve(const char *error)
{
    GLock::Locker lock(&pLib->ResourceLock);
    State = Resolve_Fail;
    ErrorMessage = error;
    pLib->Resources.remove(Key);
    ResolveComplete.SetEvent();
}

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

// === FROM ResourceSlot.cpp ===

// From src/ThirdParty_Scaleform/0x0090BE50_FUN_0090BE50.cpp
// FUNCTION: 0x0090BE50
GFxResourceLib::ResolveState GFxResourceWeakLib::BindResourceKey(GFxResourceLib::BindHandle *phandle,
                                                                 const GFxResourceKey &k)
{
    GLock::Locker lock(&ResourceLock);

    ResourceNode *pnode = Resources.get(k);
    if (pnode)
    {
        if (pnode->IsResource())
        {
            if (pnode->pResource->AddRef_NotZero())
            {
                phandle->pResource = pnode->pResource;
                phandle->State = GFxResourceLib::RS_Available;
                return GFxResourceLib::RS_Available;
            }
            Resources.remove(k);
        }
        else
        {
            phandle->pSlot = pnode->pResolver;
            phandle->State = GFxResourceLib::RS_WaitingResolve;
            phandle->pSlot->AddRef();
            return phandle->State;
        }
    }

    ResourceSlot *pslot = new ResourceSlot(this, k);
    if (!pslot)
        return GFxResourceLib::RS_Error;

    ResourceNode node;
    node.Type = ResourceNode::Node_Resolver;
    node.pResolver = pslot;
    Resources.add(node);

    phandle->pSlot = pslot;
    phandle->State = GFxResourceLib::RS_NeedsResolve;
    return GFxResourceLib::RS_NeedsResolve;
}

// FUNCTION: 0x0090BFB0
void GFxResourceWeakLib::PinResource(GFxResource *pres)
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
void GFxResourceWeakLib::UnpinResource(GFxResource *pres)
{
    GLock::Locker lock(&ResourceLock);
    if (pStrongLib)
    {
        pStrongLib->PinSet.remove(pres);
        pres->Release();
    }
}

// From src/ThirdParty_Scaleform/0x0090C070_FUN_0090C070.cpp
// FUNCTION: 0x0090C070
void GFxResourceWeakLib::UnpinAll()
{
    GLock::Locker lock(&ResourceLock);
    if (pStrongLib)
    {
        GFxResourceLib::PinHashSet::iterator ihash = pStrongLib->PinSet.begin();
        while (ihash != pStrongLib->PinSet.end())
        {
            (*ihash)->Release();
            ++ihash;
        }
        pStrongLib->PinSet.clear();
    }
}

// FUNCTION: 0x0090C100
void GFxResourceWeakLib::RemoveResourceOnRelease(GFxResource *pres)
{
    GLock::Locker lock(&ResourceLock);
    ResourceNode *pnode = Resources.get(pres->GetKey());
    if (pnode && pnode->IsResource() && pnode->pResource == pres)
        Resources.remove(pres->GetKey());
}

// FUNCTION: 0x0090C1D0
GFxResourceLib::GFxResourceLib()
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pWeakLib = new GFxResourceWeakLib(this);
}

// FUNCTION: 0x0090C220
GFxResourceLib::~GFxResourceLib()
{
    if (pWeakLib)
    {
        pWeakLib->UnpinAll();
        pWeakLib->Release();
    }
}
