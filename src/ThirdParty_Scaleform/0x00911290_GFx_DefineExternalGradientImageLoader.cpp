// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxTagLoaders.h"

extern GFxResourceHandle GFx_CreateImageFileResource(
    GFxLoadProcess* p, GFxResourceId rid,
    const char* pimageFileName, const char* pimageExportName,
    UInt16 bitmapFormat, UInt16 targetWidth, UInt16 targetHeight);

// FUNCTION: 0x00911290
void GSTDCALL GFx_DefineExternalGradientImageLoader(GFxLoadProcess* p, const GFxTagInfo& tagInfo)
{
    GFxStream* in = p->GetStream();
    UInt gradientId = in->ReadU16();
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
