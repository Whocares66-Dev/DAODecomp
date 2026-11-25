#include "EC/ChunkManager.h"

// FUNCTION: 0x005D0E20
int EC::ChunkManager::GetRoomIdOfCell(int key)
{
    return roomIdOfCell.FindValue(key);
}