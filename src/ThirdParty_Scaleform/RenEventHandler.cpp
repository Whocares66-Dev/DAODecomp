#include "GFxFontCacheManagerImpl/RenEventHandler.h"

// From src/ThirdParty_Scaleform/0x00972970_FUN_00972970.cpp
// FUNCTION: 0x00972970
void GFxFontCacheManagerImpl::RenEventHandler::OnEvent(GRenderer *renderer, GRenderer::EventHandler::EventType event)
{
    pSelf->UnlockAllGlyphs();
    if (event == GRenderer::EventHandler::Event_RendererReleased && pSelf->pRenderer && pSelf->pRenderer == renderer)
    {
        pSelf->pRenderer->RemoveEventHandler(&pSelf->FrameHandler);
        pSelf->pRenderer = 0;
    }
}
