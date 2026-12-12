// The original translation unit of the object 0x005B0CB0..0x005B1E80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "Graphics/IRenderableNode.h"
#include "ECBase/ECString.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "ECBase/ECDynArray.h"
#include "Math/Math.h"
#include <new>
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/Object.h"
#include "Animation/AnimationManager.h"
#include <string.h>
#include "GraphicsStructures/VertexElement.h"
#include "Graphics/MaterialObjectManager.h"
#include "Renderer/VertexStreamList.h"

namespace GraphicsStructures
{
using namespace Graphics;

// FUNCTION: 0x005B0C60
unsigned ObjectNodeWeapontrailBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodeWeapontrail);
}

// FUNCTION: 0x005B0C70
void ObjectNodeWeapontrail::RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass, unsigned int index)
{
    if (enabled || fading)
    {
        materialInstance->RenderPasses(GetDrawBatch(), context, 1, pass, index);
    }
}

// FUNCTION: 0x005B0CB0
bool ObjectNodeMesh::RemoveTextureParameter(ECBase::ECString *name)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(name);
    }
    return true;
}

// FUNCTION: 0x005B0CD0
void ObjectNodeWeapontrail::GetMemoryFootprint(int *size, int *shared)
{
    *size = 0;
    *shared = 0;
    *size += sizeof(ObjectNodeWeapontrail);
    int own, other;
    if (drawBatch != 0)
    {
        drawBatch->GetMemoryFootprint(&own, &other);
        *size += own;
        *shared += other;
    }
    ObjectNode::GetMemoryFootprint(&own, &other);
    *size += own;
    *shared += other;
}

// FUNCTION: 0x005B0D50
void ObjectNodeWeapontrail::CollectResourceFootprint(Graphics::MemoryFootprintTally *visitor)
{
    ObjectNode::CollectResourceFootprint(visitor);
    if (positionStream != 0)
    {
        positionStream->CollectResourceFootprint(visitor);
    }
    if (attributeStream != 0)
    {
        attributeStream->CollectResourceFootprint(visitor);
    }
    if (drawBatch != 0)
    {
        drawBatch->CollectResourceFootprint(visitor);
    }
}

} // namespace GraphicsStructures

// Only the result needs 16-byte alignment. The inputs supply x, y and z.
// FUNCTION: 0x005B0DB0
float *__cdecl Vector3::Lerp(float *out, float *a, float *b, float t)
{
    Math::Vector4f weightedB;
    Math::Vector4f weightedA;
    weightedB.x = b[0] * t;
    weightedB.y = b[1] * t;
    weightedB.z = b[2] * t;
    const float remaining = 1.0f - t;
    weightedA.x = a[0] * remaining;
    weightedA.y = a[1] * remaining;
    weightedA.z = a[2] * remaining;
    __m128 r = _mm_add_ps(_mm_load_ps(&weightedA.x), _mm_load_ps(&weightedB.x));
    _mm_store_ps(out, r);
    return out;
}

namespace GraphicsStructures
{
// FUNCTION: 0x005B0E20
ObjectNodeWeapontrail::~ObjectNodeWeapontrail()
{
    delete[] segments;
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    driver->DestroyStream(positionStream);
    driver->DestroyStream(attributeStream);
}

// FUNCTION: 0x005B0EE0
Math::Matrix4x4f *ObjectNodeMesh::GetModelWorldMatrix()
{
    return &objectWorldMatrix;
}

} // namespace GraphicsStructures

namespace
{
using GraphicsStructures::TrailSegment;
using Math::Vector4f;

// The math routines use the first three components of the aligned vectors.
inline const Vector3 *NormalizeDirection(Vector4f &out, const Vector4f &v)
{
    return Vector3::NormalizedOrXAxis(reinterpret_cast<Vector3 *>(&out), reinterpret_cast<const Vector3 *>(&v));
}

inline const Vector3 *TrailAxis()
{
    return reinterpret_cast<const Vector3 *>(&Vector3f::UnitZ());
}

inline void ScaleTrailOffset(Vector4f &offset, const Vector4f &direction, float bend)
{
    const float &x = direction.x, &y = direction.y, &z = direction.z;
    offset.x = x * bend;
    offset.y = y * bend;
    offset.z = z * bend;
}

inline __m128 AddPositions(const Vector4f *a, const Vector4f *b)
{
    return _mm_add_ps(a->v, b->v);
}

__forceinline void ShiftTrailHistory(TrailSegment *history, int steps, int retained)
{
    if (retained > 0)
        memmove(history + steps, history, retained * sizeof(TrailSegment));
}

__forceinline void TransformPoint(Vector4f &out, Math::Matrix4x4f &matrix, float z)
{
    Vector4f point(0.0f, 0.0f, z, 1.0f);
    Vector4f transformed;
    const Math::Vector4f *p = Math::Matrix4x4f::MultiplyVector4(&transformed, matrix, point);
    float scale = p->w != 0.0f ? 1.0f / p->w : 1.0f;
    float px = p->x, py = p->y, pz = p->z;
    out.x = px * scale;
    out.y = scale * py;
    out.z = scale * pz;
}

inline float LengthXYZ(const Vector4f &v)
{
    return Math::FastSqrt(v.y * v.y + v.x * v.x + v.z * v.z);
}

template <class V> inline __m128 ScaleXYZ(const V &direction, float s)
{
    Vector4f scaled(s * direction.x, s * direction.y, s * direction.z);
    return scaled.v;
}

inline void StorePosition(Vector3f &target, const Vector4f &v)
{
    // Each stream position holds three floats in a 16-byte slot.
    memcpy(&target.x, &v.x, sizeof(Vector3));
}

inline __m128 Interpolate(Vector3f &a, Vector4f &b, float fraction)
{
    Vector4f result;
    const float *p = Vector3::Lerp(&result.x, &a.x, &b.x, fraction);
    return _mm_load_ps(p);
}

} // namespace

// FUNCTION: 0x005B0F00
ECBase::ECString *GraphicsStructures::ObjectNodeWeapontrail::GetName()
{
    return ObjectNode::GetName();
}

// FUNCTION: 0x005B0F60
void GraphicsStructures::ObjectNodeWeapontrail::UpdateTrail()
{
    using Math::Vector4f;
    Vector4f basePoint, tipPoint;
    Vector4f &tip = tipPoint;
    Vector4f &base = basePoint;
    TransformPoint(base, worldMatrix, 0.0f);
    TransformPoint(tip, worldMatrix, length);
    Quaternion rotation = owner->GetOrientation();
    Object *object = owner;
    double dt =
        Animation::AnimationManager::Get()->GetFrameDelta((object->flags & 0x2000) == 0) * object->animationSpeed;

    if (resetPending)
    {
        for (int i = 0; i < segmentCount; ++i)
        {
            StorePosition(segments[i].start, base);
            StorePosition(segments[i].end, tip);
        }
        resetPending = false;
        previousRotation = rotation;
    }
    else
    {
        int steps = static_cast<int>(120.0 * dt);
        int count = segmentCount;
        // Limit the number of new samples to the available trail history.
        steps = count < (steps >= 0 ? steps : 0) ? count : (steps < 0 ? 0 : steps);
        TrailSegment *history = segments;
        if (fading)
        {
            fadeProgress += static_cast<float>(dt);
            StorePosition(history[0].start, base);
            StorePosition(segments[0].end, tip);
            previousRotation = rotation;
            for (int i = 1; i < segmentCount; ++i)
            {
                TrailSegment *current = &segments[i];
                Vector4f root, end;
                double retain = 1.0f - fadeProgress;
                __m128 keepRoot = ScaleXYZ(current->start, retain);
                root.v = _mm_add_ps(ScaleXYZ(current[-1].start, fadeProgress), keepRoot);
                __m128 keepEnd = ScaleXYZ(current->end, retain);
                end.v = _mm_add_ps(ScaleXYZ(current[-1].end, fadeProgress), keepEnd);
                current->start.simd = root.v;
                segments[i].end.simd = end.v;
            }
            if (fadeProgress >= 1.0f)
            {
                fading = false;
                fadeProgress = 0.0f;
            }
        }
        else
        {
            if (steps > 0)
            {
                const int retained = count - steps;
                if (retained >= 0)
                    ShiftTrailHistory(history, steps, count - steps);
            }

            float step = 1.0f / steps;
            float fraction = step;
            Vector4f previousBase;
            float radius;
            Quaternion interpolated(0, 0, 0, 1);
            Vector4f halfMovement;
            {
                Vector4f separation, movement;
                movement.v = _mm_sub_ps(base.v, history[0].start.simd);
                Vector3::DivideScalar(&halfMovement, &movement, 2.0f);
                previousBase.v = history[0].start.simd;
                separation.v = _mm_sub_ps(previousBase.v, halfMovement.v);
                radius = LengthXYZ(separation);
            }

            float estimate;
            _mm_store_ss(&estimate, _mm_rcp_ss(_mm_load_ss(&radius)));
            float reciprocal = static_cast<float>((2.0 - estimate * radius) * estimate);

            float alignment;
            {
                Vector4f axisBefore, axisNow;
                axisNow.v = _mm_sub_ps(tip.v, base.v);
                axisBefore.v = _mm_sub_ps(history[0].end.simd, previousBase.v);
                Vector4f unitBefore;
                Vector4f unitNow;
                const Vector3 *currentDirection = NormalizeDirection(unitNow, axisNow);
                const Vector3 *previousDirection = NormalizeDirection(unitBefore, axisBefore);
                alignment =
                    fabsf(previousDirection->y * currentDirection->y + previousDirection->x * currentDirection->x +
                          previousDirection->z * currentDirection->z);
            }

            for (int i = steps - 1; i > 0; --i, fraction += step)
            {
                Vector4f root, end;
                if (curved)
                {
                    Quaternion scratch;
                    interpolated = *Quaternion::Slerp(&scratch, &previousRotation, &rotation, fraction);
                    Vector4f separation;
                    separation.v = _mm_sub_ps(Interpolate(history[0].start, base, fraction), halfMovement.v);
                    float phase = static_cast<float>(LengthXYZ(separation) * reciprocal * 3.1415927410125732f * 0.5);
                    float bend = static_cast<float>((cosf(phase) * radius * 0.5) * (0.5 * (alignment * -1.0) + 0.5));
                    Vector4f bendDirection;
                    Vector4f offset;
                    ScaleTrailOffset(offset, *Quaternion::RotateVector(&bendDirection, &interpolated, TrailAxis()),
                                     bend);
                    Vector4f linearPoint;
                    const float *linearRoot = Vector3::Lerp(&linearPoint.x, &history[0].start.x, &base.x, fraction);
                    // Lerp returns the aligned linearPoint passed as its output.
                    root.v = AddPositions(&offset, reinterpret_cast<const Vector4f *>(linearRoot));
                    Vector4f tipDirection;
                    const Vector3 *axis = TrailAxis();
                    float trailLength = length;
                    end.v = _mm_add_ps(
                        ScaleXYZ(*Quaternion::RotateVector(&tipDirection, &interpolated, axis), trailLength), root.v);
                }
                else
                {
                    root.v = Interpolate(history[0].start, base, fraction);
                    end.v = Interpolate(history[0].end, tip, fraction);
                }
                StorePosition(segments[i].start, root);
                StorePosition(segments[i].end, end);
            }
            StorePosition(segments[0].start, base);
            StorePosition(segments[0].end, tip);
            previousRotation = rotation;
        }
    }

    if (enabled || fading)
    {
        Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        void *dst = driver->LockBuffer(positionStream, 0, segmentCount * sizeof(TrailSegment), 1);
        memcpy(dst, segments, segmentCount * sizeof(TrailSegment));
        driver->UnlockBuffer(positionStream);
        drawBatch->SetElementCount(segmentCount * 2);
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x005B1820
void ObjectNodeWeapontrail::UpdateBonePalette()
{
    if (!enabled && !fading)
    {
        return;
    }
    UpdateTrail();
}

// FUNCTION: 0x005B1840
void ObjectNodeWeapontrail::Render(Renderer::RenderContext *context)
{
    if (enabled || fading)
    {
        UpdateTrail();
        materialInstance->Render(drawBatch, context, 1);
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x005B18A0
void GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetMemoryFootprint(int *size, int *shared)
{
    int ownBytes, sharedBytes;
    *size = 0;
    *shared = 0;
    *size += sizeof(*this);
    *size += name_138.size() * sizeof(wchar_t);
    *size += name2.size() * sizeof(wchar_t);
    ObjectNodeBlueprint::GetMemoryFootprint(&ownBytes, &sharedBytes);
    *size += ownBytes;
    *shared += sharedBytes;
}

// FUNCTION: 0x005B1900
GraphicsStructures::ObjectNodeWeapontrail::ObjectNodeWeapontrail(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint), previousRotation(0.0f, 0.0f, 0.0f, 1.0f)
{
    enabled = false;
    resetPending = false;
    fadeProgress = 0.0f;
    fading = false;
}

namespace GraphicsStructures
{
// FUNCTION: 0x005B1A00
ObjectNodeWeapontrail *ObjectNodeWeapontrail_Construct(void *mem, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (mem) ObjectNodeWeapontrail(owner, blueprint);
}

} // namespace GraphicsStructures

namespace
{
struct TrailVertex
{
    D3DCOLOR color;
    float u;
    float v;
};

inline void SetElement(GraphicsStructures::VertexElement &element, int stream, int type, int usage, int offset)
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

    node->positionStream = driver->CreateVertexStream(0, node->segmentCount * sizeof(TrailSegment), 3, 1, false, false);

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
    node->attributeStream =
        driver->CreateVertexStream(verts, node->segmentCount * 2 * sizeof(TrailVertex), 2, 1, false, false);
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

    node->drawBatch = driver->CreateBatchWithPrimitive(&streams, 0, 1, 0, 0, decl, 1);
    owner->AddRenderableNode(node);
}

} // namespace

// FUNCTION: 0x005B1A60
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeWeapontrailBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *driver)
{
    ObjectNodeWeapontrail *node = ObjectNodeWeapontrail_Construct(*cursor, owner, this);
    *cursor += sizeof(ObjectNodeWeapontrail);
    InitNode(owner, auxiliary, node, driver);

    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    delete node->materialInstance;
    node->materialInstance = mgr->CreateInstance(&name2);
    node->length = length;

    unsigned count = children.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, driver);
        if (child != 0)
        {
            node->AddChild(child);
        }
    }

    BuildTrailGeometry(this, node, owner, driver);
    return node;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
IRenderable *GraphicsStructures::ObjectNodeWeapontrail::GetOwnerRenderable()
{
    return owner;
}

Graphics::IBaseObject *GraphicsStructures::ObjectNodeWeapontrail::GetOwnerObject()
{
    return owner;
}

Math::Matrix4x4f *GraphicsStructures::ObjectNodeWeapontrail::GetWorldMatrix()
{
    return &worldMatrix;
}

Graphics::MaterialObjectInstance *GraphicsStructures::ObjectNodeWeapontrail::GetMaterialInstance()
{
    return materialInstance;
}

bool GraphicsStructures::ObjectNodeWeapontrail::RemoveTextureParameter(ECBase::ECString *name)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(name);
    }
    return true;
}

Math::Matrix4x4f *GraphicsStructures::ObjectNodeWeapontrail::GetModelWorldMatrix()
{
    return &objectWorldMatrix;
}

} // namespace GraphicsStructures
