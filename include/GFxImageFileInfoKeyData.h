#pragma once
#include "gfx/GFxImageResource.h"

class GFxImageFileInfoKeyData : public GRefCountBase<GFxImageFileInfoKeyData>
{
  public:
    GFxImageFileInfoKeyData(GFxImageFileInfo *fileInfo, GFxFileOpener *fileOpener, GFxImageCreator *imageCreator);

    GPtr<GFxFileOpener> pFileOpener;     // +0x10
    GPtr<GFxImageCreator> pImageCreator; // +0x14
    GPtr<GFxImageFileInfo> pFileInfo;    // +0x18
};
