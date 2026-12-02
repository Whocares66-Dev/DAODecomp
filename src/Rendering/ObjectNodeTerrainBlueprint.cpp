#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"

#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"

// FUNCTION: 0x0058C460
GraphicsStructures::ObjectNodeTerrainBlueprint::ObjectNodeTerrainBlueprint()
{
}

// FUNCTION: 0x0058C4E0
GraphicsStructures::ObjectNodeTerrainBlueprint::~ObjectNodeTerrainBlueprint()
{
}

// FUNCTION: 0x005B1E80
unsigned GraphicsStructures::ObjectNodeTerrainBlueprint::GetNodeSize()
{
    return 1136;
}

// FUNCTION: 0x005B22A0
void GraphicsStructures::ObjectNodeTerrainBlueprint::GetMemoryFootprint(int *size, int *extra)
{
    int *totalSize = size;
    *totalSize = 0;
    int *extraSize = extra;
    *extraSize = 0;
    *totalSize = *totalSize + 0x190;
    *totalSize = *totalSize + name0.size() * sizeof(wchar_t);
    *totalSize = *totalSize + name1.size() * sizeof(wchar_t);
    *totalSize = *totalSize + name2.size() * sizeof(wchar_t);
    ObjectNodeBlueprint::GetMemoryFootprint(reinterpret_cast<int *>(&size), reinterpret_cast<int *>(&extra));
    *totalSize = *totalSize + (int)size;
    *extraSize = *extraSize + (int)extra;
}
