#ifndef DAO_ROOT_GFXLOADER_H
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#else
#define DAO_ROOT_GFXLOADER_H
// This header, with the root headers it includes (GFxState.h, GFxSharedState.h, GFxLog.h, the state classes and
// GFxMovieInfo.h ... GFxWWHelper.h: the 25 classes of the SDK's GFxLoader.h, settled from the exe), replaces the SDK's
// gfx/GFxLoader.h and gfx/GFxLog.h for game code. The include guard set at the end tells the gfx headers that reach
// them (gfx/GFxPlayer.h, gfx/GFxObject.h ...) so: include this header before any of those.
// GFxLoader as the game has it (SL, 2026-11-24): the SDK's class, with a constructor taking the file opener, the zlib
// support and the jpeg support states by reference (0x0090C7A0, ret 0xC), and the GFxLoaderImpl and resource
// library at +4 and +8 (its vftable 0x00B47F68 repeats GFxSharedState's slots 2-4 and adds CheckTagLoader).
#include "GRefCountBaseImpl.h"
#include "GFxResourceLib.h"
#include "GFxSharedState.h"
#include "GFxFileOpener.h"
#include "GFxZlibSupport.h"
#include "GFxJpegSupport.h"
#include "GFxParseControl.h"
#include "GFxLog.h"
#include "GFxMovieInfo.h"
#include "GFxExporterInfo.h"
#include "GFxWWHelper.h"

class GFxLoaderImpl;

class GFxLoader : public GFxSharedState
{
    class GFxLoaderImpl* pImpl;
    GFxResourceLib* pStrongResourceLib;

    protected:
    virtual GFxSharedState* GetSharedImpl() const;

    // An int in the game (the SDK's returns bool).
    virtual int CheckTagLoader(int tagType) const;

    public:

    // The game's constructor takes the file opener, the zlib support and the jpeg support states (the SDK's takes the
    // file opener and the verbose parse flags): 0x0090C7A0, ret 0xC.
    GFxLoader(const GPtr<GFxFileOpener>& fileOpener, const GPtr<GFxZlibSupport>& zlibSupport,
              const GPtr<GFxJpegSupport>& jpegSupport);

    virtual ~GFxLoader();

    void SetResourceLib(GFxResourceLib *plib);
    GFxResourceLib* GetResourceLib() const;

    enum LoadConstants
    {

        LoadAll = 0x00000000,

        LoadWaitCompletion = 0x00000001,
        LoadWaitFrame1 = 0x00000002,

        LoadOrdered = 0x00000010,

        LoadThreadedBinding = 0x00000020,

        LoadOnThread = 0x00000040,

        LoadKeepBindData = 0x00000080,

        LoadImageFiles = 0x00010000,

        LoadDisableSWF = 0x00080000,

        LoadDisableImports = 0x00100000,

        LoadQuietOpen = 0x00200000,

    };

    bool GetMovieInfo(const char *pfilename, GFxMovieInfo *pinfo, bool getTagCount = 0,
    UInt loadLibConstants = LoadAll );

    GFxMovieDef* CreateMovie(const char *pfilename, UInt loadConstants = LoadAll );

    void UnpinAll();

    void CancelLoading();
};
#endif
#endif
