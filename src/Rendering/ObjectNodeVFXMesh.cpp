// The original translation unit of the object 0x00559D60..0x0055BFA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/ObjectNodeBone.h"
#include "Math/Float4.h"
#include "GraphicsStructures/MeshChunk.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialArtTexture.h"
#include "GraphicsStructures/ObjectNodeVFXMesh.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/MeshBuilderGFF.h"
#include "GraphicsStructures/MeshBuilderXML2.h"
#include "ECMemory/ECMemory.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <string.h>
#include <d3d9.h>

extern Eclipse::IGraphicsInternal *g_graphics;
extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{
using namespace Graphics;

extern unsigned short s_frameStamp;                            // 0x00BF8510
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0
} // namespace GraphicsStructures

// FUNCTION: 0x00559D60
void GraphicsStructures::ObjectNodeMesh::OverrideTextures(const wchar_t *name)
{
    materialInstance->ApplyLightmapTexture(name);
}

static inline float GetRadius(const Math::Sphere &sphere)
{
    return sphere.radius;
}

// FUNCTION: 0x00559D70
void GraphicsStructures::ObjectNodeMesh::SetLightmapOffsetAndScale(const Math::VectorUA4f *offsetScale)
{
    materialInstance->SetLightmapOffsetAndScale(offsetScale);
}

// FUNCTION: 0x00559D80
void GraphicsStructures::ObjectNodeMesh::Render(Renderer::RenderContext *context)
{
    if (static_cast<unsigned int>(instanceCount) > 0 && owner != 0)
    {
        context->drawnObject = this;
        UpdateBonePalette();
        materialInstance->Render(GetDrawBatch(), context, instanceCount);
    }
}

// FUNCTION: 0x00559DD0
void GraphicsStructures::ObjectNodeMesh::RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass,
                                                      unsigned int index)
{
    if (static_cast<unsigned int>(instanceCount) > 0)
    {
        context->drawnObject = this;
        materialInstance->RenderPasses(GetDrawBatch(), context, instanceCount, pass, index);
    }
}

// FUNCTION: 0x00559E10
bool GraphicsStructures::ObjectNodeMesh::SetColor(Math::VectorUA4f *value)
{
    Graphics::MaterialObjectInstance *m = GetMaterialInstance();
    if (m != 0)
    {
        m->SetParameter(L"color", *value, false);
    }
    return true;
}

// FUNCTION: 0x00559EA0
Math::Sphere *GraphicsStructures::ObjectNodeMesh::GetBoundingSphere()
{
    return boundSphere;
}

// FUNCTION: 0x00559EB0
void GraphicsStructures::ObjectNodeMesh::GetMemoryFootprint(int *a, int *b)
{
    int baseA;
    int baseB;
    *a = 0;
    *b = 0;
    *a += sizeof(ObjectNodeMesh);
    ObjectNode::GetMemoryFootprint(&baseA, &baseB);
    *a += baseA;
    *b += baseB;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00559EF0
unsigned char ObjectNodeMesh::SetVectorParameter(ECBase::ECString *name, Math::VectorUA4f *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetParameter(*name, *value, false);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00559F20
bool ObjectNodeMesh::SetVector4ArrayParameter(ECBase::ECString *name, ECBase::ECDynArray<Math::VectorUA4f> *array)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetVector4ArrayParameter(name, array, false);
        return true;
    }
    return false;
}

// FUNCTION: 0x00559F50
unsigned char ObjectNodeMesh::SetFloatParameter(ECBase::ECString *name, float value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetFloatParameter(name, &value, false);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00559F80
bool ObjectNodeMesh::SetTextureParameter(ECBase::ECString *name, ECBase::ECString *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetTextureParameter(*name, *value);
        return true;
    }
    return false;
}

// FUNCTION: 0x00559FA0
int ObjectNodeMesh::GetPrimitiveCount()
{
    Batch *batch = GetDrawBatch();
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetPrimitiveCount();
    }
    return count;
}

// FUNCTION: 0x00559FC0
void *ObjectNodeVFXMesh::GetExportValue(int type, unsigned char *found)
{
    if (found != 0)
    {
        *found = 0;
    }
    if (type == 0x24)
    {
        return &vfxColor;
    }
    return ObjectNode::GetExportValue(type, found);
}

} // namespace GraphicsStructures
// FUNCTION: 0x00559FF0 Math::Sphere::Sphere

// FUNCTION: 0x0055A020 GraphicsStructures::IObjectNodeMesh::~IObjectNodeMesh

// FUNCTION: 0x0055A050
void GraphicsStructures::ObjectNodeMesh::CreateMaterialInstance(const ECBase::ECString *materialName)
{
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (materialInstance != 0)
    {
        delete materialInstance;
    }
    Graphics::MaterialObjectInstance *inst = mgr->CreateInstance(materialName);
    materialInstance = inst;
    if (inst != 0)
    {
        static unsigned long long s_terrainCategory = Graphics::ParseMaterialCategory(L"terrain");
        static unsigned long long s_waterCategory = Graphics::ParseMaterialCategory(L"water");
        static unsigned long long s_vistaCategory = Graphics::ParseMaterialCategory(L"vista");
        static unsigned long long s_characterCategory = Graphics::ParseMaterialCategories(L"character");
        static unsigned long long s_propCategory = Graphics::ParseMaterialCategories(L"prop");

        if ((materialInstance->GetCategories() & s_terrainCategory) != 0)
        {
            owner->SetFlagBits(0x400);
        }
        if ((materialInstance->GetCategories() & s_waterCategory) != 0)
        {
            owner->SetFlagBits(0x40000);
        }
        if ((materialInstance->GetCategories() & s_vistaCategory) != 0)
        {
            owner->SetFlagBits(0x800);
        }
        if ((materialInstance->GetCategories() & s_characterCategory) != 0)
        {
            owner->SetFlagBits(0x100);
            SetRenderFlag(0x4000, true);
        }
        if ((materialInstance->GetCategories() & s_propCategory) != 0)
        {
            owner->SetFlagBits(0x10000);
        }
        Graphics::MaterialSemantic *found = GetMaterialInstance()->FindSemantic(L"PSSM");
        if (found != 0)
        {
            SetRenderFlag(0x20000, false);
        }
    }
}

// FUNCTION: 0x0055A360
ECBase::ECString *GraphicsStructures::ObjectNodeMesh::GetMeshName()
{
    return &static_cast<ObjectNodeMeshBlueprint *>(blueprint)->meshName;
}

// FUNCTION: 0x0055A370
unsigned char GraphicsStructures::ObjectNodeMesh::GetMeshChunkFlag_0x1D0()
{
    MeshChunk *p = static_cast<ObjectNodeMeshBlueprint *>(blueprint)->boundingShape;
    if (p == 0)
        return 0;
    return p->hasBounds;
}

// FUNCTION: 0x0055A390
void GraphicsStructures::ObjectNodeMesh::GetBounds(Math::Sphere *sphere, Math::AABB *aabb)
{
    MeshChunk *c = static_cast<ObjectNodeMeshBlueprint *>(blueprint)->boundingShape;
    if (c != 0)
    {
        c->GetBounds(sphere, aabb);
    }
}

// FUNCTION: 0x0055A3B0
void GraphicsStructures::ObjectNodeMesh::UnlockVertexBuffer()
{
    unsigned index = static_cast<ObjectNodeMeshBlueprint *>(blueprint)->meshIndex;
    Graphics::RenderStream *buf = owner->slot43()->Get()->GetMesh(index)->Get()->deviceBuffer0;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
    dev->UnlockBuffer(buf);
}

// FUNCTION: 0x0055A400
void GraphicsStructures::ObjectNodeMesh::UnlockIndexBuffer()
{
    unsigned index = static_cast<ObjectNodeMeshBlueprint *>(blueprint)->meshIndex;
    Graphics::RenderStream *v = owner->slot43()->Get()->GetMesh(index)->Get()->deviceBuffer1;
    D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
    m->GetCurrentDriver()->UnlockBuffer(v);
}

// FUNCTION: 0x0055A450
void GraphicsStructures::ObjectNodeMesh::UpdateWorldTransform(Math::Matrix4x4f *a, Math::Matrix4x4f *b,
                                                              Math::Matrix4x4f *c)
{
    ObjectNode::UpdateWorldTransform(a, b, c);
    if (baked)
        return;
    Math::Sphere sphere;
    Math::AABB box;
    Math::Point4f result;
    GetBounds(&sphere, &box);
    const Math::Matrix4x4f &matrix = *static_cast<Graphics::IRenderableNode *>(this)->GetWorldMatrix();
    Math::Vector4f input(sphere.center.x, sphere.center.y, sphere.center.z, 1.0f);
    Math::Vector4f output;
    Math::Vector4f *p = Math::Matrix4x4f::MultiplyVector4(&output, matrix, input);
    result.Math::Vector4f::operator=(*p);
    Math::Vector4f center = FromHomogeneous(result);
    Math::Sphere *oldSphere = boundSphere;
    if (oldSphere)
    {
        const float radius = sphere.radius;
        oldSphere->Set(&center.v, &radius);
    }
    else
    {
        boundSphere = new Math::Sphere(center, GetRadius(sphere));
    }
    Umbra::Object *obj;
    if (umbraBlock && GetMeshChunkFlag_0x1D0() && (obj = umbraBlock->object))
    {
        Math::Matrix4x4f m;
        Math::Matrix4x4f transposed;
        m = *static_cast<Graphics::IRenderableNode *>(this)->GetWorldMatrix();
        Math::Matrix4x4f values = *m.Transpose(&transposed);
        obj->setObjectToCellMatrix(values.m);
    }
}

// FUNCTION: 0x0055A6D0
unsigned char GraphicsStructures::ObjectNodeMesh::GetWorldBoundingSphere(Math::Sphere *sphere)
{
    if (boundSphere)
    {
        *sphere = *boundSphere;
    }
    else
    {
        Math::AABB aabb;
        GetBounds(sphere, &aabb);
        sphere->TransformPositionInPlace(*GetWorldMatrix());
    }
    return 1;
}

// FUNCTION: 0x0055A7C0
GraphicsStructures::VertexElement *GraphicsStructures::ObjectNodeMesh::MergeVertexDeclarations(
    GraphicsStructures::VertexElement *declA, GraphicsStructures::VertexElement *declB)
{
    int countA = GraphicsStructures::CountVertexElements(declA);
    int countB = GraphicsStructures::CountVertexElements(declB);
    int total = countA + countB - 1;
    int usageIndex = 0;
    GraphicsStructures::VertexElement *out = new GraphicsStructures::VertexElement[total];
    int limitA = countA - 1;
    if (limitA > 0)
    {
        GraphicsStructures::VertexElement *dst = out;
        for (int i = 0; i < limitA; ++i)
        {
            *dst = *declA;
            if (dst->usage == D3DDECLUSAGE_TEXCOORD)
            {
                dst->usageIndex = usageIndex++;
            }
            ++declA;
            ++dst;
        }
    }
    if (limitA < total - 1)
    {
        GraphicsStructures::VertexElement *dst = out + limitA;
        for (int i = limitA; i < total - 1; ++i)
        {
            *dst = *declB;
            if (dst->usage == D3DDECLUSAGE_TEXCOORD)
            {
                dst->usageIndex = usageIndex++;
            }
            ++declB;
            dst->stream = 1;
            ++dst;
        }
    }
    out[total - 1].stream = -1;
    return out;
}

// FUNCTION: 0x0055A900
void GraphicsStructures::ObjectNodeMesh::CollectResourceFootprint(Graphics::MemoryFootprintTally *visitor)
{
    unsigned saved = visitor->flags;
    if (baked != 0)
    {
        visitor->flags = saved | 1;
    }
    ObjectNode::CollectResourceFootprint(visitor);
    if (sp1C0.target != 0)
    {
        sp1C0.Get()->CollectResourceFootprint(visitor);
    }
    if (ptr1B8 != 0)
    {
        ptr1B8->CollectResourceFootprint(visitor);
    }
    visitor->flags = saved;
}

// FUNCTION: 0x0055A970
bool GraphicsStructures::ObjectNodeMesh::SetTintColor(Math::VectorUA4f *tint)
{
    // FUNCTION: 0x00AD5E60 `dynamic atexit destructor for 's_tintColorName''
    static ECBase::ECString s_tintColorName(L"mml_vTintColor");
    if (tint->x >= 1.0f)
    {
        tint->x = 0.98f;
    }
    if (tint->y >= 1.0f)
    {
        tint->y = 0.98f;
    }
    if (tint->z >= 1.0f)
    {
        tint->z = 0.98f;
    }
    if (materialInstance != 0)
    {
        materialInstance->SetParameter(s_tintColorName, *tint, false);
        return true;
    }
    return false;
}

// FUNCTION: 0x0055AA50
void GraphicsStructures::ObjectNodeMesh::SetFlagBit4(unsigned char on)
{
    if (on)
    {
        SetRenderFlag(4u, true);
    }
    else
    {
        SetRenderFlag(4u, false);
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x0055AA90
void ObjectNodeVFXMesh::Render(Renderer::RenderContext *context)
{
    Math::Vector4f &color = context->externalColor;
    color.x = vfxColor.x;
    color.y = vfxColor.y;
    color.z = vfxColor.z;
    color.w = vfxColor.w;
    ObjectNodeMesh::Render(context);
}

// FUNCTION: 0x0055AAD0
void ObjectNodeVFXMesh::RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass, unsigned int index)
{
    Math::Vector4f &color = context->externalColor;
    color.x = vfxColor.x;
    color.y = vfxColor.y;
    color.z = vfxColor.z;
    color.w = vfxColor.w;
    ObjectNodeMesh::RenderPasses(context, pass, index);
}

} // namespace GraphicsStructures
// FUNCTION: 0x0055AB10
void GraphicsStructures::ObjectNodeMesh::ApplyTextureVariant()
{
    if (materialInstance != 0)
    {
        Object *object = owner;
        unsigned int n = object->textureVariant.size();
        ObjectNodeMeshBlueprint *meshBlueprint = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
        if (n == 0)
        {
            materialInstance->ApplyDeclaredTextures(g_emptyString);
            return;
        }
        if (n > 0)
        {
            if (meshBlueprint->meshName.size() > 0)
            {
                const ECBase::ECString &right = meshBlueprint->meshName;
                const ECBase::ECString &left = object->textureVariant;
                materialInstance->ApplyDeclaredTextures(left + right);
            }
        }
    }
}

// FUNCTION: 0x0055ABD0
bool GraphicsStructures::ObjectNodeMesh::SetVertexPositions(ECBase::ECDynArray<float> *positions)
{
    const unsigned count = positions->size();
    if (count % 3 != 0)
        return false;
    bool result = false;
    unsigned size;
    VertexElement *declaration;
    unsigned char *data = static_cast<unsigned char *>(LockVertexBuffer(&declaration, &size));
    const unsigned int stride = GetVertexStride(declaration);
    const unsigned bufferVertexCount = static_cast<int>(size) / static_cast<int>(stride);
    if (bufferVertexCount > positions->size() / 3)
    {
        UnlockVertexBuffer();
        return false;
    }
    if (declaration->stream != -1)
    {
        // The executable loops on this same element when its usage is nonzero.
        while (declaration->usage != D3DDECLUSAGE_POSITION)
        {
        }
        const unsigned int offset = declaration->offset;
        const int vertexCount = static_cast<int>(positions->size() / 3);
        if (vertexCount > 0)
        {
            for (int j = 0; j < vertexCount; ++j)
            {
                // The locked stream is byte-addressed. Read and write each component in order.
                unsigned char *dst = data + offset + j * stride;
                const float x = (*positions)[j * 3];
                memcpy(dst, &x, sizeof(x));
                const float y = (*positions)[j * 3 + 1];
                memcpy(dst + sizeof(float), &y, sizeof(y));
                const float z = (*positions)[j * 3 + 2];
                memcpy(dst + 2 * sizeof(float), &z, sizeof(z));
            }
        }
        result = true;
    }
    UnlockVertexBuffer();
    return result;
}

// FUNCTION: 0x0055AD80
void GraphicsStructures::ObjectNodeMesh::BakeWorldPlacement()
{
    Math::Sphere sphere;
    Math::AABB box;
    Math::Point4f res;
    Math::Vector4f out;

    GetBounds(&sphere, &box);
    const Math::Matrix4x4f &m = *static_cast<Graphics::IRenderableNode *>(this)->GetWorldMatrix();
    Math::Vector4f *p = Math::Matrix4x4f::MultiplyVector4(
        &out, m, Math::Vector4f(sphere.center.x, sphere.center.y, sphere.center.z, 1.0f));
    res.Math::Vector4f::operator=(*p);
    Math::Vector4f center = FromHomogeneous(res);
    Math::Sphere *oldSphere = boundSphere;

    if (oldSphere != 0)
    {
        delete oldSphere;
        boundSphere = 0;
    }
    boundSphere = new Math::Sphere(center, GetRadius(sphere));

    int count = static_cast<int>(children.InlineSize());
    for (int i = 0; i < count; ++i)
    {
        children[i]->BakeWorldPlacement();
    }
    baked = 1;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0055AFA0
bool ObjectNodeMesh::GetTextureDefaultName(ECBase::ECString *name, ECBase::ECString *out)
{
    MaterialObjectInstance *inst = materialInstance;
    if (inst != 0)
    {
        Multithreading::SynchSafePointer<MaterialObject> *objectHandle = inst->GetMaterialObjectHandle();
        MaterialObject *object = objectHandle->Get();
        Multithreading::SynchSafePointer<Material> *handle = object->GetMaterialHandle();
        Material *mat = handle->Get();

        ECBase::ECDynArray<MaterialSemantic *> *semantics = mat->GetSemantics();
        int semCount = static_cast<int>(semantics->size());
        for (int i = 0; i < semCount; ++i)
        {
            MaterialSemantic *semantic = (*semantics)[i];
            MaterialTechnique *tech = semantic->GetTechnique();
            ECBase::ECDynArray<MaterialPass *> *passes = tech->GetPasses();
            int passCount = static_cast<int>(passes->size());
            for (int j = 0; j < passCount; ++j)
            {
                MaterialPass *pass = (*passes)[j];
                ECBase::ECDynArray<MaterialArtParameter *> *artParams = pass->GetArtParameters();
                int paramCount = static_cast<int>(artParams->size());
                for (int k = 0; k < paramCount; ++k)
                {
                    ECBase::ECString *paramName = (*artParams)[k]->GetName();
                    if (name->EqualsNoCase(*paramName) == true)
                    {
                        if ((*artParams)[k]->GetType() != 0)
                        {
                            return false;
                        }
                        ECBase::ECString *defName =
                            static_cast<MaterialArtTexture *>((*artParams)[k])->GetDefaultName();
                        *out = *defName;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

} // namespace GraphicsStructures
// FUNCTION: 0x0055B180
void GraphicsStructures::ObjectNodeMesh::UpdateBonePalette()
{
    if (static_cast<unsigned int>(instanceCount) > 0)
    {
        const unsigned int stamp = s_frameStamp;
        if (word1B6 != static_cast<unsigned short>(stamp))
        {
            ECBase::ECDynArray<unsigned int> &boneIndices =
                static_cast<ObjectNodeMeshBlueprint *>(blueprint)->boneIndices;
            unsigned int boneCount = boneIndices.InlineSize();
            unsigned int *bones = boneIndices.Begin();
            Math::Float4 *palette = ptr1B0;
            ECBase::ECDynArray<Graphics::IAnimatableNode *> &nodes = owner->boneNodes;
            Graphics::IAnimatableNode **nodeData = nodes.Begin();
            unsigned int nodeCount = nodes.InlineSize();
            unsigned int root = boneCount ? bones[0] : 0;
            for (unsigned int i = 0; i < boneCount; ++i)
            {
                Graphics::IAnimatableNode *node;
                if (bones[i] >= nodeCount)
                {
                    node = nodeData[0];
                }
                else
                {
                    node = nodeData[bones[i]];
                }
                if (node == 0)
                {
                    node = nodeData[root];
                }
                if (node != 0)
                {
                    const Math::Matrix4x4f &skinMatrix = static_cast<const ObjectNodeBone *>(node)->skinMatrix;
                    // The palette holds three Float4 rows per bone.
                    memcpy(palette, skinMatrix.row, 3 * sizeof(*palette));
                }
                palette += 3;
            }
            word1B6 = static_cast<unsigned short>(stamp);
        }
    }
}

// FUNCTION: 0x0055B280
GraphicsStructures::ObjectNodeMesh::~ObjectNodeMesh()
{
    if (ptr1B0 != 0)
    {
        Eclipse::IGraphicsInternal *gfx = g_graphics;
        if (gfx != 0 && EclipseGame::Get() != 0 && EclipseGame::Get()->shutdownStarted == 0)
        {
            gfx->DeferDelete(ptr1B0);
        }
        else
        {
            Math::Float4 *palette = ptr1B0;
            ::operator delete(palette);
        }
        ptr1B0 = 0;
        word1B4 = 0;
    }
    if (boundSphere != 0)
    {
        delete boundSphere;
        boundSphere = 0;
    }
    Renderer::LightStateOwner *ls = lightState1BC;
    if (ls != 0 && !ls->useOwnerBounds)
    {
        GraphicsStructuresManager::Get()->ReleaseLightState(ls);
    }
    lightState1BC = 0;
}

// FUNCTION: 0x0055B420
Graphics::IRenderableNode *GraphicsStructures::ObjectNodeCloth::vf2C()
{
    return this;
}

// Folded with ObjectNodeTerrain::GetWorldPosition, 0x005B2430 (the annotation is on that one): the renderable table's
// slot forwards to the node's virtual.
void GraphicsStructures::ObjectNodeCloth::GetWorldPosition(float *out)
{
    GetWorldTranslationXYZ(out);
}

// Folded with ObjectNodeTerrain::slot1E, 0x005B2450 (the annotation is on that one): the renderable table's slot
// forwards to the node's virtual.
bool GraphicsStructures::ObjectNodeCloth::slot1E()
{
    return IsWorldPlacementBaked();
}

namespace GraphicsStructures
{
// FUNCTION: 0x0055B430
Math::Matrix4x4f *ObjectNodeMesh::GetWorldMatrix()
{
    return &worldMatrix;
}

// FUNCTION: 0x0055B440
Graphics::MaterialObjectInstance *ObjectNodeMesh::GetMaterialInstance()
{
    return materialInstance;
}

static inline void SetMeshStream(Renderer::VertexStreamEntry &entry, unsigned offset, unsigned stride, unsigned number,
                                 void *buffer)
{
    entry.stream = buffer;
    entry.number = number;
    entry.byteOffset = offset;
    entry.stride = stride;
}

static inline Graphics::Batch *BuildMeshBatch(Graphics::GraphicsDriver *driver, ObjectNodeMeshBlueprint *mesh,
                                              ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams, unsigned count,
                                              unsigned primitive, unsigned base, unsigned start,
                                              VertexElement *declaration, unsigned vertices)
{
    return driver->CreateIndexedBatch(mesh->indexBuffer, &streams, count, primitive, base, start, 0, declaration,
                                      vertices, 1, false);
}

} // namespace GraphicsStructures

extern const unsigned int DAT_00AF046C;

static inline Graphics::Batch *BuildBatch(Graphics::GraphicsDriver *driver,
                                          ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams, unsigned vertices,
                                          unsigned primitiveType, unsigned startIndex,
                                          GraphicsStructures::VertexElement *elements)
{
    return driver->CreateBatch(&streams, vertices, primitiveType, startIndex, elements, 1);
}

static inline Graphics::Batch *BuildIndexedBatch(Graphics::GraphicsDriver *driver,
                                                 GraphicsStructures::ObjectNodeMeshBlueprint *bp,
                                                 ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams,
                                                 unsigned count, unsigned primitiveType, unsigned baseVertex,
                                                 unsigned startIndex, GraphicsStructures::VertexElement *elements,
                                                 unsigned vertices)
{
    return driver->CreateIndexedBatch(bp->indexBuffer, &streams, count, primitiveType, baseVertex, startIndex, 0,
                                      elements, vertices, 1, false);
}

// FUNCTION: 0x0055B450
unsigned char GraphicsStructures::ObjectNodeMesh::slot08()
{
    return byte1C8;
}

// FUNCTION: 0x0055B460
unsigned char GraphicsStructures::ObjectNodeMesh::GetByte1C9()
{
    return byte1C9;
}

// FUNCTION: 0x0055B470
unsigned char GraphicsStructures::ObjectNodeMesh::GetByte1CA()
{
    return byte1CA;
}

// FUNCTION: 0x0055B490
GraphicsStructures::ObjectNodeVFXMesh::~ObjectNodeVFXMesh()
{
}

// FUNCTION: 0x0055B540
bool GraphicsStructures::ObjectNodeMesh::ApplyMorph(Morph *morph, bool highLod, int mode)
{
    bool result = ObjectNode::ApplyMorph(morph, highLod, mode);
    ObjectNodeMeshBlueprint *meshBlueprint = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
    if (meshBlueprint->boundingShape != 0)
    {
        const ECBase::ECString *key = meshBlueprint->GetAddress_0xC0();
        Morph::NodeInfo *info = morph->nodes.Find(*key);
        switch (mode)
        {
        case 0:
            info->ApplyMaterialParams(static_cast<Graphics::IRenderableNode *>(this)->GetMaterialInstance(), false);
            if (info->vertexStream != 0 && !highLod)
                meshBlueprint->ApplyMorphVertices(this, meshBlueprint->indexBuffer, meshBlueprint->vertexBuffer);
            break;
        case 1:
            info->ApplyMaterialParams(static_cast<Graphics::IRenderableNode *>(this)->GetMaterialInstance(), false);
            break;
        case 2:
            info->ApplyMaterialParams(static_cast<Graphics::IRenderableNode *>(this)->GetMaterialInstance(), true);
            if (info->vertexStream != 0 && !highLod)
                meshBlueprint->ApplyMorphVertices(this, meshBlueprint->indexBuffer, meshBlueprint->vertexBuffer);
            break;
        }
    }
    return result;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0055B680
bool ObjectNodeMesh::RebuildRenderMesh(unsigned count, void *vertexData, VertexElement *vertexDeclaration)
{
    ObjectNodeMeshBlueprint *mesh = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
    ObjectNodeMeshBlueprint *batchMesh;
    if (!mesh || !owner || !mesh->boundingShape)
        return false;
    MeshChunk *chunk = mesh->boundingShape;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (ptr1B8)
    {
        Graphics::GetSubmitDriver()->DestroyStream(ptr1B8);
        ptr1B8 = 0;
    }
    Renderer::VertexStreamEntry stream;
    SetMeshStream(stream, chunk->vertexByteOffset, chunk->vertexSize, 0, mesh->vertexBuffer);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams;
    streams.push_back(stream);
    VertexElement *declaration = chunk->vertexElements;
    if (vertexData)
    {
        unsigned stride = GetVertexStride(vertexDeclaration);
        ptr1B8 = driver->CreateVertexStream(vertexData, stride * count, 3, 1, true, false);
        stream.stream = ptr1B8;
        stream.number = 1;
        stream.stride = stride;
        stream.byteOffset = 0;
        streams.push_back(stream);
        VertexElement *merged = MergeVertexDeclarations(chunk->vertexElements, vertexDeclaration);
        batchMesh = static_cast<ObjectNodeMeshBlueprint *volatile &>(mesh);
        declaration = merged;
    }
    else
        batchMesh = mesh;
    if (drawBatch)
        Graphics::GetSubmitDriver()->DestroyBatch(drawBatch);
    drawBatch = BuildMeshBatch(driver, batchMesh, streams, chunk->indexCount, chunk->primitiveType, chunk->baseVertex,
                               chunk->startIndex, declaration, batchMesh->vertexCount);
    instanceCount = count;
    if (umbraBlock)
        umbraBlock->object->set(7, true);
    return true;
}

} // namespace GraphicsStructures
// FUNCTION: 0x0055B860
GraphicsStructures::ObjectNodeMesh::ObjectNodeMesh(Object *owner, GraphicsStructures::ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint), ptr1B0(0), word1B4(0), word1B6(0), ptr1B8(0), lightState1BC(0), sp1C0(0)
{
    ObjectNodeMeshBlueprint *meshBlueprint = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
    byte1C8 = meshBlueprint->GetByte_0x1A4();
    byte1C9 = meshBlueprint->GetByte_0x1A8();
    byte1CA = meshBlueprint->GetByte_0x1A9();
    if (byte1C9 == 1)
    {
        owner->SetFlagBits(8);
    }
    if (byte1CA == 1)
    {
        owner->SetFlagBits(0x10);
    }
}

// FUNCTION: 0x0055B9E0
GraphicsStructures::ObjectNodeVFXMesh::ObjectNodeVFXMesh(Object *owner,
                                                         GraphicsStructures::ObjectNodeBlueprint *blueprint)
    : ObjectNodeMesh(owner, blueprint), vfxColor(1.0f, 1.0f, 1.0f, 1.0f)
{
}

// FUNCTION: 0x0055BA50
void *GraphicsStructures::ObjectNodeMesh::LockVertexBuffer(VertexElement **decl, unsigned int *byte_size)
{
    ObjectNodeMeshBlueprint *bp = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
    MeshChunk *chunk = bp->boundingShape;
    if (decl != 0)
    {
        *decl = chunk->vertexElements;
    }
    unsigned int index = bp->meshIndex;
    Multithreading::SynchSafePointer<Mesh> sp(*owner->slot43()->Get()->GetMesh(index));
    if (byte_size)
    {
        *byte_size = sp.Get()->vertexByteSize;
    }
    Graphics::RenderStream *buf = sp.Get()->deviceBuffer0;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    return mgr->GetCurrentDriver()->LockBuffer(buf, 0, 0, 0);
}

// FUNCTION: 0x0055BB30
void *GraphicsStructures::ObjectNodeMesh::LockIndexBuffer(unsigned int *a, unsigned int *byte_size)
{
    ObjectNodeMeshBlueprint *bp = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
    unsigned int index = bp->meshIndex;
    Multithreading::SynchSafePointer<Mesh> mesh(*owner->slot43()->Get()->GetMesh(index));
    if (byte_size != 0)
    {
        *byte_size = mesh.Get()->indexByteSize;
    }
    if (a != 0)
    {
        *a = mesh.Get()->indexFormat;
    }
    Graphics::RenderStream *handle = mesh.Get()->deviceBuffer1;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    return mgr->GetCurrentDriver()->LockBuffer(handle, 0, 0, 1);
}

// FUNCTION: 0x0055BC10
void GraphicsStructures::ObjectNodeMesh::ReplaceMesh(ECBase::ECString *resourceName)
{
    const ECBase::ECString &name = *resourceName;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    Multithreading::SynchSafePointer<Mesh> replacement(0);
    {
        if (name.EndsWithNoCase("xml", 3))
        {
            Resources resource = Resources::Find(name, DAT_00AF046C);
            if (!resource.resource)
                return;
            XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(resource.Data(), resource.Size());
            MeshBuilderXML2 *builder = new MeshBuilderXML2(parser, driver);
            if (parser->Parse())
            {
                replacement = builder->TakeResult();
            }
            delete builder;
            XMLParser2::DestroyXMLParser(parser);
        }
        else
        {
            MeshBuilderGFF *builder = new MeshBuilderGFF(driver);
            if (builder->Load(&name))
                replacement = builder->GetMesh();
            delete builder;
        }
    }
    if (replacement.IsValid())
    {
        sp1C0 = replacement;
        Mesh *mesh = sp1C0.Get();
        Graphics::RenderStream *extraBuffer = mesh->deviceBuffer0;
        if (extraBuffer)
        {
            ObjectNodeMeshBlueprint *meshBlueprint = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
            MeshChunk *base = meshBlueprint->boundingShape;
            Renderer::VertexStreamEntry stream;
            stream.stream = meshBlueprint->vertexBuffer;
            stream.number = 0;
            stream.stride = base->vertexSize;
            stream.byteOffset = base->vertexByteOffset;
            ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
            streams.push_back(stream);
            ECBase::ECDynArray<MeshChunk *> &chunks = sp1C0.Get()->chunks;
            MeshChunk *extra = chunks[0];
            stream.stream = extraBuffer;
            stream.number = 1;
            stream.byteOffset = 0;
            stream.stride = extra->vertexSize;
            streams.push_back(stream);
            VertexElement *extraDeclaration = extra->vertexElements;
            VertexElement *baseDeclaration = base->vertexElements;
            VertexElement *elements = MergeVertexDeclarations(baseDeclaration, extraDeclaration);
            if (drawBatch)
                Graphics::GetSubmitDriver()->DestroyBatch(drawBatch);
            int indexCount = static_cast<int>(base->indexCount);
            if (indexCount > 0)
            {
                drawBatch = BuildIndexedBatch(driver, meshBlueprint, streams, indexCount, base->primitiveType,
                                              base->baseVertex, base->startIndex, elements, meshBlueprint->vertexCount);
            }
            else
            {
                drawBatch = BuildBatch(driver, streams, meshBlueprint->vertexCount, base->primitiveType,
                                       base->startIndex, elements);
            }
            unsigned count = extra->instanceCount;
            instanceCount = count;
        }
    }
}

// Folded with ObjectNodeTerrain::GetWorldPosition, 0x005B2430 (the annotation is on that one): the renderable table's
// slot forwards to the node's virtual.
void GraphicsStructures::ObjectNodeMesh::GetWorldPosition(float *out)
{
    GetWorldTranslationXYZ(out);
}

// Folded with ObjectNodeTerrain::slot1E, 0x005B2450 (the annotation is on that one): the renderable table's slot
// forwards to the node's virtual.
bool GraphicsStructures::ObjectNodeMesh::slot1E()
{
    return IsWorldPlacementBaked();
}

// Overrides with the same code as a sibling class's (the linker folded each pair).

namespace GraphicsStructures
{
Graphics::IBaseObject *GraphicsStructures::ObjectNodeMesh::GetOwnerObject()
{
    return owner;
}

ECBase::ECString *GraphicsStructures::ObjectNodeMesh::GetName()
{
    return ObjectNode::GetName();
}

} // namespace GraphicsStructures
// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GraphicsStructures::ObjectNodeMesh::IsMultiPass()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GraphicsStructures::ObjectNodeMesh::GetKind()
{
    return 1;
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
Renderer::LightState *GraphicsStructures::ObjectNodeMesh::GetLightState()
{
    return lightState1BC;
}
