// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxResourceLib.h"

// FUNCTION: 0x0090B860
GFxResource* GFxResourceLib::BindHandle::WaitForResolve()
{
    if (State == RS_Available)
    {
        pResource->AddRef();
        return pResource;
    }
    if (State == RS_Error)
        return 0;

    ResourceSlot* slotVar = pSlot;
    GFxResource* resVar = slotVar->WaitForResolve();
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
