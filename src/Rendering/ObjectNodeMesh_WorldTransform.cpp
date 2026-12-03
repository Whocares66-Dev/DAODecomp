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
#include "Stub.h"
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
#include "Math/Sphere.h"
#include "Renderer/RenderContext.h"
#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"
#include <new>
#include <xmmintrin.h>

extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{
extern unsigned short s_frameStamp; // 0x00BF8510 (a word: UpdateBonePalette 0x0055B180 reads it with movzx)
}

__forceinline Math::Sphere::Sphere(const void *point, const void *r) : center()
{
    const float *xyz = (const float *)point;
    center.x = xyz[0];
    center.y = xyz[1];
    center.z = xyz[2];
    radius = *(const float *)r;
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
// src/Rendering/0x0055A450_GraphicsStructures_ObjectNodeMesh_UpdateWorldTransform.cpp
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
    if (umbraBlock && GetMeshChunkFlag_0x1D0() && (obj = *reinterpret_cast<Umbra::Object **>(umbraBlock)))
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
// src/Rendering/0x0055AD80_GraphicsStructures_ObjectNodeMesh_BakeWorldPlacement.cpp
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

// 0x005C91F0: ECDynArray<T>::Begin (null when empty, else the first element),
// out of line and folded across element types; UpdateBonePalette calls it.
template <> inline __declspec(noinline) unsigned int *ECBase::ECDynArray<unsigned int>::Begin()
{
    if (!this->empty())
        return &this->front();
    return 0;
}
template <>
inline __declspec(noinline) GraphicsStructures::ObjectNode **ECBase::ECDynArray<
    GraphicsStructures::ObjectNode *>::Begin()
{
    if (!this->empty())
        return &this->front();
    return 0;
}







#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/VertexStreamList.h"

template __declspec(noinline) __declspec(nothrow) void std::vector<Renderer::VertexStreamEntry>::_Tidy();
template <> inline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

namespace GraphicsStructures
{
static __forceinline void SetMeshStream(Renderer::VertexStreamEntry &entry, unsigned offset, unsigned stride,
                                        unsigned number, void *buffer)
{
    entry.stream = buffer;
    entry.offset = number;
    entry.unk8 = offset;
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

unsigned int __cdecl GetVertexStride(VertexElement *elements);

} // namespace GraphicsStructures


#include "GraphicsStructures/MeshBuilderGFF.h"
#include "GraphicsStructures/MeshBuilderXML2.h"
#include "Resources.h"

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


// Folded with ObjectNodeTerrain::slot1E, 0x005B2450 (the annotation is on that one): the renderable table's slot
// forwards to the node's virtual.
bool GraphicsStructures::ObjectNodeMesh::slot1E()
{
    return IsWorldPlacementBaked();
}
