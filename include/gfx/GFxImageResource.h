#ifndef INC_GFXIMAGERESOURCE_H
#define INC_GFXIMAGERESOURCE_H

#include "GFxResource.h"
#include "GFxLoader.h"

#include "GRenderer.h"
#include "GImageInfo.h"

class GFxImageInfoBase;

struct GFxImageFileInfo : public GFxResourceFileInfo
{
    UInt16 TargetWidth;
    UInt16 TargetHeight;

    GFxResource::ResourceUse Use;
    GFxString ExportName;

    GFxImageFileInfo()
    {
        // GFx_CreateImageFileResource clears only the height here (0x009103BD).
        TargetHeight = 0;
        Use = GFxResource::Use_Bitmap;
    }
    GFxImageFileInfo(const GFxImageFileInfo &otherArg) : GFxResourceFileInfo(otherArg)
    {
        TargetWidth = otherArg.TargetWidth;
        TargetHeight = otherArg.TargetHeight;
        Use = otherArg.Use;
    }
};

class GFxImageResource : public GFxResource
{
  protected:
    GPtr<GImageInfoBase> pImageInfo;

    GFxResourceKey Key;

    ResourceUse UseType;

  public:
    GFxImageResource(GImageInfoBase *imageArg, ResourceUse useArg = Use_Bitmap)
    {
        pImageInfo = imageArg;
        UseType = useArg;
    }
    GFxImageResource(GImageInfoBase *imageArg, const GFxResourceKey &keyArg, ResourceUse useArg = Use_Bitmap)
    {
        pImageInfo = imageArg;
        Key = keyArg;
        UseType = useArg;
    }

    inline GImageInfoBase *GetImageInfo() const
    {
        return pImageInfo.GetPtr();
    }
    inline void SetImageInfo(GImageInfoBase *imageInfoArg)
    {
        pImageInfo = imageInfoArg;
    }

    inline UInt GetWidth() const
    {
        return pImageInfo ? pImageInfo->GetWidth() : 0;
    }
    inline UInt GetHeight() const
    {
        return pImageInfo ? pImageInfo->GetHeight() : 0;
    }

    const char *GetFileURL() const
    {
        return Key.GetFileURL();
    }

    virtual GFxResourceKey GetKey()
    {
        return Key;
    }
    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_Image, UseType);
    }

    static GFxResourceKey CreateImageFileKey(GFxImageFileInfo *pfileInfo, GFxFileOpener *pfileOpener,
                                             GFxImageCreator *pimageCreator);
};

class GFxLog;
class GFxJpegSupport;
class GFxPNGSupport;

class GFxImageCreateInfo
{
  public:
    enum InputType
    {
        Input_None,
        Input_Image,
        Input_File,
    };

    InputType Type;
    GFxResource::ResourceUse Use;

    const char *pExportName;

    union {
        GImage *pImage;
        GFxImageFileInfo *pFileInfo;
    };

    GFxFileOpener *pFileOpener;

    GFxRenderConfig *pRenderConfig;

    GFxLog *pLog;
    GFxJpegSupport *pJpegSupport;
    GFxPNGSupport *pPngSupport;

    bool ThreadedLoading;

    GFxImageCreateInfo()
    {
        Type = Input_None;
        pFileInfo = 0;
        pExportName = 0;
        Use = GFxResource::Use_None;

        pFileOpener = 0;
        pRenderConfig = 0;
        pLog = 0;
        pJpegSupport = 0;
        pPngSupport = 0;
        ThreadedLoading = false;
    }
    // Two constructors with their own bodies: the exe stores the render config before the log in the four-argument
    // one (GFxImageResourceCreator::CreateResource, GFxGradientData::CreateImageResource, the font glyph packer)
    // and after the PNG support in the three-argument one (GFxMovieImageLoadTask::Execute).
    GFxImageCreateInfo(GImage *imageArg, GFxResource::ResourceUse ruArg, GFxRenderConfig *rconfigArg, GFxLog *plogArg)
    {
        Type = Input_Image;
        pImage = imageArg;
        pExportName = 0;
        Use = ruArg;

        pFileOpener = 0;
        pRenderConfig = rconfigArg;
        pLog = plogArg;
        pJpegSupport = 0;
        pPngSupport = 0;
        ThreadedLoading = false;
    }
    GFxImageCreateInfo(GImage *imageArg, GFxResource::ResourceUse ruArg, GFxRenderConfig *rconfigArg)
    {
        Type = Input_Image;
        pImage = imageArg;
        pExportName = 0;
        Use = ruArg;

        pFileOpener = 0;
        pLog = 0;
        pJpegSupport = 0;
        pPngSupport = 0;
        pRenderConfig = rconfigArg;
        ThreadedLoading = false;
    }

    void SetStates(GFxFileOpener *openerArg, GFxRenderConfig *rconfigArg)
    {
        pFileOpener = openerArg;
        pRenderConfig = rconfigArg;
    }

    void SetStates(GFxFileOpener *openerArg, GFxRenderConfig *rconfigArg, GFxLog *plogArg, GFxJpegSupport *pjpegArg,
                   GFxPNGSupport *ppngArg)
    {
        pFileOpener = openerArg;
        pRenderConfig = rconfigArg;
        pLog = plogArg;
        pJpegSupport = pjpegArg;
        pPngSupport = ppngArg;
    }

    void SetType(InputType itypeArg)
    {
        Type = itypeArg;
    }
    void SetImage(GImage *imageArg)
    {
        SetType(Input_Image);
        pImage = imageArg;
    }
};

#endif
