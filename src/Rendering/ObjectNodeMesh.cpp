// The original translation unit of the object 0x0057CB20..0x0057CC30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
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
#include "Math/Sphere.h"
#include "Renderer/RenderContext.h"
#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"
#include <new>
#include <xmmintrin.h>
#include "GraphicsStructures/ObjectNodeVFXMesh.h"
#include "GraphicsStructures/ByteBuffer.h"
#include <string.h>
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/MeshBuilderGFF.h"
#include "GraphicsStructures/MeshBuilderXML2.h"
#include "Resources.h"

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

template <> inline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

namespace GraphicsStructures
{

unsigned int __cdecl GetVertexStride(VertexElement *elements);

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

namespace GraphicsStructures
{
// FUNCTION: 0x0057CB80
void *ObjectNodeVFXMesh::Construct(void *where, void *owner, void *blueprint)
{
    return new (where) ObjectNodeVFXMesh(owner, blueprint);
}

} // namespace GraphicsStructures

// FUNCTION: 0x0057CBE0
GraphicsStructures::ByteBuffer::ByteBuffer(size_t size) : ByteArray(size)
{
}
