// Candidate for 0x0067B390 CCArea::UnloadRooms.

#include "CCArea.h"
#include "EC/ChunkManager.h"

// FUNCTION: 0x0067B390
void CCArea::UnloadRooms()
{
    if (chunkManager_658)
        chunkManager_658->UnloadRooms();
}