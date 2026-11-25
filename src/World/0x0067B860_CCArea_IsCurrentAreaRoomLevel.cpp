#include "CClientExoApp.h"
#include "CCArea.h"
#include "EC/ChunkManager.h"

// FUNCTION: 0x0067B860
bool CCArea::IsCurrentAreaRoomLevel()
{
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0 && area->chunkManager_658 != 0) {
        return area->chunkManager_658->layoutType == 2;
    }
    return false;
}