#pragma once
#include "GRefCountBase.h"

class GFile;
class GJPEGInputImpl_jpeglib;
class GJPEGOutputImpl_jpeglib;

class GJPEGSystem : public GRefCountBase<GJPEGSystem>
{
  public:
    virtual ~GJPEGSystem();
    virtual GJPEGInputImpl_jpeglib *FUN_0090AD00(GFile *) = 0;
    virtual GJPEGInputImpl_jpeglib *vfunction3(int, int) = 0;
    virtual GJPEGInputImpl_jpeglib *FUN_0090AD40(GFile *) = 0;
    virtual GJPEGOutputImpl_jpeglib *FUN_0090B090(void *) = 0;
    virtual GJPEGOutputImpl_jpeglib *FUN_0090B040(GFile *, int, int, int) = 0;
};
