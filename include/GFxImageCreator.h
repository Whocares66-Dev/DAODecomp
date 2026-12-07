#pragma once
#include <windows.h>
#include "GFxState.h"
#include "GFxLoaderForward.h"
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
    // Decodes the image file of a given format (mode 3 loads a TGA as an alpha-only image).
    static GImage *LoadBuiltinImage(GFile *file, int type, int mode, GFxLog *log, GFxJpegSupport *jpeg,
                                    GFxPNGSupport *png);
    bool KeepImageBindData;
};
