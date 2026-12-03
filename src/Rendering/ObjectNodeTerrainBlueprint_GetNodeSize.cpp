// The original translation unit of the object 0x005B1E80..0x005B2260 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include <new>
#include "TexManager/TextureManager.h"

extern int g_terrainMaskTextureCounter;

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

// FUNCTION: 0x005B1E80
unsigned GraphicsStructures::ObjectNodeTerrainBlueprint::GetNodeSize()
{
    return 1136;
}

// FUNCTION: 0x005B1E90
unsigned char GraphicsStructures::ObjectNodeTerrain::SetFloatParameter(void *name, float value)
{
    if (materialInstance == 0)
        return false;
    materialInstance->SetFloatParameter(name, &value, false);
    return true;
}

// FUNCTION: 0x005B1EC0
unsigned char GraphicsStructures::ObjectNodeTerrain::SetVectorParameter(void *name, void *value)
{
    Graphics::MaterialObjectInstance *inst = materialInstance;
    if (inst == 0)
        return false;
    inst->SetParameter(name, value, 0);
    return true;
}

// FUNCTION: 0x005B1EF0
bool GraphicsStructures::ObjectNodeTerrain::SetVector4ArrayParameter(int name, void *array)
{
    Graphics::MaterialObjectInstance *inst = materialInstance;
    if (inst == 0)
        return false;
    inst->SetVector4ArrayParameter((void *)name, array, false);
    return true;
}

// FUNCTION: 0x005B1F20
bool GraphicsStructures::ObjectNodeTerrain::SetMatrixParameter(void *name, void *matrix)
{
    Graphics::MaterialObjectInstance *inst = this->materialInstance;
    if (inst == 0)
        return false;
    inst->SetMatrixParameter(name, matrix, false);
    return true;
}

// FUNCTION: 0x005B1F50
void GraphicsStructures::ObjectNodeTerrain::GetMemoryFootprint(int *size, int *shared)
{
    int *s = size;
    int *h = shared;
    *s = 0;
    *h = 0;
    *s = *s + 0x470;
    int a, b;
    if (drawBatch != 0)
    {
        drawBatch->GetMemoryFootprint(&a, &b);
        *s = *s + a;
        *h = *h + b;
    }
    ObjectNode::GetMemoryFootprint(&a, &b);
    *s = *s + a;
    *h = *h + b;
}

// FUNCTION: 0x005B1FD0
inline GraphicsStructures::IObjectNodeTerrain::~IObjectNodeTerrain()
{
}

// FUNCTION: 0x005B2010
void GraphicsStructures::ObjectNodeTerrain::Render(void *context)
{
    if (mesh.target == 0)
        return;
    if (!materialInstance->IsValid())
        return;
    materialInstance->Render(GetDrawBatch(), context, (void *)instanceCount);
}

// FUNCTION: 0x005B2050
void *GraphicsStructures::ObjectNodeTerrain::LockVertexBuffer(unsigned int flags)
{
    ObjectNodeTerrain *self = this;
    if (self->mesh.target == 0)
        return 0;
    Graphics::RenderStream *buffer = self->mesh.Get()->deviceBuffer0;
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(buffer, 0, 0, flags);
}

// FUNCTION: 0x005B2090
void *GraphicsStructures::ObjectNodeTerrain::LockIndexBuffer(unsigned int flags)
{
    ObjectNodeTerrain *self = this;
    if (self->mesh.target == 0)
        return 0;
    Graphics::RenderStream *buffer = self->mesh.Get()->deviceBuffer1;
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(buffer, 0, 0, flags);
}

// FUNCTION: 0x005B20D0
void GraphicsStructures::ObjectNodeTerrain::UnlockVertexBuffer()
{
    ObjectNodeTerrain *self = this;
    if (self->mesh.target == 0)
        return;
    Graphics::RenderStream *buffer = self->mesh.Get()->deviceBuffer0;
    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(buffer);
}

// FUNCTION: 0x005B2100
void GraphicsStructures::ObjectNodeTerrain::UnlockIndexBuffer()
{
    ObjectNodeTerrain *self = this;
    if (self->mesh.target == 0)
        return;
    Graphics::RenderStream *buffer = self->mesh.Get()->deviceBuffer1;
    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(buffer);
}

// FUNCTION: 0x005B2130
void GraphicsStructures::ObjectNodeTerrain::SetTransform(void *sphere)
{
    ObjectNodeTerrain *self = this;
    Math::Sphere *bounds = &self->bounds;
    *bounds = *static_cast<Math::Sphere *>(sphere);
    self->flag240 = true;
    Umbra::Object **block = static_cast<Umbra::Object **>(self->umbraBlock);
    if (block != 0)
    {
        Umbra::Object *obj = *block;
        obj->set(7, false);
        Math::Matrix4x4f tmp;
        Math::Matrix4x4f scaled;
        Math::Vector4f sc;
        sc.x = bounds->radius;
        sc.y = bounds->radius;
        sc.z = bounds->radius;
        Math::Matrix4x4f::FromScale(scaled.m, &sc.x);
        tmp.row[0] = scaled.row[0];
        tmp.row[1] = scaled.row[1];
        tmp.row[2] = scaled.row[2];
        tmp.row[3] = scaled.row[3];
        tmp.m30 = bounds->center.x;
        tmp.m31 = bounds->center.y;
        tmp.m32 = bounds->center.z;
        Math::Matrix4x4f copy = tmp;
        obj->setObjectToCellMatrix(copy.m);
    }
}

// FUNCTION: 0x005B2210
void GraphicsStructures::ObjectNodeTerrain::CollectResourceFootprint(void *visitor)
{
    Graphics::MemoryFootprintTally *tally = static_cast<Graphics::MemoryFootprintTally *>(visitor);
    unsigned int saved = tally->flags;
    if (baked != 0)
        tally->flags = saved | 1;
    ObjectNode::CollectResourceFootprint(visitor);
    if (mesh.target != 0)
    {
        mesh.Get()->CollectResourceFootprint(tally);
    }
    tally->flags = saved;
}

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
