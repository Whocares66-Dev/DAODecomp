#pragma once
// GFxImageResource: the SDK class's layout and members (include/gfx/GFxImageResource.h: GFxResource, then pImageInfo
// +0xC, Key +0x10, UseType +0x18; constructors 0x00913D70 and 0x0091DE90, GetResourceTypeCode 0x00913E00 = Image
// type code | use). That header is not included: it pulls in the SDK's GFxLoader.h, an older version than the game's
// loader layer (dev/2026-11-24-cluster-SG.md, SL). GImageInfoBase is still the root copy (GImageInfoBaseImpl.h).
#include "GFxResource.h"
#include "GImageInfoBaseImpl.h"

class GFxImageResource : public GFxResource
{
protected:
    GPtr<GImageInfoBase> pImageInfo;
    GFxResourceKey       Key;
    ResourceUse          UseType;

public:
    GFxImageResource(GImageInfoBase* imageArg, ResourceUse useArg = Use_Bitmap)
    {
        pImageInfo = imageArg;
        UseType = useArg;
    }
    GFxImageResource(GImageInfoBase* imageArg, const GFxResourceKey& keyArg, ResourceUse useArg = Use_Bitmap)
    {
        pImageInfo = imageArg;
        Key = keyArg;
        UseType = useArg;
    }

    inline GImageInfoBase* GetImageInfo() const { return pImageInfo.GetPtr(); }
    inline void SetImageInfo(GImageInfoBase* imageInfoArg) { pImageInfo = imageInfoArg; }

    inline UInt GetWidth() const { return pImageInfo ? pImageInfo->GetWidth() : 0; }
    inline UInt GetHeight() const { return pImageInfo ? pImageInfo->GetHeight() : 0; }

    const char* GetFileURL() const { return Key.GetFileURL(); }

    virtual GFxResourceKey GetKey() { return Key; }
    virtual UInt GetResourceTypeCode() const { return MakeTypeCode(RT_Image, UseType); }
};
