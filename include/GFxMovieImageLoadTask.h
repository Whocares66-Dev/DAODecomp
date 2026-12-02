#pragma once
#include "gfx/GFxLoaderImpl.h"
class GFxMovieImageLoadTask : public GFxLoaderTask
{
  public:
    GFxMovieImageLoadTask(GFxMovieDataDef *, GFxMovieDefImpl *, GFile *, GFxLoader::FileFormatType,
                          GFxLoadStates *); // 0x009143D0
    virtual inline ~GFxMovieImageLoadTask();       // 0x00915150 (deleting destructor)
    virtual void Execute();                 // 0x00914440
    GPtr<GFxMovieDataDef> data;
    GPtr<GFxMovieDefImpl> movie;
    GPtr<GFile> file;
    GFxLoader::FileFormatType fileType;
    GPtr<GFxResource> imageResource;
};
typedef char VerifyImageLoadTaskSize[sizeof(GFxMovieImageLoadTask) == 0x30 ? 1 : -1];
