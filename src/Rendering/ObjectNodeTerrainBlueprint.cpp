// The original translation unit of the object 0x005B1E80..0x005B2470 (tools/tu_map.py), functions in exe order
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
#include "MaterialObjectRef.h"
#include "ResourceHandle.h"
#include <new>

template <> GraphicsStructures::Mesh *Multithreading::SynchSafePointer<GraphicsStructures::Mesh>::Get();

int g_terrainMaskTextureCounter;

template <> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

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

// FUNCTION: 0x005B1FD0 GraphicsStructures::IObjectNodeTerrain::~IObjectNodeTerrain

// FUNCTION: 0x005B2010
void GraphicsStructures::ObjectNodeTerrain::Render(void *context)
{
    if (mesh.target == 0)
        return;
    if (!reinterpret_cast<MaterialObjectRef *>(materialInstance)->IsValid())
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

namespace GraphicsStructures
{
// FUNCTION: 0x005B2260
bool ObjectNodeCloth::SetTextureParameter(void *name, void *texture)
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

} // namespace GraphicsStructures

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void *Graphics::IRenderableNode::GetBoundingSphere()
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
void Graphics::IRenderableNode::SetUserParameters(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void Graphics::IRenderableNode::RenderPasses(void *, void *, void *)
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
bool Graphics::IRenderableNode::slot0F()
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
bool Graphics::IRenderableNode::RemoveTextureParameter(void *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Graphics::IRenderableNode::SetTintColor(void *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Graphics::IRenderableNode::slot0B(void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::GetTextureDefaultName(void *, void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
unsigned char Graphics::IRenderableNode::SetFloatParameter(void *, float)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetMatrixParameter(void *, void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetTextureParameter(void *, void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetVector4ArrayParameter(int, void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
unsigned char Graphics::IRenderableNode::SetVectorParameter(void *, void *)
{
    return 0;
}

// folded in the exe with Stub::ClearDword_0x0 (0x00451780)
__declspec(noinline) Graphics::IRenderableNode::Head::Head() throw() : unk4(0)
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
