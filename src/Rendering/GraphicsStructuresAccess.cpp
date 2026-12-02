// The original translation unit of the object 0x005557F0..0x00555820 (tools/tu_map.py): the three free entry points
// of the graphics structures manager.
#include "GraphicsStructures/GraphicsStructuresManager.h"

// FUNCTION: 0x005557F0
GraphicsStructures::GraphicsStructuresManager *GraphicsStructures::CreateManager()
{
    return GraphicsStructuresManager::Create();
}

// FUNCTION: 0x00555800
void GraphicsStructures::DestroyManager()
{
    GraphicsStructuresManager::Destroy();
}

// FUNCTION: 0x00555810
GraphicsStructures::GraphicsStructuresManager *GraphicsStructures::GetManager()
{
    return GraphicsStructuresManager::Get();
}
