// The original translation unit of the object 0x005B0B80..0x005B0CB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/Dependency.h" // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"
#include <new>
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/Batch.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObjectInstance.h"

// FUNCTION: 0x005B0B80
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterTargetBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *blueprint, int *readerWord)
{
    ObjectNodeEmitterTarget *node =
        static_cast<ObjectNodeEmitterTarget *>(ObjectNodeEmitterTarget::Create(*cursor, owner, this));
    *cursor += sizeof(*node);
    InitNode(owner, auxiliary, node, readerWord);
    node->instantiated = true;
    owner->SetForceUpdate(true);
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ObjectNode *child =
            (*children.GetOrDefault(i))->Instantiate(cursor, auxiliary, owner, target, blueprint, readerWord);
        if (child != 0)
            node->AddChild(child);
    }
    return node;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
void GraphicsStructures::ObjectNodeEmitterTarget::GetMemoryFootprint(int *a, int *b)
{
    int *pa = a;
    int *pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNode::GetMemoryFootprint((int *)&a, (int *)&b);
    *pa += (int)a;
    *pb += (int)b;
}

} // namespace GraphicsStructures
// the exe folds this trivial body with bytes b812000000c3 (0x009C89F0)
int GraphicsStructures::ObjectNodeEmitterTarget::GetKind()
{
    return 18;
}

// FUNCTION: 0x005B0C60
unsigned GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetNodeSize()
{
    return 480;
}

namespace GraphicsStructures
{
// FUNCTION: 0x005B0C70
void ObjectNodeWeapontrail::RenderPasses(void *context, void *pass, void *index)
{
    if (enabled || fading)
    {
        materialInstance->RenderPasses(GetDrawBatch(), context, reinterpret_cast<void *>(1),
                                       static_cast<Graphics::MaterialPass *>(pass),
                                       reinterpret_cast<unsigned int>(index));
    }
}

} // namespace GraphicsStructures

#include "GraphicsStructures/VertexElement.h"
#include "Graphics/MaterialObjectManager.h"
#include "Math/Vector3f.h"
#include "Renderer/VertexStreamList.h"

namespace
{
struct TrailSegment
{
    Vector3f start;
    Vector3f end;
};

struct TrailVertex
{
    D3DCOLOR color;
    float u;
    float v;
};

__forceinline void SetElement(GraphicsStructures::VertexElement &element, int stream, int type, int usage, int offset)
{
    element.stream = stream;
    element.type = type;
    element.usage = usage;
    element.usageIndex = 0;
    element.offset = offset;
    element.method = D3DDECLMETHOD_DEFAULT;
}

// Builds the trail's vertex streams and draw batch and registers the node for
// rendering. Kept as an inline helper: inside it `node` is a parameter, so the
// compiler knows it cannot point at the local declaration array, which decides
// the instruction order before the segment allocation.
__forceinline void BuildTrailGeometry(const GraphicsStructures::ObjectNodeWeapontrailBlueprint *blueprint,
                                      GraphicsStructures::ObjectNodeWeapontrail *node,
                                      GraphicsStructures::Object *owner, Graphics::GraphicsDriver *driver)
{
    using namespace GraphicsStructures;
    VertexElement decl[4];
    SetElement(decl[0], 0, D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0);
    SetElement(decl[1], 1, D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0);
    SetElement(decl[2], 1, D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_TEXCOORD, sizeof(D3DCOLOR));
    decl[3].stream = -1;
    const unsigned segments = static_cast<unsigned>(blueprint->duration * 120.0);

    node->segmentCount = segments;
    node->segments = new TrailSegment[segments];

    node->positionStream = static_cast<D3DDriver::D3DVertexStream *>(
        driver->CreateVertexStream(0, node->segmentCount * sizeof(TrailSegment), 3, 1, false, false));

    TrailVertex *verts = static_cast<TrailVertex *>(::operator new(node->segmentCount * 2 * sizeof(TrailVertex)));
    for (int i = 0; i < node->segmentCount; ++i)
    {
        verts[i * 2].u = static_cast<float>(i) / (node->segmentCount - 1);
        verts[i * 2].color = 0xffffffff;
        verts[i * 2].v = 0.0f;
        verts[i * 2 + 1].u = static_cast<float>(i) / (node->segmentCount - 1);
        verts[i * 2 + 1].color = 0xffffffff;
        verts[i * 2 + 1].v = 1.0f;
    }
    node->attributeStream = static_cast<D3DDriver::D3DVertexStream *>(
        driver->CreateVertexStream(verts, node->segmentCount * 2 * sizeof(TrailVertex), 2, 1, false, false));
    ::operator delete(verts);

    Renderer::VertexStreamEntry positions;
    positions.stream = node->positionStream;
    positions.number = 0;
    positions.byteOffset = 0;
    positions.stride = sizeof(Vector3f);
    Renderer::VertexStreamEntry attributes;
    attributes.stream = node->attributeStream;
    attributes.number = 1;
    attributes.byteOffset = 0;
    attributes.stride = sizeof(TrailVertex);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(positions);
    streams.push_back(attributes);

    node->drawBatch = driver->CreateBatchWithPrimitive(&streams, 0, 1, 0, 0, reinterpret_cast<int>(decl), 1);
    owner->AddRenderableNode(&static_cast<Graphics::IRenderableNode &>(*node));
}

} // namespace

#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Animation/AnimationManager.h"
#include <math.h>
#include <string.h>

namespace Math
{
float __cdecl FastSqrt(float x);

}

// Same-TU visibility lets VC8 see that interpolation leaves the endpoints intact.
inline __declspec(noinline) float *__cdecl Vector3::Lerp(float *out, float *a, float *b, float t)
{
    __declspec(align(16)) float s1[4];
    __declspec(align(16)) float s2[4];
    s1[0] = b[0] * t;
    s1[1] = b[1] * t;
    s1[2] = b[2] * t;
    float omt = 1.0f - t;
    s2[0] = a[0] * omt;
    s2[1] = a[1] * omt;
    s2[2] = a[2] * omt;
    __m128 r = _mm_add_ps(_mm_load_ps(s2), _mm_load_ps(s1));
    _mm_store_ps(out, r);
    return out;
}

namespace
{
using Math::Vector4f;

__forceinline void ScaleTrailOffset(Vector4f &offset, const Vector3 &direction, float bend)
{
    const float &x = direction.x, &y = direction.y, &z = direction.z;
    offset.x = x * bend;
    offset.y = y * bend;
    offset.z = z * bend;
}

__forceinline __m128 AddPositions(const Vector4f *a, const Vector4f *b)
{
    return _mm_add_ps(a->v, b->v);
}

__forceinline void ShiftTrailHistory(Vector4f *history, int steps, int retained)
{
    if (retained > 0)
        memmove(history + steps * 2, history, retained * 2 * sizeof(Vector4f));
}

__forceinline void TransformPoint(Vector4f &out, Math::Matrix4x4f &matrix, float z)
{
    Vector4f point(0.0f, 0.0f, z, 1.0f);
    Vector4f transformed;
    const float *p = Math::Matrix4x4f::MultiplyVector4(&transformed.x, matrix.m, &point.x);
    float scale = p[3] != 0.0f ? 1.0f / p[3] : 1.0f;
    float px = p[0], py = p[1], pz = p[2];
    out.x = px * scale;
    out.y = scale * py;
    out.z = scale * pz;
}

__forceinline float LengthXYZ(const Vector4f &v)
{
    return Math::FastSqrt(v.y * v.y + v.x * v.x + v.z * v.z);
}

template <class V> __forceinline __m128 ScaleXYZ(const V &direction, float s)
{
    Vector4f scaled(s * direction.x, s * direction.y, s * direction.z);
    return scaled.v;
}

__forceinline void StorePosition(Vector4f &target, const Vector4f &v)
{
    // Each stream position holds three floats in a 16-byte slot.
    memcpy(&target.x, &v.x, sizeof(Vector3));
}

__forceinline __m128 Interpolate(Vector4f &a, Vector4f &b, float fraction)
{
    Vector4f result;
    const float *p = Vector3::Lerp(&result.x, &a.x, &b.x, fraction);
    return _mm_load_ps(p);
}
} // namespace
