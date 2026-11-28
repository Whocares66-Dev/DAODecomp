// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

#include "gfx/GFxResourceHandle.h"

GFxResource *(GFxResourceHandle::*EmitResourceHandleLookup)(const GFxResourceBinding *) const =
    &GFxResourceHandle::GetResource;
GFxResource *(GFxResourceHandle::*EmitResourceHandleBindingLookup)(GFxResourceBinding *, GFxResourceBinding **) const =
    &GFxResourceHandle::GetResourceAndBinding;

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
