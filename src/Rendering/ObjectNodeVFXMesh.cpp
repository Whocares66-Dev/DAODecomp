// The original translation unit of the object 0x00559D60..0x0055BFA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#define centerX this->center.x
#define centerY this->center.y
#define centerZ this->center.z
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Math/Sphere.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/ObjectNodeBone.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Graphics/MemoryFootprintTally.h"
#include "GraphicsStructures/IObjectNodeMesh.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics.h"
#include "ECBase/ECString.h"
#include "Renderer/RenderContext.h"
#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"
#include <new>
#include <xmmintrin.h>
#include "Graphics/IRenderableNode.h"
#include "Graphics/Batch.h"
#include "Renderer/EclipseUmbraScene.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ObjectNodeVFXMesh.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include "Physics/IPhysicsScene.h"
#include "Physics/PhysicsCloth.h"
#include "Physics/MeshFootprint.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
#include "Renderer/VertexStreamList.h"
#include <algorithm>
#include <functional>
#include <string.h>
#include <utility>
#include <vector>
#include "GraphicsStructures/ByteBuffer.h"
#include "GraphicsStructures/MeshBuilderGFF.h"
#include "GraphicsStructures/MeshBuilderXML2.h"
#include "Resources.h"

extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{
extern unsigned short s_frameStamp; // 0x00BF8510 (a word: UpdateBonePalette 0x0055B180 reads it with movzx)

} // namespace GraphicsStructures
bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

namespace GraphicsStructures
{
using namespace Graphics;

} // namespace GraphicsStructures

namespace ECMemory
{
void __cdecl Free(void *memory);

} // namespace ECMemory

namespace D3DDriver
{
unsigned int __cdecl GetVertexElementTypeSize(int type);

} // namespace D3DDriver
typedef std::pair<unsigned int, unsigned int> RangePair;

typedef ECBase::ECDynArray<RangePair> RangeVec;

template __declspec(noinline) void std::vector<RangePair>::resize(size_type);

template <> inline ECBase::ECDynArray<RangePair>::~ECDynArray()
{
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);

} // namespace GraphicsStructures
// 0x005C91F0: ECDynArray<T>::Begin (null when empty, else the first element),
// out of line and folded across element types; UpdateBonePalette calls it.
template <> inline __declspec(noinline) unsigned int *ECBase::ECDynArray<unsigned int>::Begin()
{
    if (!this->empty())
        return &this->front();
    return 0;
}

template <>
inline __declspec(noinline) Graphics::IAnimatableNode **ECBase::ECDynArray<Graphics::IAnimatableNode *>::Begin()
{
    if (!this->empty())
        return &this->front();
    return 0;
}

// FUNCTION: 0x00451C70 Math::Sphere::~Sphere
// FUNCTION: 0x00451C80 Math::Sphere::`scalar deleting destructor'

// FUNCTION: 0x00559D60
void GraphicsStructures::ObjectNodeMesh::OverrideTextures(void *name)
{
    materialInstance->ApplyLightmapTexture((const wchar_t *)(name));
}

static __forceinline float GetRadius(const Math::Sphere &sphere)
{
    return sphere.radius;
}

static __forceinline const float *RadiusAddress(const float &radius)
{
    return &radius;
}

// From
// src/Rendering/0x00559D70_GraphicsStructures_ObjectNodeMesh_SetLightmapOffsetAndScale.cpp
// FUNCTION: 0x00559D70
void GraphicsStructures::ObjectNodeMesh::SetLightmapOffsetAndScale(const Math::VectorUA4f *offsetScale)
{
    materialInstance->SetLightmapOffsetAndScale(const_cast<Math::VectorUA4f *>(offsetScale));
}

// FUNCTION: 0x00559D80
void GraphicsStructures::ObjectNodeMesh::Render(void *context)
{
    if (static_cast<unsigned int>(instanceCount) > 0 && owner != 0)
    {
        static_cast<Renderer::RenderContext *>(context)->drawnObject = this;
        UpdateBonePalette();
        materialInstance->Render(GetDrawBatch(), context, instanceCount);
    }
}

// FUNCTION: 0x00559DD0
void GraphicsStructures::ObjectNodeMesh::RenderPasses(void *context, void *pass, void *index)
{
    if (static_cast<unsigned int>(instanceCount) > 0)
    {
        static_cast<Renderer::RenderContext *>(context)->drawnObject = this;
        materialInstance->RenderPasses(GetDrawBatch(), context, instanceCount,
                                       static_cast<Graphics::MaterialPass *>(pass),
                                       reinterpret_cast<unsigned int>(index));
    }
}

// From src/Rendering/0x00559E10_GraphicsStructures_ObjectNodeMesh_SetColor.cpp
// FUNCTION: 0x00559E10
bool GraphicsStructures::ObjectNodeMesh::SetColor(void *value)
{
    Graphics::MaterialObjectInstance *m = (Graphics::MaterialObjectInstance *)GetMaterialInstance();
    if (m != 0)
    {
        m->SetParameter(L"color", *(const Math::VectorUA4f *)value, false);
    }
    return true;
}

// From
// src/Rendering/0x00559EA0_GraphicsStructures_ObjectNodeMesh_GetBoundingSphere.cpp
// FUNCTION: 0x00559EA0
void *GraphicsStructures::ObjectNodeMesh::GetBoundingSphere()
{
    return boundSphere;
}

// FUNCTION: 0x00559EB0
void GraphicsStructures::ObjectNodeMesh::GetMemoryFootprint(int *a, int *b)
{
    int *pa = a;
    int *pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x1d0;
    ObjectNode::GetMemoryFootprint((int *)&a, (int *)&b);
    *pa += (int)a;
    *pb += (int)b;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00559EF0
unsigned char ObjectNodeMesh::SetVectorParameter(void *name, void *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetParameter(name, value, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00559F20
bool ObjectNodeMesh::SetVector4ArrayParameter(int name, void *array)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetVector4ArrayParameter(reinterpret_cast<void *>(name), array, false);
        return true;
    }
    return false;
}

// FUNCTION: 0x00559F50
unsigned char ObjectNodeMesh::SetFloatParameter(void *name, float value)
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
bool ObjectNodeMesh::SetTextureParameter(void *name, void *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetTextureParameter(*static_cast<ECBase::ECString *>(name), *static_cast<ECBase::ECString *>(value));
        return true;
    }
    return false;
}

// FUNCTION: 0x00559FA0
int ObjectNodeMesh::GetPrimitiveCount()
{
    Batch *batch = static_cast<Batch *>(GetDrawBatch());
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
// From src/Core/0x00559FF0_Math_Sphere_Sphere.cpp
// FUNCTION: 0x00559FF0
inline Math::Sphere::Sphere(const void *center, const void *radius) : center()
{
    const float *c = (const float *)center;
    centerX = c[0];
    centerY = c[1];
    centerZ = c[2];
    this->radius = *(const float *)radius;
}

// FUNCTION: 0x0055A020 GraphicsStructures::IObjectNodeMesh::~IObjectNodeMesh

// From
// src/Rendering/0x0055A050_GraphicsStructures_ObjectNodeMesh_CreateMaterialInstance.cpp
// FUNCTION: 0x0055A050
void GraphicsStructures::ObjectNodeMesh::CreateMaterialInstance(const ECBase::ECString *materialName)
{
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (materialInstance != 0)
    {
        delete materialInstance;
    }
    Graphics::MaterialObjectInstance *inst = static_cast<Graphics::MaterialObjectInstance *>(
        mgr->CreateInstance(const_cast<ECBase::ECString *>(materialName)));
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
            Graphics::IRenderableNode *r = static_cast<Graphics::IRenderableNode *>(this);
            unsigned int old = r->flags;
            r->flags = old | 0x4000;
            if ((old | 0x4000) != old)
            {
                r->SyncUmbraProperties(old);
            }
        }
        if ((materialInstance->GetCategories() & s_propCategory) != 0)
        {
            owner->SetFlagBits(0x10000);
        }
        void *found = static_cast<Graphics::MaterialObjectInstance *>(GetMaterialInstance())->FindSemantic(L"PSSM");
        if (found != 0)
        {
            Graphics::IRenderableNode *r = static_cast<Graphics::IRenderableNode *>(this);
            unsigned int old = r->flags;
            r->flags = old & 0xfffdffff;
            if ((old & 0xfffdffff) != old)
            {
                r->SyncUmbraProperties(old);
            }
        }
    }
}

// From
// src/Rendering/0x0055A360_GraphicsStructures_ObjectNodeMesh_GetMeshName.cpp
// FUNCTION: 0x0055A360
ECBase::ECString *GraphicsStructures::ObjectNodeMesh::GetMeshName()
{
    return &static_cast<ObjectNodeMeshBlueprint *>(blueprint)->meshName;
}

// From
// src/Rendering/0x0055A370_GraphicsStructures_ObjectNodeMesh_GetMeshChunkFlag_0x1D0.cpp
// FUNCTION: 0x0055A370
unsigned char GraphicsStructures::ObjectNodeMesh::GetMeshChunkFlag_0x1D0()
{
    MeshChunk *p = static_cast<ObjectNodeMeshBlueprint *>(blueprint)->boundingShape;
    if (p == 0)
        return 0;
    return p->hasBounds;
}

// From src/Rendering/0x0055A390_GraphicsStructures_ObjectNodeMesh_GetBounds.cpp
// FUNCTION: 0x0055A390
void GraphicsStructures::ObjectNodeMesh::GetBounds(void *sphere, void *aabb)
{
    MeshChunk *c = static_cast<ObjectNodeMeshBlueprint *>(blueprint)->boundingShape;
    if (c != 0)
    {
        c->GetBounds(sphere, aabb);
    }
}

// From
// src/Rendering/0x0055A3B0_GraphicsStructures_ObjectNodeMesh_UnlockVertexBuffer.cpp
// FUNCTION: 0x0055A3B0
void GraphicsStructures::ObjectNodeMesh::UnlockVertexBuffer()
{
    unsigned index = static_cast<ObjectNodeMeshBlueprint *>(blueprint)->meshIndex;
    void *buf = owner->slot43()->Get()->GetMesh(index)->Get()->deviceBuffer0;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
    dev->UnlockBuffer(buf);
}

// From
// src/Rendering/0x0055A400_GraphicsStructures_ObjectNodeMesh_UnlockIndexBuffer.cpp
// FUNCTION: 0x0055A400
void GraphicsStructures::ObjectNodeMesh::UnlockIndexBuffer()
{
    unsigned index = static_cast<ObjectNodeMeshBlueprint *>(blueprint)->meshIndex;
    void *v = owner->slot43()->Get()->GetMesh(index)->Get()->deviceBuffer1;
    D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
    m->GetCurrentDriver()->UnlockBuffer(v);
}

// FUNCTION: 0x0055A450
void GraphicsStructures::ObjectNodeMesh::UpdateWorldTransform(void *a, void *b, void *c)
{
    ObjectNode::UpdateWorldTransform(a, b, c);
    if (baked)
        return;
    Math::Sphere sphere;
    Math::AABB box;
    __declspec(align(16)) Math::Matrix4x4f::Row result = {0, 0, 0, 1};
    GetBounds(&sphere, &box);
    float *matrix = static_cast<Graphics::IRenderableNode *>(this)->GetWorldMatrix();
    __declspec(align(16)) Math::Matrix4x4f::Row input = {sphere.center.x, sphere.center.y, sphere.center.z, 1};
    __declspec(align(16)) Math::Matrix4x4f::Row output;
    float *p = Math::Matrix4x4f::MultiplyVector4(&output.x, matrix, &input.x);
    if (&result.x != p)
        result = *(Math::Matrix4x4f::Row *)p;
    struct ProjectedVec3
    {
        float x, y, z;
    };
    struct
    {
        ProjectedVec3 xyz;
        float padding;
    } projected;
    ProjectedVec3 &center = projected.xyz;
    float inv = result.w != 0 ? 1.0f / result.w : 1.0f;
    Math::Sphere *oldSphere = boundSphere;
    center.x = inv * result.x;
    center.y = (volatile float &)result.y * inv;
    center.z = inv * result.z;
    if (oldSphere)
    {
        oldSphere->Set((const __m128 *)&center, RadiusAddress(GetRadius(sphere)));
    }
    else
    {
        boundSphere = new Math::Sphere(&center, RadiusAddress(GetRadius(sphere)));
    }
    Umbra::Object *obj;
    if (umbraBlock && GetMeshChunkFlag_0x1D0() && (obj = *(Umbra::Object **)umbraBlock))
    {
        struct MatrixStorage
        {
            float m[16];
        } mStorage, transStorage;
        Math::Matrix4x4f &m = *(Math::Matrix4x4f *)&mStorage;
        m = *(Math::Matrix4x4f *)static_cast<Graphics::IRenderableNode *>(this)->GetWorldMatrix();
        Math::Matrix4x4f *t = m.Transpose((Math::Matrix4x4f *)&transStorage);
        struct Copy
        {
            int v[16];
        };
        Copy values = *(Copy *)t;
        obj->setObjectToCellMatrix((float *)&values);
    }
}

// From
// src/Rendering/0x0055A6D0_GraphicsStructures_ObjectNodeMesh_GetWorldBoundingSphere.cpp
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
        Graphics::IRenderableNode *render = reinterpret_cast<Graphics::IRenderableNode *>((char *)this + 0x180);
        float *matrix = render->GetWorldMatrix();
        sphere->TransformPositionInPlace(matrix);
    }
    return 1;
}

// From
// src/Rendering/0x0055A7C0_GraphicsStructures_ObjectNodeMesh_MergeVertexDeclarations.cpp
// FUNCTION: 0x0055A7C0
void *GraphicsStructures::ObjectNodeMesh::MergeVertexDeclarations(GraphicsStructures::VertexElement *declA,
                                                                  GraphicsStructures::VertexElement *declB)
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
            if (dst->usage == 5)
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
            if (dst->usage == 5)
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

// From
// src/Rendering/0x0055A900_GraphicsStructures_ObjectNodeMesh_CollectResourceFootprint.cpp
// FUNCTION: 0x0055A900
void GraphicsStructures::ObjectNodeMesh::CollectResourceFootprint(void *visitor)
{
    Graphics::MemoryFootprintTally *tally = (Graphics::MemoryFootprintTally *)visitor;
    unsigned saved = tally->flags;
    if (baked != 0)
    {
        tally->flags = saved | 1;
    }
    ObjectNode::CollectResourceFootprint(visitor);
    if (sp1C0.target != 0)
    {
        void *obj = sp1C0.Get();
        (*(void(__thiscall **)(void *, void *))(*(char **)obj + 0x10))(obj, visitor);
    }
    if (ptr1B8 != 0)
    {
        (*(void(__thiscall **)(void *, void *))(*(char **)ptr1B8 + 0x14))(ptr1B8, visitor);
    }
    tally->flags = saved;
}

// From
// src/Rendering/0x0055A970_GraphicsStructures_ObjectNodeMesh_SetTintColor.cpp
// FUNCTION: 0x0055A970
bool GraphicsStructures::ObjectNodeMesh::SetTintColor(void *tintPtr)
{
    float *tint = (float *)tintPtr;
    static ECBase::ECString s_tintColorName(L"mml_vTintColor");
    if (tint[0] >= 1.0f)
    {
        tint[0] = 0.98f;
    }
    if (tint[1] >= 1.0f)
    {
        tint[1] = 0.98f;
    }
    if (tint[2] >= 1.0f)
    {
        tint[2] = 0.98f;
    }
    if (materialInstance != 0)
    {
        materialInstance->SetParameter(&s_tintColorName, tint, 0);
        return true;
    }
    return false;
}

// From
// src/Rendering/0x0055AA50_GraphicsStructures_ObjectNodeMesh_SetFlagBit4.cpp
// FUNCTION: 0x0055AA50
void GraphicsStructures::ObjectNodeMesh::SetFlagBit4(unsigned char on)
{
    if (on)
    {
        unsigned int oldFlags = flags;
        unsigned int value = flags | 4u;
        flags = value;
        if (value != oldFlags)
        {
            SyncUmbraProperties(oldFlags);
        }
    }
    else
    {
        unsigned int oldFlags = flags;
        unsigned int value = flags & ~4u;
        flags = value;
        if (value != oldFlags)
        {
            SyncUmbraProperties(oldFlags);
        }
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x0055AA90
void ObjectNodeVFXMesh::Render(void *context)
{
    Math::Vector4f &color = static_cast<Renderer::RenderContext *>(context)->externalColor;
    color.x = vfxColor.x;
    color.y = vfxColor.y;
    color.z = vfxColor.z;
    color.w = vfxColor.w;
    ObjectNodeMesh::Render(context);
}

// FUNCTION: 0x0055AAD0
void ObjectNodeVFXMesh::RenderPasses(void *context, void *pass, void *index)
{
    Math::Vector4f &color = static_cast<Renderer::RenderContext *>(context)->externalColor;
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
    unsigned count = (unsigned)positions->size();
    if (count % 3 != 0)
        return false;
    bool result = false;
    unsigned stride;
    unsigned size;
    void *declaration;
    char *data = (char *)LockVertexBuffer(&declaration, &size);
    stride = GetVertexStride(static_cast<VertexElement *>(declaration));
    unsigned quotient = (int)size / (int)stride;
    if (quotient > (unsigned)positions->size() / 3)
    {
        UnlockVertexBuffer();
        return false;
    }
    {
        VertexElement *decl = (VertexElement *)declaration;
        if (decl->stream != -1)
        {
            // The executable loops on this same element when its usage is nonzero.
            while (decl->usage != 0)
            {
            }
            int offset = decl->offset;
            int vertexCount = (int)((unsigned)positions->size() / 3);
            if (vertexCount > 0)
            {
                for (int j = 0; j < vertexCount; ++j)
                {
                    float *dst = (float *)(data + offset + j * stride);
                    dst[0] = *positions->GetOrDefault(j * 3);
                    dst[1] = *positions->GetOrDefault(j * 3 + 1);
                    dst[2] = *positions->GetOrDefault(j * 3 + 2);
                }
            }
            result = true;
        }
        UnlockVertexBuffer();
        return result;
    }
}

// FUNCTION: 0x0055AD80
void GraphicsStructures::ObjectNodeMesh::BakeWorldPlacement()
{
    Math::Sphere sphere;
    Math::Sphere *sph = &sphere;
    Math::AABB box;
    struct V
    {
        float x, y, z, w;
    };
    V res;
    V out;
    V v;
    res.x = 0.0f;
    res.y = 0.0f;
    res.z = 0.0f;
    res.w = 1.0f;

    this->GetBounds(sph, &box);
    float *m = static_cast<Graphics::IRenderableNode *>(this)->GetWorldMatrix();
    v.x = sph->center.x;
    v.y = sph->center.y;
    v.z = sph->center.z;
    v.w = 1.0f;
    float *p = Math::Matrix4x4f::MultiplyVector4(&out.x, m, &v.x);
    if (&res.x != p)
    {
        res = *(V *)p;
    }
    float inv;
    if (res.w != 0.0f)
    {
        inv = 1.0f / res.w;
    }
    else
    {
        inv = 1.0f;
    }
    Math::Sphere *oldSphere = boundSphere;
    v.x = inv * res.x;
    v.y = (volatile float &)res.y * inv;
    v.z = inv * res.z;

    if (oldSphere != 0)
    {
        delete oldSphere;
        boundSphere = 0;
    }
    void *mem = ::operator new(0x30);
    Math::Sphere *ns;
    if (mem != 0)
    {
        ns = (Math::Sphere *)mem;
        float radius = sph->radius;
        ns->Math::Sphere::Sphere(&v, &radius);
    }
    else
    {
        ns = 0;
    }
    boundSphere = ns;

    int count = (int)children.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        children[i]->BakeWorldPlacement();
    }
    baked = 1;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0055AFA0
bool ObjectNodeMesh::GetTextureDefaultName(void *name, void *out)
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
            MaterialTechnique *tech = reinterpret_cast<MaterialTechnique *>(semantic->GetTechnique());
            ECBase::ECDynArray<MaterialPass *> *passes = tech->GetPasses();
            int passCount = static_cast<int>(passes->size());
            for (int j = 0; j < passCount; ++j)
            {
                MaterialPass *pass = (*passes)[j];
                ECBase::ECDynArray<MaterialArtParameter *> *artParams = pass->GetArtParameters();
                int paramCount = static_cast<int>(artParams->size());
                for (int k = 0; k < paramCount; ++k)
                {
                    ECBase::ECString *paramName = static_cast<ECBase::ECString *>((*artParams)[k]->GetName());
                    if (static_cast<ECBase::ECString *>(name)->EqualsNoCase(*paramName) == true)
                    {
                        if ((*artParams)[k]->GetType() != 0)
                        {
                            return false;
                        }
                        ECBase::ECString *defName = static_cast<ECBase::ECString *>(
                            static_cast<MaterialArtTexture *>((*artParams)[k])->GetDefaultName());
                        *static_cast<ECBase::ECString *>(out) = *defName;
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
        unsigned int stamp = s_frameStamp;
        if (word1B6 != (unsigned short)stamp)
        {
            ECBase::ECDynArray<unsigned int> &boneIndices =
                static_cast<ObjectNodeMeshBlueprint *>(blueprint)->boneIndices;
            unsigned int boneCount = boneIndices.InlineSize();
            unsigned int *bones = boneIndices.Begin();
            BonePaletteEntry *palette = reinterpret_cast<BonePaletteEntry *>(ptr1B0);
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
                    BonePaletteEntry &out = *palette;
                    const BonePaletteEntry &in =
                        reinterpret_cast<const BonePaletteEntry &>(static_cast<ObjectNodeBone *>(node)->skinMatrix);
                    out = in;
                }
                ++palette;
            }
            word1B6 = (unsigned short)stamp;
        }
    }
}

// From
// src/Rendering/0x0055B280_GraphicsStructures_ObjectNodeMesh_ObjectNodeMesh.cpp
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
            void *p = (void *)ptr1B0;
            ::operator delete(p);
        }
        ptr1B0 = 0;
        word1B4 = 0;
    }
    if (boundSphere != 0)
    {
        delete boundSphere;
        boundSphere = 0;
    }
    void *ls = lightState1BC;
    if (ls != 0 && ((char *)ls)[0x21c] == 0)
    {
        GraphicsStructuresManager::Get()->ReleaseLightState(ls);
    }
    lightState1BC = 0;
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(void *elements);

} // namespace GraphicsStructures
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
float *ObjectNodeMesh::GetWorldMatrix()
{
    return reinterpret_cast<float *>(&worldMatrix);
}

// FUNCTION: 0x0055B440
void *ObjectNodeMesh::GetMaterialInstance()
{
    return materialInstance;
}

static __forceinline void SetMeshStream(Renderer::VertexStreamEntry &entry, unsigned offset, unsigned stride,
                                        unsigned number, void *buffer)
{
    entry.stream = buffer;
    entry.offset = number;
    entry.byteOffset = offset;
    entry.stride = stride;
}

static __forceinline Graphics::Batch *BuildMeshBatch(Graphics::GraphicsDriver *driver, ObjectNodeMeshBlueprint *mesh,
                                                     ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams,
                                                     unsigned count, unsigned start, unsigned base, unsigned primitive,
                                                     VertexElement *volatile &declaration, unsigned vertices)
{
    return driver->CreateIndexedBatch(mesh->indexBuffer, &streams, count, start, base, primitive, 0, declaration,
                                      vertices, 1, false);
}

} // namespace GraphicsStructures
__forceinline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

void __cdecl DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2
static __forceinline Graphics::Batch *BuildBatch(Graphics::GraphicsDriver *driver,
                                                 ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams,
                                                 unsigned vertices, unsigned primitiveType, unsigned startIndex,
                                                 void *elements)
{
    return driver->CreateBatch(&streams, vertices, primitiveType, startIndex, elements, 1);
}

static __forceinline Graphics::Batch *BuildIndexedBatch(Graphics::GraphicsDriver *driver,
                                                        GraphicsStructures::ObjectNodeMeshBlueprint *bp,
                                                        ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams,
                                                        unsigned count, unsigned primitiveType, unsigned baseVertex,
                                                        unsigned startIndex, void *elements, unsigned vertices)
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
bool GraphicsStructures::ObjectNodeMesh::ApplyMorph(void *morph, bool highLod, int mode)
{
    bool result = ObjectNode::ApplyMorph(morph, highLod, mode);
    ObjectNodeMeshBlueprint *meshBlueprint = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
    if (meshBlueprint->boundingShape != 0)
    {
        const ECBase::ECString *key = meshBlueprint->GetAddress_0xC0();
        Morph::NodeInfo *info = static_cast<Morph *>(morph)->nodes.FindOrDefault(*key);
        switch (mode)
        {
        case 0:
            info->ApplyMaterialParams(static_cast<Graphics::IRenderableNode *>(this)->GetMaterialInstance(), false);
            if (info->vertexStream != 0 && !static_cast<unsigned char>(highLod))
                meshBlueprint->ApplyMorphVertices(this, meshBlueprint->indexBuffer, meshBlueprint->vertexBuffer);
            break;
        case 1:
            info->ApplyMaterialParams(static_cast<Graphics::IRenderableNode *>(this)->GetMaterialInstance(), false);
            break;
        case 2:
            info->ApplyMaterialParams(static_cast<Graphics::IRenderableNode *>(this)->GetMaterialInstance(), true);
            if (info->vertexStream != 0 && !static_cast<unsigned char>(highLod))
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
        Graphics::GetSubmitDriver()->DestroyStream(static_cast<Graphics::RenderStream *>(ptr1B8));
        ptr1B8 = 0;
    }
    Renderer::VertexStreamEntry stream;
    SetMeshStream(stream, chunk->vertexByteOffset, chunk->vertexSize, 0, mesh->vertexBuffer);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams;
    streams.push_back(stream);
    VertexElement *volatile declaration = chunk->vertexElements;
    if (vertexData)
    {
        unsigned stride = GetVertexStride(vertexDeclaration);
        ptr1B8 = driver->CreateVertexStream(vertexData, stride * count, 3, 1, true, false);
        stream.stream = ptr1B8;
        stream.offset = 1;
        stream.stride = stride;
        stream.byteOffset = 0;
        streams.push_back(stream);
        VertexElement *merged =
            static_cast<VertexElement *>(MergeVertexDeclarations(chunk->vertexElements, vertexDeclaration));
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
        static_cast<Renderer::UmbraBinding *>(umbraBlock)->object->set(7, true);
    return true;
}

} // namespace GraphicsStructures
// From
// src/Rendering/0x0055BA50_GraphicsStructures_ObjectNodeMesh_LockVertexBuffer.cpp
// FUNCTION: 0x0055B860
GraphicsStructures::ObjectNodeMesh::ObjectNodeMesh(void *owner, void *blueprint)
    : ObjectNode(static_cast<Object *>(owner), static_cast<ObjectNodeBlueprint *>(blueprint)), ptr1B0(0), word1B4(0),
      word1B6(0), ptr1B8(0), lightState1BC(0), sp1C0(0)
{
    ObjectNodeMeshBlueprint *meshBlueprint = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
    byte1C8 = meshBlueprint->GetByte_0x1A4();
    byte1C9 = meshBlueprint->GetByte_0x1A8();
    byte1CA = meshBlueprint->GetByte_0x1A9();
    if (byte1C9 == true)
    {
        static_cast<Object *>(owner)->SetFlagBits(8);
    }
    if (byte1CA == 1)
    {
        static_cast<Object *>(owner)->SetFlagBits(0x10);
    }
}

// FUNCTION: 0x0055B9E0
GraphicsStructures::ObjectNodeVFXMesh::ObjectNodeVFXMesh(void *owner, void *blueprint)
    : ObjectNodeMesh(owner, blueprint), vfxColor(1.0f, 1.0f, 1.0f, 1.0f)
{
}

// FUNCTION: 0x0055BA50
void *GraphicsStructures::ObjectNodeMesh::LockVertexBuffer(void **decl, unsigned int *byte_size)
{
    ObjectNodeMeshBlueprint *bp = static_cast<ObjectNodeMeshBlueprint *>(blueprint);
    void **d = decl;
    MeshChunk *chunk = bp->boundingShape;
    if (d != 0)
    {
        *d = chunk->vertexElements;
    }
    unsigned int index = bp->meshIndex;
    Multithreading::SynchSafePointer<Mesh> sp(*owner->slot43()->Get()->GetMesh(index));
    if (byte_size)
    {
        *byte_size = sp.Get()->vertexByteSize;
    }
    void *buf = sp.Get()->deviceBuffer0;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    return mgr->GetCurrentDriver()->LockBuffer(buf, 0, 0, 0);
}

// From
// src/Rendering/0x0055BB30_GraphicsStructures_ObjectNodeMesh_LockIndexBuffer.cpp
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
    void *handle = mesh.Get()->deviceBuffer1;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    return mgr->GetCurrentDriver()->LockBuffer(handle, 0, 0, 1);
}

// FUNCTION: 0x0055BC10
void GraphicsStructures::ObjectNodeMesh::ReplaceMesh(void *resourceName)
{
    const ECBase::ECString &name = *static_cast<const ECBase::ECString *>(resourceName);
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
            MeshChunk *extra = *chunks.GetOrDefault(0);
            stream.stream = extraBuffer;
            stream.number = 1;
            stream.byteOffset = 0;
            stream.stride = extra->vertexSize;
            streams.push_back(stream);
            VertexElement *extraDeclaration = extra->vertexElements;
            VertexElement *baseDeclaration = base->vertexElements;
            void *elements = MergeVertexDeclarations(baseDeclaration, extraDeclaration);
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

void *GraphicsStructures::ObjectNodeMesh::GetName()
{
    return ObjectNode::GetName();
}

} // namespace GraphicsStructures
// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GraphicsStructures::ObjectNodeMesh::slot0F()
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
    return static_cast<Renderer::LightState *>(lightState1BC);
}

#pragma inline_depth(0)
void EmitSphereVoidPtrCtor(const void *center, const void *radius)
{
    Math::Sphere s(center, radius);
}

#pragma inline_depth()
