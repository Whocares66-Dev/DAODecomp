// The original translation unit of the object 0x0057CB20..0x0057CC30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

inline GraphicsStructures::IObjectNodeMesh::~IObjectNodeMesh()
{
}

extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{
extern unsigned short s_frameStamp; // 0x00BF8510 (a word: UpdateBonePalette 0x0055B180 reads it with movzx)

}

// This executable symbol takes its sphere receiver in ECX.
void TransformPositionInPlace();

inline Math::CollisionObject::~CollisionObject()
{
}

__forceinline Math::Sphere::~Sphere()
{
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

#include "GraphicsStructures/ObjectNodeVFXMesh.h"
#include "GraphicsStructures/ByteBuffer.h"
#include <string.h>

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

// From src/Rendering/0x0057CB20_GraphicsStructures_ObjectNodeMesh_Construct.cpp
// FUNCTION: 0x0057CB20
void *GraphicsStructures::ObjectNodeMesh::Construct(void *where, void *owner, void *blueprint)
{
    return new (where) ObjectNodeMesh(owner, blueprint);
}

#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/VertexStreamList.h"

template <> __declspec(nothrow) void std::vector<Renderer::VertexStreamEntry>::_Tidy();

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

namespace GraphicsStructures
{
// FUNCTION: 0x0057CB80
void *ObjectNodeVFXMesh::Construct(void *where, void *owner, void *blueprint)
{
    return new (where) ObjectNodeVFXMesh(owner, blueprint);
}

} // namespace GraphicsStructures

// FUNCTION: 0x0057CBE0
GraphicsStructures::ByteBuffer::ByteBuffer(size_t size)
{
    data = 0;
    count = size;
    if (size > 0)
    {
        void *p = ::operator new(size);
        if (p != 0)
        {
            memset(p, 0, size);
        }
        else
        {
            p = 0;
        }
        data = p;
    }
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
