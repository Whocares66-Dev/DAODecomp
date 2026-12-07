// The original translation unit of the object 0x005B1E80..0x005B2F80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/Batch.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MemoryFootprintTally.h"
#include "Graphics/Texture.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/VertexStreamList.h"
#include "TexManager/TextureManager.h"
#include "ResourceHandle.h"
#include <new>


int g_terrainMaskTextureCounter;

namespace GraphicsStructures
{
using namespace Graphics;
unsigned int GetVertexStride(void *declaration);
} // namespace GraphicsStructures

// FUNCTION: 0x005B1E80
unsigned GraphicsStructures::ObjectNodeTerrainBlueprint::GetNodeSize()
{
    return 1136;
}

// FUNCTION: 0x005B1E90
unsigned char GraphicsStructures::ObjectNodeTerrain::SetFloatParameter(ECBase::ECString *name, float value)
{
    if (materialInstance == 0)
        return false;
    materialInstance->SetFloatParameter(name, &value, false);
    return true;
}

// FUNCTION: 0x005B1EC0
unsigned char GraphicsStructures::ObjectNodeTerrain::SetVectorParameter(ECBase::ECString *name, Math::VectorUA4f *value)
{
    Graphics::MaterialObjectInstance *inst = materialInstance;
    if (inst == 0)
        return false;
    inst->SetParameter(*name, *value, false);
    return true;
}

// FUNCTION: 0x005B1EF0
bool GraphicsStructures::ObjectNodeTerrain::SetVector4ArrayParameter(ECBase::ECString *name, ECBase::ECDynArray<Math::VectorUA4f> *array)
{
    Graphics::MaterialObjectInstance *inst = materialInstance;
    if (inst == 0)
        return false;
    inst->SetVector4ArrayParameter(name, array, false);
    return true;
}

// FUNCTION: 0x005B1F20
bool GraphicsStructures::ObjectNodeTerrain::SetMatrixParameter(ECBase::ECString *name, const float *matrix)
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

// FUNCTION: 0x005B1FD0 GraphicsStructures::IObjectNodeTerrain::~IObjectNodeTerrain

// FUNCTION: 0x005B2010
void GraphicsStructures::ObjectNodeTerrain::Render(Renderer::RenderContext *context)
{
    if (mesh.target == 0)
        return;
    if (!materialInstance->IsValid())
        return;
    materialInstance->Render(GetDrawBatch(), context, instanceCount);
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
void GraphicsStructures::ObjectNodeTerrain::CollectResourceFootprint(Graphics::MemoryFootprintTally *visitor)
{
    Graphics::MemoryFootprintTally *tally = visitor;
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

namespace GraphicsStructures
{
// FUNCTION: 0x005B2260
bool ObjectNodeCloth::SetTextureParameter(ECBase::ECString *name, ECBase::ECString *texture)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance == 0)
    {
        return false;
    }
    const ECBase::ECString &resourceName = *texture;
    if (resourceName.empty())
    {
        instance->RemoveTextureParameter(name);
        return true;
    }
    instance->SetTextureParameter(*name, resourceName);
    return true;
}

} // namespace GraphicsStructures

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Math::Sphere *Graphics::IRenderableNode::GetBoundingSphere()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Renderer::LightState *Graphics::IRenderableNode::GetLightState()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Graphics::IBaseObject *Graphics::IRenderableNode::GetOwnerObject()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Graphics::IRenderable *Graphics::IRenderableNode::GetOwnerRenderable()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Graphics::IRenderableNode::GetPrimitiveCount()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Graphics::IRenderableNode::GetVertexCount()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void *Graphics::IRenderableNode::slot20()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::IRenderableNode::GetWorldPosition(float *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::IRenderableNode::SetFlagBit4(unsigned char)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::IRenderableNode::SetUserParameters(UserParamMap *)
{
}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void Graphics::IRenderableNode::RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass, unsigned int index)
{
}

// the exe folds this trivial body with Stub::ReturnMinusOne (0x004E13D0)
int Graphics::IRenderableNode::GetRoomId()
{
    return -1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::IRenderableNode::UpdateBonePalette()
{
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
unsigned char Graphics::IRenderableNode::slot08()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Graphics::IRenderableNode::IsMultiPass()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Graphics::IRenderableNode::slot1E()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
unsigned char Graphics::IRenderableNode::GetWorldBoundingSphere(Math::Sphere *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Graphics::IRenderableNode::RemoveTextureParameter(ECBase::ECString *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Graphics::IRenderableNode::SetTintColor(Math::VectorUA4f *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Graphics::IRenderableNode::slot0B(void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::GetTextureDefaultName(ECBase::ECString *, ECBase::ECString *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
unsigned char Graphics::IRenderableNode::SetFloatParameter(ECBase::ECString *, float)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetMatrixParameter(ECBase::ECString *, const float *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetTextureParameter(ECBase::ECString *, ECBase::ECString *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetVector4ArrayParameter(ECBase::ECString *, ECBase::ECDynArray<Math::VectorUA4f> *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
unsigned char Graphics::IRenderableNode::SetVectorParameter(ECBase::ECString *, Math::VectorUA4f *)
{
    return 0;
}

// folded in the exe with Stub::ClearDword_0x0 (0x00451780)
__declspec(noinline) Graphics::IRenderableNode::Head::Head() throw() : partitionMask(0)
{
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

// FUNCTION: 0x005B2300
GraphicsStructures::ObjectNodeTerrain::~ObjectNodeTerrain()
{
}

// FUNCTION: 0x005B2430
inline void GraphicsStructures::ObjectNodeTerrain::GetWorldPosition(float *out)
{
    GetWorldTranslationXYZ(out);
}

// FUNCTION: 0x005B2450
inline bool GraphicsStructures::ObjectNodeTerrain::slot1E()
{
    return IsWorldPlacementBaked();
}

// FUNCTION: 0x005B2470
Renderer::LightState *GraphicsStructures::ObjectNodeTerrain::GetLightState()
{
    return &lightState;
}

#pragma inline_depth(0)

// FUNCTION: 0x005B24A0
bool GraphicsStructures::ObjectNodeTerrain::CreateMaskTextures(int width, int height, const ECBase::ECString *nameV,
                                                               const ECBase::ECString *nameA,
                                                               const ECBase::ECString *nameA2)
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
        terrain->maskNameV = *nameV;
        terrain->maskNameA = *nameA;
        terrain->maskNameA2 = *nameA2;
        return true;
    }
    return false;
}

#pragma inline_depth()

// FUNCTION: 0x005B2690
void GraphicsStructures::ObjectNodeTerrain::SetMaskTexture(const ECBase::ECString *name,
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
    ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams, unsigned count, GraphicsStructures::VertexElement *declaration,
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
    VertexElement *elements = static_cast<VertexElement *>(declaration);
    unsigned stride = GetVertexStride(elements);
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
        CreateTerrainBatch(driver, terrainMesh, streams, indexCount, elements, vertexCount, this->drawBatch);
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
    node->materialInstance = manager->CreateInstance(&name1);
    if (node->materialInstance == 0)
    {
        node->materialInstance = manager->CreateInstance(Graphics::MaterialObjectManager::GetDefaultMaterialName());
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

Graphics::MaterialObjectInstance *GraphicsStructures::ObjectNodeTerrain::GetMaterialInstance()
{
    return materialInstance;
}

int GraphicsStructures::ObjectNodeTerrain::GetRoomId()
{
    return GetAssignedRoomId();
}

bool GraphicsStructures::ObjectNodeTerrain::RemoveTextureParameter(ECBase::ECString *name)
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

ECBase::ECString *GraphicsStructures::ObjectNodeTerrain::GetName()
{
    return ObjectNode::GetName();
}

bool GraphicsStructures::ObjectNodeTerrain::SetTextureParameter(ECBase::ECString *name, ECBase::ECString *texture)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance == 0)
    {
        return false;
    }
    const ECBase::ECString &resourceName = *texture;
    if (resourceName.empty())
    {
        instance->RemoveTextureParameter(name);
        return true;
    }
    instance->SetTextureParameter(*name, resourceName);
    return true;
}

// folded in the exe with Stub::GetAddress_0x90 (0x00537D70)
Math::Sphere *ObjectNodeTerrain::GetBoundingSphere()
{
    return &bounds;
}

} // namespace GraphicsStructures
