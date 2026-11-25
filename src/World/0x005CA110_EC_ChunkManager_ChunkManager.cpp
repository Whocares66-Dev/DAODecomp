#include "EC/ChunkManager.h"

// FUNCTION: 0x005CA110
EC::ChunkManager::~ChunkManager()
{
    bool loaded = flag510;
    if (loaded) {
        Unload();
    }
}