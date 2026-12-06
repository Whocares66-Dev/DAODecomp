// The original translation unit of the object 0x005B2470..0x005B2F80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x005B2470..0x005B2F80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include <new>
#include "TexManager/TextureManager.h"
#include "Graphics/GraphicsDriver.h"

extern int g_terrainMaskTextureCounter;

#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MemoryFootprintTally.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "Graphics/Texture.h"
#include "Multithreading/SynchSafePointer.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x005B2470
Renderer::LightState *GraphicsStructures::ObjectNodeTerrain::GetLightState()
{
    return &lightState;
}

#pragma inline_depth(0)

// FUNCTION: 0x005B24A0
bool GraphicsStructures::ObjectNodeTerrain::CreateMaskTextures(int width, int height, void *nameV, void *nameA,
                                                               void *nameA2)
{
    ObjectNodeTerrain *terrain = this;
    if (terrain->materialInstance != 0)
    {
        terrain->maskWidth = width;
        terrain->maskHeight = height;
        ECBase::ECString text;
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d V", g_terrainMaskTextureCounter);
        Multithreading::SynchSafePointer<Graphics::Texture> hV =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, 3);
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d A", g_terrainMaskTextureCounter++);
        Multithreading::SynchSafePointer<Graphics::Texture> hA =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, 3);
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d A2", g_terrainMaskTextureCounter++);
        Multithreading::SynchSafePointer<Graphics::Texture> hA2 =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, 3);
        terrain->materialInstance->SetTextureParameterFromHandle(nameV, &hV);
        terrain->materialInstance->SetTextureParameterFromHandle(nameA, &hA);
        terrain->materialInstance->SetTextureParameterFromHandle(nameA2, &hA2);
        terrain->maskNameV = *(const ECBase::ECString *)nameV;
        terrain->maskNameA = *(const ECBase::ECString *)nameA;
        terrain->maskNameA2 = *(const ECBase::ECString *)nameA2;
        return true;
    }
    return false;
}

#pragma inline_depth()

// FUNCTION: 0x005B2690
void GraphicsStructures::ObjectNodeTerrain::SetMaskTexture(void *name,
                                                           Multithreading::SynchSafePointer<Graphics::Texture> texture)
{
    if (texture.target != 0)
        this->materialInstance->SetTextureParameterFromHandle(name, &texture);
}

// FUNCTION: 0x005B2720
GraphicsStructures::ObjectNodeTerrain::ObjectNodeTerrain(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint), mesh(0)
{
    maskWidth = 0;
    maskHeight = 0;
    flag240 = 0;
}

namespace GraphicsStructures
{
unsigned int GetVertexStride(VertexElement *declaration);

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

// FUNCTION: 0x005B2860
inline bool GraphicsStructures::ObjectNodeTerrain::CreateMesh(void *vertices, unsigned vertexCount, void *indices,
                                                              unsigned indexCount, void *declaration, int indexSize,
                                                              int)
{
    Graphics::GraphicsDriver *__restrict driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (!vertices || !indices || !declaration || !driver)
        return false;

    Multithreading::SynchSafePointer<Mesh> &terrainMesh = mesh;
    if (terrainMesh.IsValid())
        terrainMesh.MakeWeak();
    unsigned stride = GetVertexStride(static_cast<VertexElement *>(declaration));
    bool wide = vertexCount >= 0x10000;
    if (!wide && indexSize == 4)
        wide = true;
    unsigned indexStride = wide ? 4 : 2;
    unsigned triangles = vertexCount / 3;
    terrainMesh = new Mesh(reinterpret_cast<int>(driver));
    unsigned format = wide ? 1 : 0;
    volatile unsigned chunkFormat = format;
    terrainMesh.Get()->indexFormat = format;
    terrainMesh.Get()->version = 1;
    terrainMesh.Get()->ownsDeviceBuffers = reinterpret_cast<int>(driver);
    terrainMesh.Get()->name.Assign(L"TerrainTile");

    Graphics::VertexRenderStream *vb = driver->CreateVertexStream(vertices, stride * vertexCount, 3, 1, false, false);
    terrainMesh.Get()->deviceBuffer0 = vb;
    Graphics::IndexRenderStream *ib =
        driver->CreateIndexStream(indices, indexStride * indexCount, 2, terrainMesh.Get()->indexFormat);
    terrainMesh.Get()->deviceBuffer1 = ib;

    vertices = new MeshChunk;
    MeshChunk *chunk = static_cast<MeshChunk *>(vertices);
    chunk->name = terrainMesh.Get()->name;
    unsigned bytesPerVertex = static_cast<volatile unsigned &>(stride);
    unsigned triangleCount = static_cast<volatile unsigned &>(triangles);
    unsigned indexFormat = chunkFormat;
    volatile MeshChunk *fields = chunk;
    fields->vertexSize = bytesPerVertex;
    fields->storedVertexCount = triangleCount;
    fields->indexCount = indexCount;
    fields->primitiveType = 0;
    fields->indexFormat = indexFormat;
    fields->baseVertex = 0;
    fields->vertexByteOffset = 0;
    fields->startIndex = 0;
    fields->vertexCount = vertexCount;
    ECBase::ECDynArray<MeshChunk *> &chunks = terrainMesh.Get()->chunks;
    chunks.push_back(reinterpret_cast<MeshChunk *const &>(vertices));

    Renderer::VertexStreamEntry stream;
    stream.stream = terrainMesh.Get()->deviceBuffer0;
    stream.offset = 0;
    stream.byteOffset = 0;
    stream.stride = stride;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(stream);
    this->drawBatch =
        CreateTerrainBatch(driver, terrainMesh, streams, indexCount, declaration, vertexCount, this->drawBatch);
    return true;
}

// FUNCTION: 0x005B2B30
GraphicsStructures::ObjectNodeTerrain *GraphicsStructures::ObjectNodeTerrain::Create(void *memory, Object *owner,
                                                                                     ObjectNodeBlueprint *blueprint)
{
    return new (memory) ObjectNodeTerrain(owner, blueprint);
}

// FUNCTION: 0x005B2B90
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeTerrainBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint, int *readerWord)
{
    ObjectNodeTerrain *node = ObjectNodeTerrain::Create(*cursor, owner, this);
    *cursor += sizeof(ObjectNodeTerrain);
    InitNode(owner, auxiliary, node, readerWord);

    Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0)
        delete node->materialInstance;
    node->materialInstance = static_cast<Graphics::MaterialObjectInstance *>(manager->CreateInstance(&name1));
    if (node->materialInstance == 0)
    {
        node->materialInstance = static_cast<Graphics::MaterialObjectInstance *>(
            manager->CreateInstance(Graphics::MaterialObjectManager::GetDefaultMaterialName()));
    }

    const unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, readerWord);
        if (child != 0)
            node->AddChild(child);
    }
    owner->AddRenderableNode(&static_cast<Graphics::IRenderableNode &>(*node));
    return node;
}

// FUNCTION: 0x005B2CC0
inline bool GraphicsStructures::ObjectNodeTerrain::LockMaskTextures(int *width, int *height, int *pitch, void **bitsV,
                                                                    void **bitsA, void **bitsA2)
{
    Multithreading::SynchSafePointer<Graphics::Texture> s1(
        *static_cast<const Multithreading::SynchSafePointer<Graphics::Texture> *>(
            materialInstance->GetTextureParameter(&maskNameV)));
    Multithreading::SynchSafePointer<Graphics::Texture> s2(
        *static_cast<const Multithreading::SynchSafePointer<Graphics::Texture> *>(
            materialInstance->GetTextureParameter(&maskNameA)));
    Multithreading::SynchSafePointer<Graphics::Texture> s3(
        *static_cast<const Multithreading::SynchSafePointer<Graphics::Texture> *>(
            materialInstance->GetTextureParameter(&maskNameA2)));
    if (s1.target != 0 && s2.target != 0 && s3.target != 0)
    {
        s1.Get()->Lock(width, height, pitch, bitsV);
        s2.Get()->Lock(width, height, pitch, bitsA);
        s3.Get()->Lock(width, height, pitch, bitsA2);
        return true;
    }
    return false;
}

// FUNCTION: 0x005B2E40
inline bool GraphicsStructures::ObjectNodeTerrain::UnlockMaskTextures()
{
    Multithreading::SynchSafePointer<Graphics::Texture> p1(
        *static_cast<const Multithreading::SynchSafePointer<Graphics::Texture> *>(
            materialInstance->GetTextureParameter(&maskNameV)));
    Multithreading::SynchSafePointer<Graphics::Texture> p2(
        *static_cast<const Multithreading::SynchSafePointer<Graphics::Texture> *>(
            materialInstance->GetTextureParameter(&maskNameA)));
    Multithreading::SynchSafePointer<Graphics::Texture> p3(
        *static_cast<const Multithreading::SynchSafePointer<Graphics::Texture> *>(
            materialInstance->GetTextureParameter(&maskNameA2)));
    if (p1.target != 0 && p2.target != 0 && p3.target != 0)
    {
        Graphics::Texture *t;
        t = p1.Get();
        t->Unlock();
        t = p2.Get();
        t->Unlock();
        t = p3.Get();
        t->Unlock();
        return true;
    }
    return false;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
Graphics::IBaseObject *GraphicsStructures::ObjectNodeTerrain::GetOwnerObject()
{
    return owner;
}

float *GraphicsStructures::ObjectNodeTerrain::GetWorldMatrix()
{
    return reinterpret_cast<float *>(&worldMatrix);
}

void *GraphicsStructures::ObjectNodeTerrain::GetMaterialInstance()
{
    return materialInstance;
}

int GraphicsStructures::ObjectNodeTerrain::GetRoomId()
{
    return GetAssignedRoomId();
}

bool GraphicsStructures::ObjectNodeTerrain::RemoveTextureParameter(void *name)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(name);
    }
    return true;
}

float *GraphicsStructures::ObjectNodeTerrain::GetModelWorldMatrix()
{
    return reinterpret_cast<float *>(&objectWorldMatrix);
}

void *GraphicsStructures::ObjectNodeTerrain::GetName()
{
    return ObjectNode::GetName();
}

bool GraphicsStructures::ObjectNodeTerrain::SetTextureParameter(void *name, void *texture)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance == 0)
    {
        return false;
    }
    const ECBase::ECString &resourceName = *static_cast<const ECBase::ECString *>(texture);
    if (resourceName.empty())
    {
        instance->RemoveTextureParameter(name);
        return true;
    }
    instance->SetTextureParameter(*static_cast<const ECBase::ECString *>(name), resourceName);
    return true;
}

// folded in the exe with Stub::GetAddress_0x90 (0x00537D70)
void *ObjectNodeTerrain::GetBoundingSphere()
{
    return &bounds;
}

} // namespace GraphicsStructures
