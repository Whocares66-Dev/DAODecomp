#pragma once
// GFxLoader as the game has it (SL, 2026-11-24): the SDK's class, with a constructor taking the file opener, the zlib
// support and the jpeg support states by reference (0x0090C7A0, ret 0xC), and the GFxLoaderImpl and resource
// library at +4 and +8 (its vftable 0x00B47F68 repeats GFxSharedState's slots 2-4 and adds CheckTagLoader).
#include "GRefCountBaseImpl.h"
#include "GFxResourceLib.h"
#include "GFxSharedState.h"
#include "GFxLoaderImpl.h"
#include "GFxFileOpener.h"
#include "GFxZlibSupport.h"
#include "GFxJpegSupport.h"
#include "GFxParseControl.h"

class GFxLoader : public GFxSharedState {
    GFxLoaderImpl* pImpl;
    GFxResourceLib* pStrongResourceLib;
protected:
    virtual GFxSharedState* GetSharedImpl() const;
    virtual int CheckTagLoader(int tagType) const;
public:
    GFxLoader(const GPtr<GFxFileOpener>& fileOpener, const GPtr<GFxZlibSupport>& zlibSupport,
              const GPtr<GFxJpegSupport>& jpegSupport);
    virtual ~GFxLoader();
    // The SDK's CreateMovie returns a GFxMovieDef*.
    int CreateMovie(const char* pfilename, unsigned loadConstants = 0);
};
