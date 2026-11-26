// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxLoadProcess.h"

// Binds or creates a GFxMovieDefImpl in the weak resource library.
// FUNCTION: 0x00913810
GFxMovieDefImpl* GFxLoaderImpl::CreateMovieDefImpl(GFxLoadStates* pls,
    GFxMovieDataDef* pmd, UInt loadConstants,
    GFxMovieBindProcess** ppbindProcess, bool checkCreate,
    LoadStackItem* ploadStack)
{
    GUNUSED(checkCreate);
    GFxMovieDefBindStates* pbindStates = pls->GetBindStates();
    GFxResourceLib::BindHandle bh;
    GFxResourceKey key = GFxMovieDefImpl::CreateMovieKey(pmd, pbindStates);
    GFxMovieDefImpl* pm = 0;

    if (pls->GetLib()->BindResourceKey(&bh, key) == GFxResourceLib::RS_NeedsResolve)
    {
        pm = new GFxMovieDefImpl(pmd, pbindStates, pls->pLoaderImpl, loadConstants,
            pls->pLoaderImpl->pSharedState, 0);
        if (ppbindProcess)
        {
            *ppbindProcess = new GFxMovieBindProcess(pls, pm, ploadStack);
            if (!*ppbindProcess)
            {
                if (pm)
                    pm->Release();
                pm = 0;
            }
        }
        if (pm)
        {
            bh.ResolveResource(pm);
        }
        else
        {
            GFxString errorMessage = GFxString("Failed to bind SWF file \"") + pmd->GetFileURL() + "\"\n";
            bh.CancelResolve(errorMessage.ToCStr());
            return 0;
        }
    }
    else
    {
        pm = (GFxMovieDefImpl*)bh.WaitForResolve();
        if (!pm)
        {
            if (pls->GetLog())
                pls->GetLog()->LogError("Error: %s", bh.GetResolveError());
            return 0;
        }
    }

    return pm;
}
