// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxImageResource.h"
#include "GFxImageFileInfoKeyData.h"
#include "GFxImageFileKeyInterface.h"

static GFxImageFileKeyInterface s_imageFileKeyInterface;

// Creates resource key for image file information.
// From src/ThirdParty_Scaleform/0x0097AEE0_FUN_0097AEE0.cpp
// FUNCTION: 0x0097AEE0
GFxResourceKey GFxImageResource::CreateImageFileKey(GFxImageFileInfo *pfileInfo, GFxFileOpener *pfileOpener,
                                                    GFxImageCreator *pimageCreator)
{
    GPtr<GFxImageFileInfoKeyData> pdata =
        *new GFxImageFileInfoKeyData((Ref *)pfileInfo, (Ref *)pfileOpener, (Ref *)pimageCreator);
    return GFxResourceKey(&s_imageFileKeyInterface, pdata);
}
