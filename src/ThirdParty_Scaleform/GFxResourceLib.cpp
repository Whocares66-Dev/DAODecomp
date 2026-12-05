// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxResourceLib/ResourceSlot.h"
#include "GFxResourceLib.h"

// FUNCTION: 0x0090B3D0 std::ghash_set<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc,GFxResourceLib::GFxResourcePtrHashFunc,std::ghashset_entry<GFxResource *,GFxResourceLib::GFxResourcePtrHashFunc> >::clear

// From src/ThirdParty_Scaleform/0x0090B620_FUN_0090B620.cpp
// FUNCTION: 0x0090B620 std::ghash_set::add
template void GTL::ghash_set<
    GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc,
    GTL::ghashset_entry<GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc> >::add<GFxResource *>(GFxResource *const
                                                                                                         &,
                                                                                                     size_t);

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

// From src/ThirdParty_Scaleform/0x0090B900_FUN_0090B900.cpp
// FUNCTION: 0x0090B900 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<
    GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc,
    GTL::ghashset_entry<GFxResource *, GFxResourceLib::GFxResourcePtrHashFunc> >::set_raw_capacity(size_t);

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
