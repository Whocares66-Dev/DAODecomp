// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxImageFileInfoKeyData.h"
#include "GFxImageFileKeyInterface.h"
#include "GFxResourceData/DataInterface.h"
#include "GRefCountBaseImpl.h"
#include "gfx/GRefCount.h"

static GFxImageFileKeyInterface s_imageFileKeyInterface;

// Creates resource data for image file information.
// From src/ThirdParty_Scaleform/0x0097AEE0_FUN_0097AEE0.cpp
// FUNCTION: 0x0097AEE0
GFxResourceData *FUN_0097AEE0(GFxResourceData *out, int a, int b, int c)
{
    GFxImageFileInfoKeyData *mem = (GFxImageFileInfoKeyData *)GMemory::Alloc(0x1c);
    GFxImageFileInfoKeyData *p;
    if (mem)
    {
        GRefCountBaseImpl::InitNewRefCountMem(mem);
        p = ::new (mem) GFxImageFileInfoKeyData((Ref *)a, (Ref *)b, (Ref *)c);
    }
    else
        p = 0;
    GFxResourceData::DataInterface *iface = (GFxResourceData::DataInterface *)&s_imageFileKeyInterface;
    out->GFxResourceData::GFxResourceData(iface, p);
    if (p)
        p->Release();
    return out;
}
