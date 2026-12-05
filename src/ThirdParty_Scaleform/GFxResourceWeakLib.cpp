// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxResourceWeakLib.h"
#include "GFxResourceLib/ResourceSlot.h"
#include "gfx/GFxResource.h"

template __declspec(noinline) void GTL::ghash_set<
    GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc,
    GTL::ghashset_entry<GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc> >::clear();

// Defined out of line in src/ThirdParty_Scaleform/GFxResourceLib.cpp (0x0090B900, 301 bytes).
template <>
void GTL::ghash_set<
    GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc,
    GTL::ghashset_entry<GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc> >::set_raw_capacity(size_t);

// FUNCTION: 0x0090B1A0 GFxResourceWeakLib::ResourceNode::HashOp::operator()

// From src/ThirdParty_Scaleform/0x0090B250_FUN_0090B250.cpp
// FUNCTION: 0x0090B250 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxResourceWeakLib::ResourceNode, GFxResourceWeakLib::ResourceNode::HashOp>::
    find_index_core<GFxResourceKey>(const GFxResourceKey &, size_t) const;

// FUNCTION: 0x0090B2B0 std::ghash_set<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc,GFxResourceLib::GFxResourcePtrHashFunc,std::ghashset_entry<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc> >::find_index_core<GFxResource *>

// FUNCTION: 0x0090B500 std::ghash_set<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp,GFxResourceWeakLib::ResourceNode::HashOp,std::ghashset_cached_entry<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp> >::add<GFxResourceWeakLib::ResourceNode>

// FUNCTION: 0x0090B720 remove_alt
template void GTL::ghash_set<GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc>::remove_alt<GFxResource *>(
    GFxResource *const &);

// FUNCTION: 0x0090B8C0 std::ghash_set<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc,GFxResourceLib::GFxResourcePtrHashFunc,std::ghashset_entry<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc> >::begin

// From src/ThirdParty_Scaleform/0x0090BA30_FUN_0090BA30.cpp
// FUNCTION: 0x0090BA30 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxResourceWeakLib::ResourceNode,
                             GFxResourceWeakLib::ResourceNode::HashOp>::set_raw_capacity(size_t);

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
        for (; ihash != pStrongLib->PinSet.end(); ++ihash)
            (*ihash)->Release();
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
