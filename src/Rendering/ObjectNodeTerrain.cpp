// The original translation unit of the object 0x005B1E80..0x005B2F80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/Format.h"
#include "Graphics/PrimitiveType.h"
#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/ResourceUsage.h"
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
#include "Graphics/VertexRenderStream.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Umbra/Matrix4x4.h"
#include "Renderer/VertexStreamList.h"
#include "TexManager/TextureManager.h"
#include <new>

// FrameBufferEffects.cpp instantiates the stream-list append (0x0087EBD0).
extern template void std::vector<Renderer::VertexStreamEntry>::push_back(const Renderer::VertexStreamEntry &);

int g_terrainMaskTextureCounter;

namespace GraphicsStructures
{
using namespace Graphics;
} // namespace GraphicsStructures

// FUNCTION: 0x005B1E80
unsigned GraphicsStructures::ObjectNodeTerrainBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodeTerrain);
}

// FUNCTION: 0x005B1E90
unsigned char GraphicsStructures::ObjectNodeTerrain::SetFloatParameter(ECBase::ECString *name, float value)
{
    if (materialInstance == 0)
        return false;
    materialInstance->SetFloatParameter(*name, &value, false);
    return true;
}

// FUNCTION: 0x005B1EC0
unsigned char GraphicsStructures::ObjectNodeTerrain::SetVectorParameter(ECBase::ECString *name, Math::VectorUA4f *value)
{
    if (materialInstance == 0)
        return false;
    materialInstance->SetParameter(*name, *value, false);
    return true;
}

// FUNCTION: 0x005B1EF0
bool GraphicsStructures::ObjectNodeTerrain::SetVector4ArrayParameter(ECBase::ECString *name,
                                                                     ECBase::ECDynArray<Math::VectorUA4f> *array)
{
    if (materialInstance == 0)
        return false;
    materialInstance->SetVector4ArrayParameter(*name, array, false);
    return true;
}

// FUNCTION: 0x005B1F20
bool GraphicsStructures::ObjectNodeTerrain::SetMatrixParameter(ECBase::ECString *name, const float *matrix)
{
    if (materialInstance == 0)
        return false;
    materialInstance->SetMatrixParameter(*name, matrix, false);
    return true;
}

// FUNCTION: 0x005B1F50
void GraphicsStructures::ObjectNodeTerrain::GetMemoryFootprint(int *size, int *shared)
{
    *size = 0;
    *shared = 0;
    *size += sizeof(*this);
    int ownBytes, sharedBytes;
    if (drawBatch != 0)
    {
        drawBatch->GetMemoryFootprint(&ownBytes, &sharedBytes);
        *size += ownBytes;
        *shared += sharedBytes;
    }
    ObjectNode::GetMemoryFootprint(&ownBytes, &sharedBytes);
    *size += ownBytes;
    *shared += sharedBytes;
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
    if (mesh.target == 0)
        return 0;
    Graphics::RenderStream *buffer = mesh.Get()->deviceBuffer0;
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(buffer, 0, 0, flags);
}

// FUNCTION: 0x005B2090
void *GraphicsStructures::ObjectNodeTerrain::LockIndexBuffer(unsigned int flags)
{
    if (mesh.target == 0)
        return 0;
    Graphics::RenderStream *buffer = mesh.Get()->deviceBuffer1;
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(buffer, 0, 0, flags);
}

// FUNCTION: 0x005B20D0
void GraphicsStructures::ObjectNodeTerrain::UnlockVertexBuffer()
{
    if (mesh.target == 0)
        return;
    Graphics::RenderStream *buffer = mesh.Get()->deviceBuffer0;
    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(buffer);
}

// FUNCTION: 0x005B2100
void GraphicsStructures::ObjectNodeTerrain::UnlockIndexBuffer()
{
    if (mesh.target == 0)
        return;
    Graphics::RenderStream *buffer = mesh.Get()->deviceBuffer1;
    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(buffer);
}

// FUNCTION: 0x005B2130
void GraphicsStructures::ObjectNodeTerrain::SetTransform(Math::Sphere *sphere)
{
    Math::Sphere &worldBounds = bounds;
    worldBounds = *sphere;
    transformSet = true;
    Renderer::UmbraBinding *block = umbraBlock;
    if (block != 0)
    {
        Umbra::Object *umbraObject = block->object;
        umbraObject->set(Umbra::Object::Unbounded, false);
        Math::Matrix4x4f transform;
        Math::Matrix4x4f scaled;
        Math::Vector4f scale;
        scale.x = worldBounds.radius;
        scale.y = worldBounds.radius;
        scale.z = worldBounds.radius;
        Math::Matrix4x4f::FromScale(&scaled, &scale.x);
        transform.row[0] = scaled.row[0];
        transform.row[1] = scaled.row[1];
        transform.row[2] = scaled.row[2];
        transform.row[3] = scaled.row[3];
        transform.m30 = worldBounds.center.x;
        transform.m31 = worldBounds.center.y;
        transform.m32 = worldBounds.center.z;
        Umbra::Matrix4x4 copy = Renderer::ToUmbraMatrix(transform);
        umbraObject->setObjectToCellMatrix(copy);
    }
}

// FUNCTION: 0x005B2210
void GraphicsStructures::ObjectNodeTerrain::CollectResourceFootprint(Graphics::MemoryFootprintTally *visitor)
{
    unsigned int saved = visitor->flags;
    if (baked != 0)
        visitor->flags = saved | 1;
    ObjectNode::CollectResourceFootprint(visitor);
    if (mesh.target != 0)
    {
        mesh.Get()->CollectResourceFootprint(visitor);
    }
    visitor->flags = saved;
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
Renderer::LightStateOwner *Graphics::IRenderableNode::GetLightState()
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
void Graphics::IRenderableNode::RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass,
                                             unsigned int index)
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
unsigned char Graphics::IRenderableNode::GetCastRuntimeShadow()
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

// FUNCTION: 0x005B22A0
void GraphicsStructures::ObjectNodeTerrainBlueprint::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += sizeof(*this);
    *size += name0.size() * sizeof(wchar_t);
    *size += name1.size() * sizeof(wchar_t);
    *size += name2.size() * sizeof(wchar_t);
    int baseSize;
    int baseExtra;
    ObjectNodeBlueprint::GetMemoryFootprint(&baseSize, &baseExtra);
    *size += baseSize;
    *extra += baseExtra;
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
Renderer::LightStateOwner *GraphicsStructures::ObjectNodeTerrain::GetLightState()
{
    return &lightState;
}

// FUNCTION: 0x005B24A0
bool GraphicsStructures::ObjectNodeTerrain::CreateMaskTextures(int width, int height, const ECBase::ECString *nameV,
                                                               const ECBase::ECString *nameA,
                                                               const ECBase::ECString *nameA2)
{
    if (materialInstance != 0)
    {
        maskWidth = width;
        maskHeight = height;
        ECBase::ECString text;
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d V", g_terrainMaskTextureCounter);
        Multithreading::SynchSafePointer<Graphics::Texture> maskV =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, Graphics::FormatA8R8G8B8);
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d A", g_terrainMaskTextureCounter++);
        Multithreading::SynchSafePointer<Graphics::Texture> maskA =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, Graphics::FormatA8R8G8B8);
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d A2", g_terrainMaskTextureCounter++);
        Multithreading::SynchSafePointer<Graphics::Texture> maskA2 =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, Graphics::FormatA8R8G8B8);
        materialInstance->SetTextureParameterFromHandle(nameV, &maskV);
        materialInstance->SetTextureParameterFromHandle(nameA, &maskA);
        materialInstance->SetTextureParameterFromHandle(nameA2, &maskA2);
        maskNameV = *nameV;
        maskNameA = *nameA;
        maskNameA2 = *nameA2;
        return true;
    }
    return false;
}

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
    transformSet = 0;
}

// FUNCTION: 0x005B2860
inline bool GraphicsStructures::ObjectNodeTerrain::CreateMesh(void *vertices, unsigned vertexCount, void *indices,
                                                              unsigned indexCount, VertexElement *declaration,
                                                              int indexSize, int)
{
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (!vertices || !indices || !declaration || !driver)
        return false;

    if (mesh.IsValid())
        mesh.MakeWeak();
    unsigned stride = GetVertexStride(declaration);
    bool wide = vertexCount >= 0x10000;
    if (!wide && indexSize == 4)
        wide = true;
    unsigned indexStride = wide ? 4 : 2;
    unsigned triangles = vertexCount / 3;
    mesh = new Mesh(driver);
    unsigned format = wide ? 1 : 0;
    mesh.Get()->indexFormat = format;
    mesh.Get()->version = 1;
    mesh.Get()->driver = driver;
    mesh.Get()->name.Assign(L"TerrainTile");

    Graphics::VertexRenderStream *vertexStream = driver->CreateVertexStream(
        vertices, stride * vertexCount, Graphics::UsageDynamic | Graphics::UsageWriteOnly, 1, false, false);
    mesh.Get()->deviceBuffer0 = vertexStream;
    Graphics::IndexRenderStream *indexStream =
        driver->CreateIndexStream(indices, indexStride * indexCount, Graphics::UsageWriteOnly, mesh.Get()->indexFormat);
    mesh.Get()->deviceBuffer1 = indexStream;

    MeshChunk *chunk = new MeshChunk;
    chunk->name = mesh.Get()->name;
    chunk->vertexSize = stride;
    chunk->storedVertexCount = triangles;
    chunk->indexCount = indexCount;
    chunk->primitiveType = Graphics::PrimitiveTriangleList;
    chunk->indexFormat = format;
    chunk->baseVertex = 0;
    chunk->vertexByteOffset = 0;
    chunk->startIndex = 0;
    chunk->vertexCount = vertexCount;
    ECBase::ECDynArray<MeshChunk *> &chunks = mesh.Get()->chunks;
    chunks.push_back(chunk);

    Renderer::VertexStreamEntry stream;
    stream.stream = mesh.Get()->deviceBuffer0;
    stream.number = 0;
    stream.byteOffset = 0;
    stream.stride = stride;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(stream);
    if (drawBatch)
        driver->DestroyBatch(drawBatch);
    drawBatch = driver->CreateIndexedBatch(mesh.Get()->deviceBuffer1, &streams, indexCount,
                                           Graphics::PrimitiveTriangleList, 0, 0, 0, declaration, vertexCount, 0, true);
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
    char **cursor, unsigned int *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *driver)
{
    ObjectNodeTerrain *node = ObjectNodeTerrain::Create(*cursor, owner, this);
    *cursor += sizeof(ObjectNodeTerrain);
    InitNode(owner, auxiliary, node, driver);

    Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0)
        delete node->materialInstance;
    node->materialInstance = manager->CreateInstance(name1);
    if (node->materialInstance == 0)
    {
        node->materialInstance = manager->CreateInstance(Graphics::MaterialObjectManager::GetDefaultMaterialName());
    }

    const unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, driver);
        if (child != 0)
            node->AddChild(child);
    }
    owner->AddRenderableNode(node);
    return node;
}

// FUNCTION: 0x005B2CC0
inline bool GraphicsStructures::ObjectNodeTerrain::LockMaskTextures(int *width, int *height, int *pitch, void **bitsV,
                                                                    void **bitsA, void **bitsA2)
{
    Multithreading::SynchSafePointer<Graphics::Texture> maskV(*materialInstance->GetTextureParameter(&maskNameV));
    Multithreading::SynchSafePointer<Graphics::Texture> maskA(*materialInstance->GetTextureParameter(&maskNameA));
    Multithreading::SynchSafePointer<Graphics::Texture> maskA2(*materialInstance->GetTextureParameter(&maskNameA2));
    if (maskV.target != 0 && maskA.target != 0 && maskA2.target != 0)
    {
        maskV.Get()->Lock(width, height, pitch, bitsV);
        maskA.Get()->Lock(width, height, pitch, bitsA);
        maskA2.Get()->Lock(width, height, pitch, bitsA2);
        return true;
    }
    return false;
}

// FUNCTION: 0x005B2E40
inline bool GraphicsStructures::ObjectNodeTerrain::UnlockMaskTextures()
{
    Multithreading::SynchSafePointer<Graphics::Texture> maskV(*materialInstance->GetTextureParameter(&maskNameV));
    Multithreading::SynchSafePointer<Graphics::Texture> maskA(*materialInstance->GetTextureParameter(&maskNameA));
    Multithreading::SynchSafePointer<Graphics::Texture> maskA2(*materialInstance->GetTextureParameter(&maskNameA2));
    if (maskV.target != 0 && maskA.target != 0 && maskA2.target != 0)
    {
        maskV.Get()->Unlock();
        maskA.Get()->Unlock();
        maskA2.Get()->Unlock();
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

Math::Matrix4x4f *GraphicsStructures::ObjectNodeTerrain::GetWorldMatrix()
{
    return &worldMatrix;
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

Math::Matrix4x4f *GraphicsStructures::ObjectNodeTerrain::GetModelWorldMatrix()
{
    return &objectWorldMatrix;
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
