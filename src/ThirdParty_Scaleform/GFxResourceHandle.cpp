// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

#include "gfx/GFxResourceHandle.h"
#include "GFxResource.h"
#include "ResourceHandle.h"

GFxResource *(GFxResourceHandle::*EmitResourceHandleLookup())(const GFxResourceBinding *) const
{
    return &GFxResourceHandle::GetResource;
}
GFxResource *(GFxResourceHandle::*EmitResourceHandleBindingLookup())(GFxResourceBinding *, GFxResourceBinding **) const
{
    return &GFxResourceHandle::GetResourceAndBinding;
}

// FUNCTION: 0x00910240
void GFxResourceHandle::Assign(const GFxResourceHandle &other)
{
    if (other.HType == RH_Pointer && other.pResource)
        other.pResource->AddRef();
    if (HType == RH_Pointer && pResource)
        pResource->Release();
    HType = other.HType;
    BindIndex = other.BindIndex;
}

// FUNCTION: 0x00918190 GFxResourceHandle::GetResource

// FUNCTION: 0x009181E0 GFxResourceHandle::GetResourceAndBinding

// From src/ThirdParty_Scaleform/0x0095E300_FUN_0095E300.cpp
// FUNCTION: 0x0095E300
ResourceHandle &ResourceHandle::operator=(const ResourceHandle &other)
{
    target = other.target;
    if (*reinterpret_cast<const int *>(&other.weak) == 0 && reinterpret_cast<GFxResource *const *>(&other)[2] != 0)
        ((GFxResource *)reinterpret_cast<GFxResource *const *>(&other)[2])->AddRef();
    if (*reinterpret_cast<const int *>(&weak) == 0 && reinterpret_cast<GFxResource **>(this)[2] != 0)
        reinterpret_cast<GFxResource **>(this)[2]->Release();
    *reinterpret_cast<int *>(&weak) = *reinterpret_cast<const int *>(&other.weak);
    reinterpret_cast<GFxResource **>(this)[2] = reinterpret_cast<GFxResource *const *>(&other)[2];
    return *this;
}
