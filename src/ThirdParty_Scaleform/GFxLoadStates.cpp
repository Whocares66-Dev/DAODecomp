// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxTaskManager.h"
#include "gfx/GFxRenderConfig.h"
#include "GFxZlibSupport.h"

// FUNCTION: 0x0091F160
GFxLoadStates::GFxLoadStates() : ThreadedLoading(false)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
}

// FUNCTION: 0x0091F1C0
GFxLoadStates::GFxLoadStates(GFxLoaderImpl *ploader, GFxSharedState *pstates, GFxMovieDefBindStates *pbindStates)
    : ThreadedLoading(false)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pLoaderImpl = ploader;
    pWeakResourceLib = ploader->GetWeakLib();
    if (!pstates)
        pstates = ploader;
    if (pbindStates)
        pBindStates = *new GFxMovieDefBindStates(pbindStates);
    else
        pBindStates = *new GFxMovieDefBindStates(pstates);
    pLog = pstates->GetLog();
    pParseControl = pstates->GetParseControl();
    pProgressHandler = pstates->GetProgressHandler();
    pFontCacheManager = pstates->GetFontCacheManager();
    pTaskManager = pstates->GetTaskManager();
    pRenderConfig = pstates->GetRenderConfig();
    pJpegSupport = GPtr<GRefCountBaseImpl>(*pstates->GetStateAddRef(GFxState::State_JpegSupport));
    pZlibSupport = GPtr<GFxZlibSupport>(*(GFxZlibSupport *)pstates->GetStateAddRef(GFxState::State_ZlibSupport));
    pPngSupport = GPtr<GRefCountBaseImpl>(*pstates->GetStateAddRef((GFxState::StateType)0x1F));
}

// FUNCTION: 0x0091F500
GFxLoadStates::~GFxLoadStates()
{
}

// FUNCTION: 0x0091F620
GFxLoadStates *GFxLoadStates::CloneForImport() const
{
    GPtr<GFxMovieDefBindStates> pbindStates = *new GFxMovieDefBindStates(pBindStates);
    GFxLoadStates *pnewStates = new GFxLoadStates;
    if (pnewStates)
    {
        pnewStates->pBindStates = pbindStates;
        pnewStates->pLoaderImpl = pLoaderImpl;
        pnewStates->pLog = pLog;
        pnewStates->pProgressHandler = pProgressHandler;
        pnewStates->pTaskManager = pTaskManager;
        pnewStates->pFontCacheManager = pFontCacheManager;
        pnewStates->pParseControl = pParseControl;
        pnewStates->pWeakResourceLib = pWeakResourceLib;
        pnewStates->pJpegSupport = pJpegSupport;
        pnewStates->pZlibSupport = pZlibSupport;
        pnewStates->pPngSupport = pPngSupport;
        pnewStates->pRenderConfig = pRenderConfig;
    }
    return pnewStates;
}
