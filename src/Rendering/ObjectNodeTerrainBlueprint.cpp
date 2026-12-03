// The original translation unit of the object 0x005B22A0..0x005B2470 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include <new>
#include "TexManager/TextureManager.h"

int g_terrainMaskTextureCounter;

#include "Graphics/MemoryFootprintTally.h"
#include "Graphics/Texture.h"
#include "Multithreading/SynchSafePointer.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"
#include "ResourceHandle.h"
#pragma inline_depth(0)
#pragma inline_depth()

template <> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

namespace GraphicsStructures
{
unsigned int GetVertexStride(void *declaration);

}

static __forceinline Graphics::Batch *CreateTerrainBatch(
    Graphics::GraphicsDriver *driver, Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &mesh,
    ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams, unsigned count, void *volatile &declaration,
    volatile unsigned &vertexCount, Graphics::Batch *previous)
{
    if (previous)
        driver->DestroyBatch(previous);
    return driver->CreateIndexedBatch(mesh.Get()->deviceBuffer1, &streams, count, 0, 0, 0, 0, declaration, vertexCount,
                                      0, true);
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

// The inline body this unit expands (0x005B1FD0 is annotated in ObjectNodeTerrainBlueprint_GetNodeSize.cpp).
inline GraphicsStructures::IObjectNodeTerrain::~IObjectNodeTerrain()
{
}

// FUNCTION: 0x005B2300
GraphicsStructures::ObjectNodeTerrain::~ObjectNodeTerrain()
{
}

// FUNCTION: 0x005B2430
void GraphicsStructures::ObjectNodeTerrain::GetWorldPosition(float *out)
{
    GetWorldTranslationXYZ(out);
}

// FUNCTION: 0x005B2450
bool GraphicsStructures::ObjectNodeTerrain::slot1E()
{
    return IsWorldPlacementBaked();
}
