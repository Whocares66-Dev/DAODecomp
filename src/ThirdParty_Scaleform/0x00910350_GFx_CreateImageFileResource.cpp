// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxTagLoaders.h"

// Creates an image file resource data entry and registers it with the load process.
// FUNCTION: 0x00910350
static GFxResourceHandle GFx_CreateImageFileResource(
    GFxLoadProcess* p, GFxResourceId rid,
    const char* pimageFileName, const char* pimageExportName,
    UInt16 bitmapFormat, UInt16 targetWidth, UInt16 targetHeight)
{
    GFxResourceHandle hres;
    GPtr<GFxImageFileInfo> pimageFileInfo = *new GFxImageFileInfo;
    if (pimageFileInfo)
    {
        pimageFileInfo->FileName      = pimageFileName;
        pimageFileInfo->ExportName    = pimageExportName;
        pimageFileInfo->pExporterInfo = p->GetExporterInfo();
        pimageFileInfo->Format        = (GFxFileConstants::FileFormatType)bitmapFormat;
        pimageFileInfo->TargetWidth   = targetWidth;
        pimageFileInfo->TargetHeight  = targetHeight;

        if (rid.GetIdType() == GFxResourceId::IdType_FontImage)
            pimageFileInfo->Use = GFxResource::Use_FontTexture;

        hres = p->AddDataResource(rid, GFxImageFileResourceCreator::CreateImageFileResourceData(pimageFileInfo));
    }
    return hres;
}

void GSTDCALL GFx_DefineExternalGradientImageLoader(GFxLoadProcess* p, const GFxTagInfo& tagInfo)
{
    GFxStream* in = p->GetStream();
    UInt16 gradientId = in->ReadU16();
    GFxResourceId rid(gradientId | GFxResourceId::IdType_GradientImage);
    UInt16 bitmapFormat = in->ReadU16();
    UInt16 gradSize = in->ReadU16();
    char* pimageFileName = in->ReadStringWithLength();
    in->LogParse("  DefineExternalGradientImage: tagInfo.TagType = %d, id = 0x%X, fmt = %d, name = '%s', size = %d\n",
        tagInfo.TagType, rid.GetIdValue(), bitmapFormat, pimageFileName, gradSize);
    GFx_CreateImageFileResource(p, rid, pimageFileName, "", bitmapFormat, gradSize, gradSize);
    if (pimageFileName)
        GFREE(pimageFileName);
}
