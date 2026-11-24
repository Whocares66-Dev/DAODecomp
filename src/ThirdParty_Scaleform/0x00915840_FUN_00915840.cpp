// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// GFxLoaderImpl's constructor on the SDK's classes (gfx/GFxLoaderImpl.h): the shared state with the game's default
// states (log, image creator, no font pack parameters, font cache manager, text clipboard, text key map).
#include "../../include/GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include <new>

// FUNCTION: 0x009143C0 GFxLoaderImpl::GetSharedImpl
// FUNCTION: 0x00915840
GFxLoaderImpl::GFxLoaderImpl(GFxResourceLib* pownerLib)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    if (pownerLib)
        pWeakResourceLib = pownerLib->GetWeakLib();
    pSharedState = *new GFxSharedStateImpl(0);

    if (pSharedState) {
        pSharedState->SetLog(GPtr<GFxLog>(*new GFxLog));
        pSharedState->SetImageCreator(GPtr<GFxImageCreator>(*new GFxImageCreator));
        pSharedState->SetFontPackParams(0);
        pSharedState->SetFontCacheManager(GPtr<GFxFontCacheManager>(*new GFxFontCacheManager(true)));
        pSharedState->SetTextClipboard(GPtr<GFxTextClipboard>(*new GFxTextClipboard));
        pSharedState->SetTextKeyMap(GPtr<GFxTextKeyMap>(*(new GFxTextKeyMap)->InitWindowsKeyMap()));
    }
}
