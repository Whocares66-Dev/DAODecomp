// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxResourceLib.h"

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
