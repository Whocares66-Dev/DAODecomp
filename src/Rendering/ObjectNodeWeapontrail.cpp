// The original translation unit of the object 0x005B0CB0..0x005B1E80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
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

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

#include <new>
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>
#include <xmmintrin.h>
#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/Object.h"
#include "Animation/AnimationManager.h"
#include <string.h>
#include "GraphicsStructures/VertexElement.h"
#include "Graphics/MaterialObjectManager.h"
#include "Renderer/VertexStreamList.h"

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

namespace GraphicsStructures
{
using namespace Graphics;

// FUNCTION: 0x005B0C60
unsigned ObjectNodeWeapontrailBlueprint::GetNodeSize()
{
    return 480;
}

// FUNCTION: 0x005B0C70
void ObjectNodeWeapontrail::RenderPasses(void *context, void *pass, void *index)
{
    if (enabled || fading)
    {
        materialInstance->RenderPasses(GetDrawBatch(), context, 1, static_cast<Graphics::MaterialPass *>(pass),
                                       reinterpret_cast<unsigned int>(index));
    }
}

// FUNCTION: 0x005B0CB0
bool ObjectNodeMesh::RemoveTextureParameter(void *name)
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
    int *ownBytes = size;
    int *sharedBytes = shared;
    *ownBytes = 0;
    *sharedBytes = 0;
    *ownBytes += sizeof(ObjectNodeWeapontrail);
    int own, other;
    if (drawBatch != 0)
    {
        static_cast<Graphics::Batch *volatile &>(drawBatch)->GetMemoryFootprint(&own, &other);
        *ownBytes += own;
        *sharedBytes += other;
    }
    ObjectNode::GetMemoryFootprint(&own, &other);
    *ownBytes += own;
    *sharedBytes += other;
}

// FUNCTION: 0x005B0D50
void ObjectNodeWeapontrail::CollectResourceFootprint(void *visitor)
{
    Graphics::MemoryFootprintTally *tally = static_cast<Graphics::MemoryFootprintTally *>(visitor);
    ObjectNode::CollectResourceFootprint(visitor);
    if (positionStream != 0)
    {
        positionStream->CollectResourceFootprint(tally);
    }
    if (attributeStream != 0)
    {
        attributeStream->CollectResourceFootprint(tally);
    }
    if (drawBatch != 0)
    {
        drawBatch->CollectResourceFootprint(tally);
    }
}

} // namespace GraphicsStructures

// From src/Core/0x005B0DB0_Vector3_Lerp.cpp
// FUNCTION: 0x005B0DB0
float *__cdecl Vector3::Lerp(float *out, float *a, float *b, float t)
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

namespace GraphicsStructures
{
// FUNCTION: 0x005B0E20
ObjectNodeWeapontrail::~ObjectNodeWeapontrail()
{
    ::operator delete(segments);
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    driver->DestroyStream(static_cast<D3DDriver::D3DVertexStream *volatile &>(positionStream));
    driver->DestroyStream(attributeStream);
}

// FUNCTION: 0x005B0EE0
float *ObjectNodeMesh::GetModelWorldMatrix()
{
    return reinterpret_cast<float *>(&objectWorldMatrix);
}

} // namespace GraphicsStructures

namespace Math
{
float __cdecl FastSqrt(float x);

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

// FUNCTION: 0x005B0F00
void *GraphicsStructures::ObjectNodeWeapontrail::GetName()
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
            StorePosition(static_cast<Vector4f *>(segments)[2 * i], base);
            StorePosition(static_cast<Vector4f *>(segments)[2 * i + 1], tip);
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
        Vector4f *history = static_cast<Vector4f *>(segments);
        if (fading)
        {
            fadeProgress += static_cast<float>(dt);
            StorePosition(history[0], base);
            StorePosition(static_cast<Vector4f *>(segments)[1], tip);
            previousRotation = rotation;
            for (int i = 1; i < segmentCount; ++i)
            {
                Vector4f *current = static_cast<Vector4f *>(segments) + 2 * i;
                Vector4f root, end;
                double retain = 1.0f - fadeProgress;
                __m128 keepRoot = ScaleXYZ(current[0], retain);
                root.v = _mm_add_ps(ScaleXYZ(current[-2], fadeProgress), keepRoot);
                __m128 keepEnd = ScaleXYZ(current[1], retain);
                end.v = _mm_add_ps(ScaleXYZ(current[-1], fadeProgress), keepEnd);
                current[0].v = root.v;
                static_cast<Vector4f *>(segments)[2 * i + 1].v = end.v;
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
                movement.v = _mm_sub_ps(base.v, history[0].v);
                Vector3::DivideScalar(&halfMovement, &movement, 2.0f);
                previousBase.v = history[0].v;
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
                axisBefore.v = _mm_sub_ps(history[1].v, previousBase.v);
                Vector4f unitBefore;
                Vector4f unitNow;
                Vector3 *currentDirection = Vector3::NormalizedOrXAxis(reinterpret_cast<Vector3 *>(&unitNow),
                                                                       reinterpret_cast<Vector3 *>(&axisNow));
                Vector3 *previousDirection = Vector3::NormalizedOrXAxis(reinterpret_cast<Vector3 *>(&unitBefore),
                                                                        reinterpret_cast<Vector3 *>(&axisBefore));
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
                    separation.v = _mm_sub_ps(Interpolate(history[0], base, fraction), halfMovement.v);
                    float phase = static_cast<float>(LengthXYZ(separation) * reciprocal * 3.1415927410125732 * 0.5);
                    float bend = static_cast<float>((cosf(phase) * radius * 0.5) * (0.5 * (alignment * -1.0) + 0.5));
                    Vector4f bendDirection;
                    Vector4f offset;
                    ScaleTrailOffset(offset,
                                     *Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&bendDirection),
                                                               &interpolated, (Vector3 *)&Vector3f::UnitZ()),
                                     bend);
                    Vector4f linearPoint;
                    const float *linearRoot = Vector3::Lerp(&linearPoint.x, &history[0].x, &base.x, fraction);
                    root.v = AddPositions(&offset, reinterpret_cast<const Vector4f *>(linearRoot));
                    Vector4f tipDirection;
                    const Vector3 *axis = (Vector3 *)&Vector3f::UnitZ();
                    float trailLength = length;
                    end.v = _mm_add_ps(ScaleXYZ(*Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&tipDirection),
                                                                          &interpolated, axis),
                                                trailLength),
                                       root.v);
                }
                else
                {
                    root.v = Interpolate(history[0], base, fraction);
                    end.v = Interpolate(history[1], tip, fraction);
                }
                StorePosition(static_cast<Vector4f *>(segments)[2 * i], root);
                StorePosition(static_cast<Vector4f *>(segments)[2 * i + 1], end);
            }
            StorePosition(static_cast<Vector4f *>(segments)[0], base);
            StorePosition(static_cast<Vector4f *>(segments)[1], tip);
            previousRotation = rotation;
        }
    }

    if (enabled || fading)
    {
        Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        void *dst = driver->LockBuffer(positionStream, 0, segmentCount * (2 * sizeof(Vector4f)), 1);
        memcpy(dst, segments, segmentCount * (2 * sizeof(Vector4f)));
        driver->UnlockBuffer(positionStream);
        drawBatch->SetElementCount(segmentCount * 2);
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x005B1820
void ObjectNodeWeapontrail::UpdateBonePalette()
{
    if (enabled == 0 && fading == 0)
    {
        return;
    }
    UpdateTrail();
}

// FUNCTION: 0x005B1840
void ObjectNodeWeapontrail::Render(void *context)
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
    int a;
    int b;
    *size = 0;
    *shared = 0;
    *size = *size + 0x180;
    int sizeWithFirstName = *size + name_138.size() * sizeof(wchar_t);
    *size = sizeWithFirstName;
    *size = sizeWithFirstName + name2.size() * sizeof(wchar_t);
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size = *size + a;
    *shared = *shared + b;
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
void *ObjectNodeWeapontrail_Construct(void *mem, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (mem) ObjectNodeWeapontrail(owner, blueprint);
}

} // namespace GraphicsStructures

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

    node->drawBatch = driver->CreateBatchWithPrimitive(&streams, 0, 1, 0, 0, decl, 1);
    owner->AddRenderableNode(&static_cast<Graphics::IRenderableNode &>(*node));
}

} // namespace

// FUNCTION: 0x005B1A60
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeWeapontrailBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint, int *driverArg)
{
    Graphics::GraphicsDriver *driver = reinterpret_cast<Graphics::GraphicsDriver *>(driverArg);
    ObjectNodeWeapontrail *node =
        static_cast<ObjectNodeWeapontrail *>(ObjectNodeWeapontrail_Construct(*cursor, owner, this));
    *cursor += sizeof(ObjectNodeWeapontrail);
    InitNode(owner, auxiliary, node, driver);

    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    delete node->materialInstance;
    node->materialInstance = static_cast<Graphics::MaterialObjectInstance *>(mgr->CreateInstance(&name2));
    node->length = length;

    unsigned count = children.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, driverArg);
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

float *GraphicsStructures::ObjectNodeWeapontrail::GetWorldMatrix()
{
    return reinterpret_cast<float *>(&worldMatrix);
}

void *GraphicsStructures::ObjectNodeWeapontrail::GetMaterialInstance()
{
    return materialInstance;
}

bool GraphicsStructures::ObjectNodeWeapontrail::RemoveTextureParameter(void *name)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(name);
    }
    return true;
}

float *GraphicsStructures::ObjectNodeWeapontrail::GetModelWorldMatrix()
{
    return reinterpret_cast<float *>(&objectWorldMatrix);
}

} // namespace GraphicsStructures
