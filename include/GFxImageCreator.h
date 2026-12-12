#pragma once
#include <windows.h>
#include "GFxState.h"
#include "GFxLoaderForward.h"
#include "GFxResource.h"
class GImageInfoBase;

class GFile;
class GFxLog;
class GFxJpegSupport;
class GFxPNGSupport;
class GImage;

class GFxImageCreateInfo;

class GFxImageCreator : public GFxState
{
  public:
    __forceinline GFxImageCreator(bool keepImageBindDataArg = false)
        : GFxState(State_ImageCreator), KeepImageBindData(keepImageBindDataArg)
    {
    }
    bool IsKeepingImageData() const
    {
        return KeepImageBindData;
    }
    virtual GImageInfoBase *CreateImage(const GFxImageCreateInfo &ci); // new slot 1, matched, 0x0090C8B0
    // Font textures request alpha-only TGA decoding.
    static GImage *LoadBuiltinImage(GFile *file, GFxFileConstants::FileFormatType type, GFxResource::ResourceUse use,
                                    GFxLog *log, GFxJpegSupport *jpeg, GFxPNGSupport *png);
    bool KeepImageBindData;
};
