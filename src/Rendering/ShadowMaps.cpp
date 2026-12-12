// The original translation unit of the object 0x00451780..0x004557D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Math/AABB.h"
#include "Math/Vector3Normalized.h"
#include "Math/Sphere.h"
#include "Math/PointUA4f.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/ICameraInternal.h"
#include "Umbra/Camera.h"
#include "Umbra/Matrix4x4.h"
#include "Renderer/ShadowMaps.h"
#include "Umbra/ReferenceCount.h"
#include "ECMemory/Pools.h"
#include "SpeedTree.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/FBIAssignFloat32.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FrameBufferStage.h"
#include "Math/Plane.h"
#include "Renderer/IPartitionUmbraCommander.h"
#include "WideStringStream.h"
#include "Renderer/IUmbraRenderer.h"
#include "Renderer/FBIRunSemantic.h"

Renderer::IPartitionUmbraCommander *g_pIPartitionUmbraCommander;

extern int g_graphicsDetailLevel;

float g_shadowRangeOverrideSq = -1.0f;

extern ECBase::ECString g_emptyString;

namespace Renderer
{
void BindMainRenderTarget(unsigned char flag);

void AddClearedResource(FBRenderTargetResource *resource);

FrameBufferResource *CreateFrameBufferResource(const wchar_t *name, int kind);

namespace ShadowMaps
{
float s_blurWidth = 0.35f;

float Partition::s_boundsSmoothing = 0.35f;

float s_overrideReach = 15.0f;

float s_lightAngleLimit = 0.6f;

int s_nearPartitionIndex = -1;

int s_farPartitionIndex = -1;

int s_currentPartitionIndex = -1;

float s_cameraNear = 0.01f;

float s_cameraFar = 10000.0f;

float s_unusedArgument = 1.0f;

float s_farReachSquared = 900.0f;

float s_reachWhenOverridden = 15.0f;

int s_mapSize = 512;

int s_mapFormat = 9;

int s_mapFormatCopy = 9;

float s_splitBlendReach = 20.0f;

int s_detailLevel = 2;

__declspec(align(16)) float s_speedTreeLightDirection[4] = {0.0f, 0.0f, -1.0f, 1.0f};

Math::Vector4f s_lightDirection(0.0f, 0.0f, -1.0f, 0.0f);

// The 0x90 bytes the shadow shaders read (Graphics::ProvideBufferParameter usage 0x19): the near and far partitions'
// texture matrices (the far one's last element holds the near slice's depth span) and the near partition's end plane.
struct ShaderBuffer
{
    float nearTextureMatrix[16];  // +0x00
    float farTextureMatrix[16];   // +0x40
    unsigned int nearEndPlane[4]; // +0x80: the plane's x, y, z words and its distance
};

unsigned int s_frameStamp;

FBRenderTargetResource *s_temporaryTarget;

PartitionDescription *s_partitionDescriptions;

ICameraInternal *s_camera;

Partition *s_partitions;

FrameBufferEffect *s_effect;

int s_activePartitionCount;

int s_partitionCount;

unsigned int s_partitionMask;

unsigned int s_flags;

ShaderBuffer s_shaderBuffer;

} // namespace ShadowMaps

} // namespace Renderer

extern bool g_shadowPartitionActive;

extern Renderer::IUmbraRenderer *g_pUmbraRenderer;

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00ACE4D0 Renderer::ShadowMaps::`dynamic initializer for 's_lightViewMatrix''
Math::Matrix4x4f s_lightViewMatrix(Math::Matrix4x4f::GetIdentity()->m);

} // namespace ShadowMaps

} // namespace Renderer

static inline ECBase::ECString *EffectName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// FUNCTION: 0x00451790
void Renderer::ShadowMaps::Partition::SetUmbraCameraParameters(float *settings, PartitionDescription *desc)
{
    int size = desc->mapSize;
    umbraCamera->setParameters(size, size, 1, 1.0f, 1.0f);
}

namespace Renderer
{
namespace ShadowMaps
{
// StopPartition passes the active partition in ECX. The target binding itself
// uses global state.
// FUNCTION: 0x004517C0
void __fastcall RestoreTarget(Partition *)
{
    BindMainRenderTarget(0);
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x004517D0
bool Renderer::ShadowMaps::Partition::HasCasters() const
{
    return casterCount > 0 ? true : false;
}

// FUNCTION: 0x004517E0
void Renderer::ShadowMaps::Partition::SetCell(Umbra::Cell *cell)
{
    umbraCamera->setCell(cell);
}

// FUNCTION: 0x004517F0
void Renderer::ShadowMaps::Partition::Invalidate()
{
    previousBoundsValid = false;
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00451800
void SetEnabled(unsigned char enabled)
{
    if (enabled != 0)
    {
        s_flags = s_flags | 2;
        return;
    }
    s_flags = s_flags & 0xfffffffd;
}

// FUNCTION: 0x00451820
bool IsEnabled()
{
    unsigned char enabled = (unsigned char)((s_flags >> 1) & 1);
    return enabled;
}

// FUNCTION: 0x00451830
Partition *GetNearPartition()
{
    if (s_nearPartitionIndex != -1)
    {
        return s_partitions + s_nearPartitionIndex;
    }
    return 0;
}

// FUNCTION: 0x00451850
Partition *GetFarPartition()
{
    if (s_farPartitionIndex != -1)
    {
        return s_partitions + s_farPartitionIndex;
    }
    return 0;
}

// FUNCTION: 0x00451870
Partition *GetCurrentPartition()
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex != -1)
    {
        return s_partitions + s_currentPartitionIndex;
    }
    return 0;
}

// FUNCTION: 0x004518A0
unsigned int GetPartitionMask(int index)
{
    if (index != -1)
    {
        return 1u << index;
    }
    return 0xffffffff;
}

// FUNCTION: 0x004518C0
void GetFrameStamp(unsigned int *out)
{
    *out = 0;
    out[1] = s_frameStamp;
}

// FUNCTION: 0x004518E0
void BlurPartition(int index)
{
    if (g_graphicsDetailLevel >= 2 && index == 0 && (s_flags & 3) != 0)
    {
        FrameBufferStage *stage = s_partitions->blurStage;
        stage->RunOwnEvent();
    }
}

// FUNCTION: 0x00451910
void BindBackbuffer()
{
    if ((s_flags & 3) != 0)
    {
        BindMainRenderTarget(0);
    }
}

// FUNCTION: 0x00451930
void ReleaseCommander()
{
    if (g_pIPartitionUmbraCommander)
    {
        delete g_pIPartitionUmbraCommander;
        g_pIPartitionUmbraCommander = 0;
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x00451950 Vector3f::Vector3f

// FUNCTION: 0x00451960 Vector3f::UnitX

// FUNCTION: 0x00451990 Vector3::Magnitude
// All callers are in other units. Keep this copy of the header inline in the GOG unit.
extern __declspec(selectany) float (*const g_vector3MagnitudeEntry)(const Vector3 &) = &Vector3::Magnitude;

// FUNCTION: 0x004519D0
float __cdecl Math::Vector4f::Distance(const Vector4f &a, const Vector4f &b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    return sqrtf(s);
}

// FUNCTION: 0x00451A30
Vector3 Vector3::Normalized(const Vector3 &v)
{
    Vector3 out;
    NormalizeXYZ(&out, &v);
    return out;
}

// FUNCTION: 0x00451AF0
Vector3 *Vector3::Cross(Vector3 *out, const Vector3 *a, const Vector3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = b->y * a->x - b->x * a->y;
    return out;
}

// FUNCTION: 0x00451B30 Math::Matrix4x4f::operator=

// FUNCTION: 0x00451B60
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::Multiply(Matrix4x4f *out, Matrix4x4f *a, Matrix4x4f *b)
{
    for (int i = 0; i < 4; ++i)
    {
        const __m128 &input = a->row[i];
        __m128 &output = out->row[i];
        output = _mm_mul_ps(_mm_shuffle_ps(input, input, 0x00), b->row[0]);
        output = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(input, input, 0x55), b->row[1]), output);
        output = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(input, input, 0xaa), b->row[2]), output);
        output = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(input, input, 0xff), b->row[3]), output);
    }
    return out;
}

// FUNCTION: 0x00451C10 Math::AABB::AABB

// FUNCTION: 0x00451C60 Math::CollisionObject::~CollisionObject

// FUNCTION: 0x00451C70 Math::Sphere::~Sphere
// FUNCTION: 0x00451C80 Math::Sphere::`scalar deleting destructor'

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Math::CollisionObject::vf08()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Math::CollisionObject::vf04(void *)
{
}

// FUNCTION: 0x00451CA0 Math::Plane::~Plane

// FUNCTION: 0x00451D00
void Renderer::ShadowMaps::Partition::Reset()
{
    sliceStart = 0.0f;
    sliceEnd = 1.0f;
    projection = *Math::Matrix4x4f::GetIdentity();
    projectionView = *Math::Matrix4x4f::GetIdentity();
    textureMatrix = *Math::Matrix4x4f::GetIdentity();
    shadowTarget = 0;
    clearFilter = 0;
    previousBoundsValid = false;
    casterCount = 0;
}

// FUNCTION: 0x00451DB0
void Renderer::ShadowMaps::Partition::BuildFrustum(ICameraInternal *camera, float *value)
{
    Vector3f pos(0.0f, 0.0f, 0.0f);
    Vector3f up;
    Vector3f fwd(0.0f, 0.0f, 0.0f);
    Vector3f right(0.0f, 0.0f, 0.0f);

    float aspect = camera->GetAspectRatio();
    float halfTan = (float)tan((double)(float)(camera->GetFieldOfView() * 0.5));
    float nearHeight, nearWidth, farHeight, farWidth;
    nearHeight = halfTan * sliceStart;
    nearWidth = aspect * nearHeight;
    farHeight = halfTan * sliceEnd;
    farWidth = aspect * farHeight;

    camera->GetPosition(&pos.x);
    camera->GetForward(&fwd.x);
    camera->GetRight(&right.x);
    up = right.Cross(fwd);

    Vector3f nearCenter = pos + fwd.ScaledDirection(sliceStart);
    sliceCorners[0] = nearCenter + up * nearHeight - right * nearWidth;
    sliceCorners[1] = nearCenter + up * nearHeight + right * nearWidth;
    sliceCorners[2] = nearCenter - up * nearHeight + right * nearWidth;
    sliceCorners[3] = nearCenter - up * nearHeight - right * nearWidth;

    float farDistance = sliceEnd;
    Vector3f farCenter = pos + fwd * farDistance;
    sliceCorners[4] = farCenter + up * farHeight - right * farWidth;
    sliceCorners[5] = farCenter + up * farHeight + right * farWidth;
    sliceCorners[6] = farCenter - up * farHeight + right * farWidth;
    sliceCorners[7] = farCenter - up * farHeight - right * farWidth;

    Vector3f neg = -Vector3::Normalized(fwd);
    endPlane.SetFromNormalDistance(&neg, -farCenter.Dot(neg), true);

    float mid = (sliceEnd - sliceStart) * 0.5 + sliceStart;
    sliceCenter.v = (pos + fwd.ScaledDirection(mid)).simd;
}

namespace Math
{
// FUNCTION: 0x004522E0
inline __declspec(noinline) CollisionObject &CollisionObject::operator=(const CollisionObject &source)
{
    matrices[0] = source.matrices[0];
    matrices[1] = source.matrices[1];
    matrices[2] = source.matrices[2];
    matrices[3] = source.matrices[3];
    return *this;
}

} // namespace Math

// FUNCTION: 0x004523B0
void Renderer::ShadowMaps::Partition::BuildShadowMatrices()
{
    Math::Matrix4x4f m;
    projectionView = *Math::Matrix4x4f::Multiply(&m, &projection, &s_lightViewMatrix);

    float f = static_cast<float>(static_cast<unsigned int>(shadowTarget->width));
    float a = (float)(0.5 / f + 0.5);
    float d[16] = {0.5f, 0.0f, 0.0f, a, 0.0f, -0.5f, 0.0f, a, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};

    Math::Matrix4x4f r;
    textureMatrix = *Math::Matrix4x4f::Multiply(&r, &(m = d), &projectionView);
}

// FUNCTION: 0x004524D0
void __cdecl Math::Matrix4x4f::OrthographicOffCenter(float *out, float left, float right, float bottom, float top,
                                                     float zNear, float zFar)
{
    *reinterpret_cast<Matrix4x4f *>(out) = *GetIdentity();
    out[0] = (float)(2.0 / (right - left));
    out[5] = (float)(2.0 / (bottom - top));
    out[10] = (float)(1.0 / (zFar - zNear));
    out[3] = (-((left + right) / (right - left)));
    out[7] = (-((top + bottom) / (bottom - top)));
    out[11] = (-zNear / (zFar - zNear));
    out[15] = 1.0f;
}

#define PARTITION_MIN(a, b) ((a) < (b) ? (a) : (b))
#define PARTITION_MAX(a, b) ((a) > (b) ? (a) : (b))
#define PARTITION_MIN_FLOAT(a, b) ((float)PARTITION_MIN(a, b))
#define PARTITION_MAX_FLOAT(a, b) ((float)PARTITION_MAX(a, b))

// FUNCTION: 0x00452570
void Renderer::ShadowMaps::Partition::AddSphere(float *center, float radius)
{
    float v;
    v = center[0] - radius;
    casterBounds.min.x = PARTITION_MAX_FLOAT(PARTITION_MIN_FLOAT(casterBounds.min.x, v), sliceBounds.min.x);
    v = center[0] + radius;
    casterBounds.max.x = PARTITION_MIN_FLOAT(PARTITION_MAX_FLOAT(casterBounds.max.x, v), sliceBounds.max.x);
    v = center[1] - radius;
    casterBounds.min.y = PARTITION_MAX_FLOAT(PARTITION_MIN_FLOAT(casterBounds.min.y, v), sliceBounds.min.y);
    casterBounds.max.y =
        PARTITION_MIN_FLOAT(PARTITION_MAX_FLOAT(casterBounds.max.y, (float)(center[1] + radius)), sliceBounds.max.y);
    v = (double)radius + center[2];
    casterBounds.min.z =
        PARTITION_MIN_FLOAT(PARTITION_MAX_FLOAT(casterBounds.min.z, v), (float)(depthReach + sliceBounds.min.z));
    v = center[2] - radius;
    casterBounds.max.z = PARTITION_MAX_FLOAT(PARTITION_MIN_FLOAT(casterBounds.max.z, v), sliceBounds.max.z);
    Math::AABB *bounds = &casterBounds;
    bounds->min.x = PARTITION_MIN(bounds->min.x, bounds->max.x - 1.0f);
    bounds->max.x = PARTITION_MAX(bounds->max.x, bounds->min.x + 1.0f);
    bounds->min.y = PARTITION_MIN(bounds->min.y, bounds->max.y - 1.0f);
    bounds->max.y = PARTITION_MAX(bounds->max.y, bounds->min.y + 1.0f);
    bounds->min.z = PARTITION_MIN(bounds->min.z, bounds->min.z + 1.0f);
    bounds->max.z = PARTITION_MAX(bounds->max.z, bounds->max.z - 1.0f);
    ++casterCount;
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00452910
void ResetPartitions()
{
    if (s_partitions != 0)
    {
        unsigned int i = 0;
        if (i < static_cast<unsigned>(s_partitionCount))
        {
            do
            {
                s_partitions[i].Reset();
                ++i;
            } while (i < static_cast<unsigned>(s_partitionCount));
        }
    }
}

// FUNCTION: 0x00452960
void SetCamera(ICameraInternal *camera)
{
    static float s_cameraMoveThresholdSq = 25.0f;
    static float s_cameraTurnThresholdCos = 0.95f;
    static __m128 s_previousCameraPosition;
    static __m128 s_previousCameraForward;
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    s_camera = camera;
    s_camera->GetPosition(&pos.x);

    Math::Vector4f fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(pos.v, s_previousCameraPosition);
    s_camera->GetForward(&fwd.x);

    float dist = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
    const __m128 &previous = s_previousCameraForward;
    float dot = (previous.m128_f32[1] * fwd.y + previous.m128_f32[0] * fwd.x) + previous.m128_f32[2] * fwd.z;
    if (dist > s_cameraMoveThresholdSq || dot < s_cameraTurnThresholdCos)
    {
        s_partitions[0].Invalidate();
        s_partitions[1].Invalidate();
    }

    s_previousCameraPosition = pos.v;
    s_previousCameraForward = fwd.v;
    s_cameraNear = s_camera->GetNear();
    s_cameraFar = s_camera->GetFar();
}

// FUNCTION: 0x00452A90
void SetLightDirection(float *direction)
{
    Math::Vector4f out, in;
    in.x = direction[0];
    in.y = direction[1];
    in.z = direction[2];
    Math::Vector4f *n = Vector3::Normalized(&out, &in);
    float limit = s_lightAngleLimit;
    s_lightDirection.v = n->v;
    float angle = (float)acos((double)s_lightDirection.z);
    if (angle > limit)
    {
        s_lightDirection.z = -(float)cos((double)limit);
        n = Vector3::Normalized(&out, &s_lightDirection);
        s_lightDirection.v = n->v;
    }

    Math::Vector4f d;
    d.x = s_lightDirection.x;
    d.y = s_lightDirection.y;
    d.z = s_lightDirection.z;
    out.x = d.z * 0.0f - d.y * 0.0f;
    out.y = d.x * 0.0f - d.z;
    out.z = d.y - d.x * 0.0f;
    Vector3::Normalized(&in, &out);
    out.x = in.z * d.y - in.y * d.z;
    out.y = in.x * d.z - d.x * in.z;
    out.z = d.x * in.y - in.x * d.y;
    Math::Vector4f r;
    n = Vector3::Normalized(&r, &out);
    out.v = n->v;

    Math::Matrix4x4f::Row rows[4];
    rows[0].x = out.x;
    rows[0].y = out.y;
    rows[0].z = out.z;
    rows[0].w = 0.0f;
    rows[1].x = in.x;
    rows[1].y = in.y;
    rows[1].z = in.z;
    rows[1].w = 0.0f;
    rows[2].x = -d.x;
    rows[2].y = -d.y;
    rows[2].z = -d.z;
    rows[2].w = 0.0f;
    rows[3].x = 0.0f;
    rows[3].y = 0.0f;
    rows[3].z = 0.0f;
    rows[3].w = 1.0f;
    Math::Matrix4x4f temp;
    s_lightViewMatrix = temp = &rows[0].x;
}

// FUNCTION: 0x00452CB0
void ResetMatrices()
{
    Math::Matrix4x4f temp;
    const Math::Matrix4x4f *identity = Math::Matrix4x4f::GetIdentity();
    temp.row[0] = identity->row[0];
    temp.row[1] = identity->row[1];
    temp.row[2] = identity->row[2];
    float zero = 0.0f;
    temp.m22 = zero;
    temp.row[3] = identity->row[3];
    memcpy(s_shaderBuffer.nearTextureMatrix, &temp, sizeof(temp));
    memcpy(s_shaderBuffer.farTextureMatrix, &temp, sizeof(temp));
    if (g_shadowRangeOverrideSq > zero)
    {
        s_farReachSquared = g_shadowRangeOverrideSq;
        s_reachWhenOverridden = s_overrideReach;
    }
}

// FUNCTION: 0x00452D40
void StopPartition()
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex != -1)
    {
        RestoreTarget(s_partitions + s_currentPartitionIndex);
        s_flags = s_flags & 0xfffffff7;
        Partition *nearPartition = s_partitions + s_nearPartitionIndex;
        s_currentPartitionIndex = -1;
        memcpy(s_shaderBuffer.nearTextureMatrix, &nearPartition->textureMatrix,
               sizeof(s_shaderBuffer.nearTextureMatrix));
        memcpy(&s_shaderBuffer.nearEndPlane[0], &nearPartition->endPlane.normal.x, sizeof(unsigned int));
        memcpy(&s_shaderBuffer.nearEndPlane[1], &nearPartition->endPlane.normal.y, sizeof(unsigned int));
        memcpy(&s_shaderBuffer.nearEndPlane[2], &nearPartition->endPlane.normal.z, sizeof(unsigned int));
        unsigned int distance;
        memcpy(&distance, &nearPartition->endPlane.normal.w, sizeof(distance));
        Math::Matrix4x4f *farMatrix = &s_partitions[s_farPartitionIndex].textureMatrix;
        s_shaderBuffer.nearEndPlane[3] = distance;
        memcpy(s_shaderBuffer.farTextureMatrix, farMatrix, sizeof(*farMatrix));
        s_shaderBuffer.farTextureMatrix[15] = s_partitions[0].sliceEnd - s_partitions[1].sliceEnd;
        g_shadowPartitionActive = false;
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x00452E10
void Renderer::IPartitionUmbraCommander::EnsureInstance()
{
    if (g_pIPartitionUmbraCommander == 0)
    {
        g_pIPartitionUmbraCommander = new IPartitionUmbraCommander();
    }
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00452E90
void ResolveCasterVisibility(Partition *partition)
{
    if (g_pIPartitionUmbraCommander)
    {
        if (partition)
        {
            Umbra::Camera *camera = partition->umbraCamera;
            if (camera)
            {
                GetFrameStamp(&g_pIPartitionUmbraCommander->partitionMask);
                g_pIPartitionUmbraCommander->partition = partition;
                g_pIPartitionUmbraCommander->partitionMask = partition->partitionMask;
                camera->resolveVisibility(g_pIPartitionUmbraCommander, 1, 0.0f);
            }
        }
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x00452EF0
Math::Vector4f *Math::Vector4f::NormalizedW(const float *source)
{
    Math::Vector4f tmp(source[0], source[1], source[2], source[3]);
    tmp.NormalizeW();
    v = tmp.v;
    return this;
}

// FUNCTION: 0x00452F40
inline Math::AABB &Math::AABB::operator=(const Math::AABB &source)
{
    CollisionObject::operator=(source);
    min.v = source.min.v;
    max.v = source.max.v;
    center.v = source.center.v;
    return *this;
}

// FUNCTION: 0x00452F90
unsigned char Renderer::ShadowMaps::Partition::SetUpLightCamera(float *arg)
{
    struct CameraLocals
    {
        Math::Vector4f temp;
        int unused[3];
        float reach;
        Math::Matrix4x4f::Row light;
        Math::Matrix4x4f::Row up;
        union {
            __m128 center;
            unsigned int frustumStorage[sizeof(Umbra::Frustum) / sizeof(unsigned int)];
        };
        Umbra::Matrix4x4 m;
        Math::Vector4f nrm;
        Umbra::Matrix4x4 copy;
    } locals;
    Math::Vector4f &temp = locals.temp;
    __m128 &center = locals.center;
    Umbra::Matrix4x4 &m = locals.m;
    Umbra::Matrix4x4 &copy = locals.copy;
    Math::Vector4f &nrm = locals.nrm;
    Math::Matrix4x4f::Row &light = locals.light;
    light.x = s_lightDirection.x;
    light.y = s_lightDirection.y;
    light.z = s_lightDirection.z;
    locals.up.y = 0.0f;
    locals.up.z = 1.0f;
    float ad = fabsf(light.x * 0.0f + light.y * 0.0f + light.z);
    if ((double)ad - 1.0 < (double)0.001f)
    {
        locals.up.y = 1.0f;
        locals.up.z = 0.0f;
    }
    Math::Vector4f &dir = temp;
    dir.x = locals.up.z * light.y - light.z * locals.up.y;
    dir.y = light.z * 0.0f - light.x * locals.up.z;
    dir.z = locals.up.y * light.x - light.y * 0.0f;
    Vector3::Normalized(&nrm, &dir);

    center = sliceCenter.v;
    Math::Vector4f &diff = temp;
    diff.v = _mm_sub_ps(sliceCorners[4].simd, center);
    float len = sqrt((diff.x * diff.x + diff.y * diff.y) + diff.z * diff.z);
    locals.reach = len > 80.0f ? len : 80.0f;
    Math::Vector4f &scale = temp;
    scale.x = locals.reach * s_lightDirection.x;
    scale.y = locals.reach * s_lightDirection.y;
    scale.z = locals.reach * s_lightDirection.z;
    Math::Vector4f &pos = temp;
    pos.v = _mm_sub_ps(center, scale.v);

    m.row0.x = nrm.x;
    m.row0.y = nrm.y;
    m.row0.z = nrm.z;
    m.row0.w = 0.0f;
    m.row1.x = 0.0f;
    m.row1.y = locals.up.y;
    m.row1.z = locals.up.z;
    m.row1.w = 0.0f;
    m.row2.x = light.x;
    m.row2.y = light.y;
    m.row2.z = light.z;
    m.row2.w = 0.0f;
    m.row3.x = pos.x;
    m.row3.y = pos.y;
    m.row3.z = pos.z;
    m.row3.w = 1.0f;
    memcpy(&copy, &m, sizeof(m));
    umbraCamera->setCameraToCellMatrix(copy);
    new (locals.frustumStorage) Umbra::Frustum;
    Umbra::Frustum &fr = *reinterpret_cast<Umbra::Frustum *>(locals.frustumStorage);
    fr.left = -len;
    fr.right = len;
    fr.top = len;
    fr.bottom = -len;
    fr.nearPlane = 0.001f;
    fr.farPlane = locals.reach + locals.reach;
    fr.ortho = 1;
    umbraCamera->setFrustum(fr);
    ResolveCasterVisibility(this);
    return true;
}

#undef PARTITION_MIN_FLOAT
#undef PARTITION_MAX_FLOAT
#undef PARTITION_MIN
#undef PARTITION_MAX

static inline float RoundUp(float x)
{
    return ceil(x);
}

static inline float RoundDown(float x)
{
    return floor(x);
}

// FUNCTION: 0x00453240
void Renderer::ShadowMaps::Partition::FitProjection(float *params)
{
    clearFilter->Execute();
    if (previousBoundsValid)
    {
        float s = s_boundsSmoothing;
        {
            Math::Vector4f d;
            Math::Vector4f t;
            d.v = _mm_sub_ps(casterBounds.min.v, previousCasterBounds.min.v);
            t.x = d.x * s;
            t.y = d.y * s;
            t.z = d.z * s;
            _mm_store_ps(&casterBounds.min.x, _mm_add_ps(previousCasterBounds.min.v, t.v));
        }
        {
            Math::Vector4f d;
            Math::Vector4f t;
            d.v = _mm_sub_ps(casterBounds.max.v, previousCasterBounds.max.v);
            t.x = d.x * s;
            t.y = d.y * s;
            t.z = d.z * s;
            _mm_store_ps(&casterBounds.max.x, _mm_add_ps(previousCasterBounds.max.v, t.v));
        }
    }
    if (casterCount > 0)
    {
        float a = casterBounds.min.y;
        float b = RoundUp(casterBounds.max.y);
        float c = RoundUp(casterBounds.max.x);
        float d = casterBounds.min.z;
        float e = casterBounds.max.z;
        float f = RoundDown(a);
        float g = RoundDown(casterBounds.min.x);
        Math::Matrix4x4f::OrthographicOffCenter(projection.m, g, c, b, f, d, e);
    }
    else
    {
        projection = *Math::Matrix4x4f::GetIdentity();
    }
    previousCasterBounds = casterBounds;
    previousBoundsValid = HasCasters();
    BuildShadowMatrices();
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00453440
void StartPartition(unsigned int index)
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex == -1)
    {
        unsigned int first = (0u < index) ? index : 0u;
        unsigned int last = static_cast<unsigned>(s_activePartitionCount - 1);
        s_currentPartitionIndex = static_cast<int>(first < last ? first : last);
        s_partitions[s_currentPartitionIndex].FitProjection(&s_unusedArgument);
        s_flags = s_flags | 8;
        g_shadowPartitionActive = true;
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x004534A0
void Renderer::ShadowMaps::Partition::ComputeLightSpaceBounds()
{
    float minX = 1e33f, maxX = -1e33f, maxZ = -1e33f;
    float maxY = -1e33f, minZ = 1e33f, minY = 1e33f;
    for (int i = 0; i < 8; ++i)
    {
        const Vector3f &corner = sliceCorners[i];
        Math::Vector4f in(corner.x, corner.y, corner.z, 1.0f);
        Math::Vector4f out;
        float *r = Math::Matrix4x4f::MultiplyVector4(&out.x, s_lightViewMatrix.m, &in.x);
        Math::Vector4f v;
        v.x = r[0];
        v.y = r[1];
        v.z = r[2];
        v.w = r[3];
        v.NormalizeW();
        Math::Vector4f c;
        c.v = v.v;
        if (!(minX < c.x))
            minX = c.x;
        if (!(c.x < maxX))
            maxX = c.x;
        if (!(maxY > c.y))
            maxY = c.y;
        if (!(minY < c.y))
            minY = c.y;
        if (!(maxZ > c.z))
            maxZ = c.z;
        if (!(minZ < c.z))
            minZ = c.z;
    }
    Math::AABB &bounds = sliceBounds;
    bounds.min.x = minX;
    bounds.min.y = minY;
    bounds.min.z = maxZ;
    bounds.UpdateCenter();
    bounds.max.x = maxX;
    bounds.max.y = maxY;
    bounds.max.z = minZ;
    bounds.UpdateCenter();
    sliceWorldBounds = Math::AABB(sliceCorners, 8);
}

// FUNCTION: 0x00453680
void Renderer::ShadowMaps::Partition::BuildLightSpaceHull()
{
    ComputeLightSpaceBounds();
    float t = (sliceBounds.min.z - sliceBounds.max.z) * depthReachFactor;
    depthReach = fabsf(t);
    Math::AABB &cb = casterBounds;
    cb.min.x = 1e33f;
    cb.min.y = 1e33f;
    cb.min.z = -1e33f;
    cb.UpdateCenter();
    cb.max.x = -1e33f;
    cb.max.y = -1e33f;
    cb.max.z = 1e33f;
    cb.UpdateCenter();
}

// FUNCTION: 0x00453710
void Renderer::ShadowMaps::Partition::BeginFrame(ICameraInternal *camera)
{
    BuildFrustum(camera, &s_unusedArgument);
    BuildLightSpaceHull();
    casterCount = 0;
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00453740
void UpdateSplits(ICameraInternal *camera)
{
    float blend = s_camera->GetFloat138();
    float nearEnd = s_partitionDescriptions[0].range;
    float farEnd = sqrtf(s_farReachSquared);
    if (blend > 0.4f)
    {
        float increase = (s_splitBlendReach - nearEnd) * blend;
        nearEnd = nearEnd + increase;
        farEnd = farEnd + increase;
    }
    s_partitions[0].sliceStart = s_cameraNear;
    s_partitions[0].sliceEnd = nearEnd;
    s_partitions[1].sliceStart = nearEnd;
    s_partitions[1].sliceEnd =
        ((farEnd > nearEnd ? farEnd : nearEnd) < s_cameraFar) ? (farEnd > nearEnd ? farEnd : nearEnd) : s_cameraFar;
    s_partitions[0].BeginFrame(camera);
    s_partitions[1].BeginFrame(camera);
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x00453870
Renderer::ShadowMaps::Partition::~Partition()
{
    Reset();
    umbraCamera->release();
    umbraCamera = 0;
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00453900
void __cdecl Update(Graphics::ISceneInstance *scene, ICameraInternal *camera)
{
    static float s_speedTreeLightSwitch;
    if (s_flags & 0x10)
    {
        SetEnabled(1);
        s_flags = s_flags & 0xffffffef;
    }
    if (camera == 0 || !(s_flags & 1))
    {
        if (s_flags & 2)
        {
            return;
        }
    }
    else if (s_flags & 2)
    {
        s_flags = s_flags | 4;
        if (s_frameStamp < 50000)
        {
            s_frameStamp = s_frameStamp + 1;
        }
        else
        {
            s_frameStamp = 0;
        }
        SetCamera(camera);
        Math::Float4 direction;
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;
        direction.w = 1.0f;
        LightManagerDefault *mgr = static_cast<LightManagerDefault *>(scene->GetManager(1));
        if (mgr == 0 || !mgr->GetShadowDirection(&direction.x))
        {
            direction.x = 0.0f;
            direction.y = 0.0f;
            direction.z = -1.0f;
            direction.w = 0.0f;
        }
        float zero = 0.0f;
        if (s_speedTreeLightSwitch > zero)
        {
            direction.x = s_speedTreeLightDirection[0];
            direction.y = s_speedTreeLightDirection[1];
            direction.z = s_speedTreeLightDirection[2];
            direction.w = 0.0f;
            __declspec(align(16)) Math::VectorUA4f speedTreeDirection(-direction.x, -direction.y, -direction.z, 1.0f);
            SpeedTree::SetLightDirection(&speedTreeDirection.x);
        }
        SetLightDirection(&direction.x);
        UpdateSplits(camera);
        ResetMatrices();
        for (unsigned int i = 0; i < static_cast<unsigned>(s_activePartitionCount); ++i)
        {
            FBIAssignFloat32 *horizontal = s_partitions[i].horizontalBlurWidth;
            FBIAssignFloat32 *vertical = s_partitions[i].verticalBlurWidth;
            horizontal->value = s_blurWidth;
            vertical->value = s_blurWidth;
        }
        return;
    }
    if (s_flags & 4)
    {
        ResetMatrices();
        s_flags = s_flags & 0xfffffffb;
    }
}

// FUNCTION: 0x00453AB0
void Shutdown()
{
    if (s_flags & 1)
    {
        if (s_partitions != 0)
        {
            delete[] s_partitions;
        }
        s_partitions = 0;
        if (s_effect != 0)
        {
            delete s_effect;
        }
        s_effect = 0;
        s_temporaryTarget = 0;
        delete[] s_partitionDescriptions;
        s_partitionDescriptions = 0;
        ReleaseCommander();
        s_flags = s_flags & 0xfffffffe;
        s_partitionCount = 0;
        s_activePartitionCount = 0;
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x00453B40
Renderer::ShadowMaps::Partition::Partition()
    : projection(Math::Matrix4x4f::GetIdentity()->m), projectionView(Math::Matrix4x4f::GetIdentity()->m),
      textureMatrix(Math::Matrix4x4f::GetIdentity()->m), sliceStart(0), sliceEnd(1), partitionMask(0),
      partitionIndex(-1), previousBoundsValid(false), casterCount(0), umbraCamera(0), sliceCenter(0.0f, 0.0f, 0.0f),
      shadowTarget(0), clearFilter(0), blurStage(0), depthReachFactor(3), invisibleCasters(0)
{
    Umbra::Camera *cam = Umbra::Camera::create();
    umbraCamera = cam;
    cam->setBitMask(1);
}

// FUNCTION: 0x00453E20
bool Renderer::ShadowMaps::Partition::SetCellAndCamera(float *settings, Umbra::Cell *cell)
{
    SetCell(cell);
    invisibleCasters.Clear(false);
    SetUpLightCamera(settings);
    return true;
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00453E50
void CollectCasters(ECBase::ECDynArray<Graphics::IRenderableNode *> *out)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        Graphics::IRenderableNode **begin;
        Graphics::IRenderableNode **end;
        ECBase::ECDynArray<Graphics::IRenderableNode *> *casters = &s_partitions[i].invisibleCasters;
        casters->GetRange(&begin, &end);
        for (; begin < end; ++begin)
        {
            out->push_back(*begin);
        }
        casters->Clear(false);
    }
}

// FUNCTION: 0x00453F20
void UpdatePartitionCells(Umbra::Cell *cell)
{
    static int s_freezePartitionCells = 0;
    if (cell != 0 && s_freezePartitionCells == 0 && s_partitionCount == 2)
    {
        s_partitions[0].SetCellAndCamera(&s_unusedArgument, cell);
        s_partitions[1].SetCellAndCamera(&s_unusedArgument, cell);
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x00454470
Renderer::FrameBufferStage::FrameBufferStage(const ECBase::ECString &n, int e)
    : event(e), filtersDirty(false), filters(0)
{
    name = n;
}

// FUNCTION: 0x00454510
void Renderer::ShadowMaps::CreateBlurFilters()
{
    static float s_initialBlurWidth = 0.35f;
    if (s_partitions && s_effect && !s_temporaryTarget)
    {
        s_temporaryTarget = static_cast<FBRenderTargetResource *>(CreateFrameBufferResource(L"ISMTemporaryTarget", 0));
        s_temporaryTarget->width = s_mapSize;
        s_temporaryTarget->height = s_mapSize;
        s_temporaryTarget->SetFormat(s_mapFormat);
        if (s_temporaryTarget->Create())
        {
            s_effect->AddResource(s_temporaryTarget);
            for (unsigned i = 0; i < s_partitionCount; ++i)
            {
                s_partitions[i].blurStage = new FrameBufferStage(L"Filtering stage", 11);
                FrameBufferFilter *h =
                    new FrameBufferFilter(EffectName(L"Horizontal filter"), EffectName(L"GaussianBlur"));
                FrameBufferFilter *v =
                    new FrameBufferFilter(EffectName(L"Vertical filter"), EffectName(L"GaussianBlur"));
                if (!h->enabled || !v->enabled)
                {
                    delete h;
                    delete v;
                    delete s_partitions[i].blurStage;
                    s_partitions[i].blurStage = 0;
                }
                else
                {
                    s_partitions[i].horizontalBlurWidth = new FBIAssignFloat32(h, L"fBlurWidth", s_initialBlurWidth);
                    s_partitions[i].verticalBlurWidth = new FBIAssignFloat32(v, L"fBlurWidth", s_initialBlurWidth);
                    h->SetTextureParameter(EffectName(L"Decal0"), &s_partitions[i].shadowTarget->textureHandle);
                    h->AddInstruction(s_partitions[i].horizontalBlurWidth);
                    h->AddInstruction(new FBIAssignFloat32(
                        h, L"fWindowWidth",
                        static_cast<float>(static_cast<unsigned int>(s_partitionDescriptions[i].mapSize))));
                    h->AddInstruction(new FBIBindTarget(s_temporaryTarget, 0, 0));
                    h->AddInstruction(new FBIRunSemantic(h, h->FindSemantic(L"HBlurShadow"), s_temporaryTarget));
                    v->SetTextureParameter(EffectName(L"Decal0"), &s_temporaryTarget->textureHandle);
                    v->AddInstruction(s_partitions[i].verticalBlurWidth);
                    v->AddInstruction(new FBIAssignFloat32(
                        v, L"fWindowHeight",
                        static_cast<float>(static_cast<unsigned int>(s_partitionDescriptions[i].mapSize))));
                    v->AddInstruction(new FBIBindTarget(s_partitions[i].shadowTarget, 0, 0));
                    v->AddInstruction(
                        new FBIRunSemantic(v, v->FindSemantic(L"VBlurShadow"), s_partitions[i].shadowTarget));
                    s_partitions[i].blurStage->AddFilter(h);
                    s_partitions[i].blurStage->AddFilter(v);
                    s_effect->AddStage(s_partitions[i].blurStage);
                }
            }
        }
    }
}

// FUNCTION: 0x00454BD0
void Renderer::IPartitionUmbraCommander::MarkObjectInPartition(Graphics::IBaseObject *object)
{
        float radius;
        Math::Vector4f center(0.0f, 0.0f, 0.0f);

        GraphicsStructures::Object *renderable = static_cast<GraphicsStructures::Object *>(object);

        if (renderable->GetWorldBoundingSphere(&center, &radius))
        {
            bool any = false;
            ECBase::ECDynArray<Graphics::IRenderableNode *> *core = renderable->GetRenderableNodes();
            Graphics::IRenderableNode **begin;
            Graphics::IRenderableNode **end;
            core->GetRange(&begin, &end);
            Graphics::IRenderableNode **it = begin;
            if (it < end)
            {
                do
                {
                    Graphics::IRenderableNode *current = *it;
                    Graphics::IRenderableNode::Head *mark = &current->data;
                    if (!current->slot08() || ((*it)->flags & 0x400) != 0)
                    {
                        ShadowMaps::GetFrameStamp(&mark->partitionMask);
                    }
                    else
                    {
                        any = true;
                        if (mark->frameStamp != frameStamp)
                        {
                            mark->partitionMask = partitionMask;
                            mark->frameStamp = frameStamp;
                        }
                        else
                        {
                            mark->partitionMask |= partitionMask;
                        }
                        unsigned objectFlags = object->GetFlags();
                        if ((objectFlags & 0x20) != 0)
                        {
                            Graphics::IRenderableNode *node = *it;
                            node->SetRenderFlag(0x10000u, false);
                        }
                        else
                        {
                            Graphics::IRenderableNode *node = *it;
                            node->SetRenderFlag(0x10000, true);
                            Graphics::IRenderableNode *caster = *it;
                            partition->invisibleCasters.push_back(caster);
                        }
                        (*it)->stamp = -1;
                    }
                    ++it;
                } while (it < end);
            }
            if (any)
            {
                Math::Vector4f in(center.x, center.y, center.z, 1.0f);
                Math::Vector4f outv;
                float *transformed = Math::Matrix4x4f::MultiplyVector4(&outv.x, ShadowMaps::s_lightViewMatrix.m, &in.x);
                center.NormalizedW(transformed);
                partition->AddSphere(&center.x, radius);
            }
    }
}

// FUNCTION: 0x00454D70
void Renderer::IPartitionUmbraCommander::MarkNodeInPartition(Graphics::IRenderableNode *node,
                                                             Graphics::IBaseObject *bounds)
{
    Math::Vector4f v;
    Math::Vector4f vs;
    Math::Vector4f out;
    Math::Sphere sphere;
    Graphics::IRenderableNode *n = node;

    Graphics::IRenderableNode::Head *data = &n->data;
    if (n->GetWorldBoundingSphere(&sphere))
    {
        if (!(n->flags & 0x400))
        {
            if (n->slot08())
            {
                if (data->frameStamp != this->frameStamp)
                {
                    data->partitionMask = this->partitionMask;
                    data->frameStamp = this->frameStamp;
                }
                else
                {
                    data->partitionMask |= this->partitionMask;
                }
                vs.x = 0.0f;
                vs.y = 0.0f;
                vs.z = 0.0f;
                v.x = sphere.center.x;
                v.y = sphere.center.y;
                v.z = sphere.center.z;
                v.w = 1.0f;
                vs.NormalizedW(Math::Matrix4x4f::MultiplyVector4(&out.x, ShadowMaps::s_lightViewMatrix.m, &v.x));
                partition->AddSphere(&vs.x, sphere.radius);
                unsigned int b = bounds->GetFlags();
                unsigned int flags = n->flags;
                if (b & 0x20)
                {
                    n->flags = flags & 0xfffeffff;
                    if ((flags & 0xfffeffff) != flags)
                    {
                        n->SyncUmbraProperties(flags);
                        n->stamp = -1;
                        return;
                    }
                }
                else
                {
                    n->flags = flags | 0x10000;
                    if ((flags | 0x10000) != flags)
                    {
                        n->SyncUmbraProperties(flags);
                    }
                    Graphics::IRenderableNode *caster = node;
                    partition->invisibleCasters.push_back(caster);
                }
                n->stamp = -1;
            }
            else
            {
                ShadowMaps::GetFrameStamp(&data->partitionMask);
            }
        }
        else
        {
            ShadowMaps::GetFrameStamp(&data->partitionMask);
        }
    }
    else
    {
        ShadowMaps::GetFrameStamp(&data->partitionMask);
    }
}

// FUNCTION: 0x00454F20
WideStringStream *WideStringStream::WideIostreamClearAndWrite(const wchar_t *text)
{
    stream.clear();
    stream << text;
    return this;
}

namespace Renderer
{
namespace ShadowMaps
{
static inline void SetShadowWidth(FBRenderTargetResource *resource, int width)
{
    resource->width = width;
}

static inline void SetShadowHeight(FBRenderTargetResource *resource, int height)
{
    resource->height = height;
}

// FUNCTION: 0x00454F60
void CreateTargets()
{
    if (s_partitions != 0)
    {
        if (s_effect != 0)
        {
            delete s_effect;
            ResetPartitions();
        }
        ECBase::ECString name;
        s_effect = FrameBufferEffect::Create(L"ShadowMap effect");
        FrameBufferStage *stage = new FrameBufferStage(L"Binding filters", 11);
        s_effect->AddStage(stage);
        for (unsigned int i = 0; i < static_cast<unsigned>(s_partitionCount); ++i)
        {
            ECBase::ECString::Format(&name, L"ShadowTexture%d", i);
            const wchar_t *textureName = name.c_str();
            FBRenderTargetResource *resource =
                static_cast<FBRenderTargetResource *>(CreateFrameBufferResource(textureName, 0));
            SetShadowWidth(resource, s_partitionDescriptions[i].mapSize);
            SetShadowHeight(resource, s_partitionDescriptions[i].mapSize);
            resource->SetFormat(s_partitionDescriptions[i].format);
            resource->SetDepthFormat(0x1c);
            if (resource->Create())
            {
                s_effect->AddResource(resource);
                s_partitions[i].clearFilter = new FrameBufferFilter(EffectName(L"Binding filter"), &g_emptyString);
                s_partitions[i].shadowTarget = resource;
                FBIBindTarget *bind = new FBIBindTarget(resource, 0, 0);
                s_partitions[i].clearFilter->AddInstruction(bind);
                resource->SetAutoClear(&Math::PointUA4f::GetOne().x);
                resource->clearFlags = 3;
                stage->AddFilter(s_partitions[i].clearFilter);
            }
            s_partitions[i].partitionMask = GetPartitionMask(i);
            s_partitions[i].partitionIndex = i;
        }
        CreateBlurFilters();
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x004552A0
void Renderer::IPartitionUmbraCommander::command(unsigned int command)
{
    switch (command)
    {
    case 0x30: {
        const Umbra::Commander::Instance *inst = getInstance();
        UserPointer *up = static_cast<UserPointer *>(inst->getUserPointer());
        if (up->object)
        {
            const unsigned &flags = up->object->GetFlags();
            if ((flags & 0x100) != 0)
            {
                MarkObjectInPartition(up->object);
                return;
            }
        }
        if (up->node != 0)
        {
            GraphicsStructures::Object *o = static_cast<GraphicsStructures::Object *>(up->node->GetOwnerRenderable());
            if (o != 0)
            {
                Graphics::IBaseObject *bounds = static_cast<Graphics::IBaseObject *>(o);
                unsigned flags = bounds->GetFlags();
                if ((flags & 0x10000) != 0)
                {
                    MarkNodeInPartition(up->node, bounds);
                }
            }
        }
        return;
    }
    case 0x60: {
        const char *src = getTextMessage();
        wchar_t buf[254];
        mbstowcs(buf, src, 0xff);
        return;
    }
    case 0x62: {
        Vector3f pts[2];
        Math::Vector4f v4(0.0f, 0.0f, 0.0f, 0.0f);
        getLine3D(reinterpret_cast<Umbra::Vector3 &>(pts[0]), reinterpret_cast<Umbra::Vector3 &>(pts[1]),
                  reinterpret_cast<Umbra::Vector4 &>(v4));
        g_pUmbraRenderer->DrawLine(&pts[0], &pts[1], &v4);
        return;
    }
    }
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00455420
void SetPartitions(PartitionDescription *descs, unsigned int count)
{
    if (s_partitions != 0)
    {
        delete[] s_partitions;
        delete[] s_partitionDescriptions;
    }
    s_partitions = new Partition[count];
    s_partitionCount = count;
    s_activePartitionCount = count;
    s_partitionDescriptions = new PartitionDescription[count];
    unsigned int i = 0;
    if (0 < static_cast<unsigned>(s_partitionCount))
    {
        do
        {
            s_partitionDescriptions[i] = descs[i];
            s_partitions[i].SetUmbraCameraParameters(&s_unusedArgument, &s_partitionDescriptions[i]);
            ++i;
        } while (i < static_cast<unsigned>(s_partitionCount));
    }
    CreateTargets();
}

// FUNCTION: 0x00455580
void Create()
{
    if (FrameBufferEffects::s_started != 0 && (s_flags & 1) == 0)
    {
        switch (s_detailLevel)
        {
        case 3:
            s_mapSize = 0x400;
            break;
        case 1:
        case 2:
            s_mapSize = 0x200;
            break;
        case 0:
            s_flags = s_flags | 1;
            s_partitionCount = 0;
            s_activePartitionCount = 0;
            return;
        }
        D3DDriver::D3DGraphicsDriverManager *driverManager = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *driver = driverManager->GetCurrentDriver();
        Graphics::GraphicsCapabilitiesDriver *caps = driver->GetCapabilities();
        int format, nearFormat;
        switch (caps->vendor)
        {
        case 1:
            format = 0x20;
            nearFormat = 0x20;
            break;
        default:
            format = 9;
            nearFormat = 9;
        }
        int mapSize = s_mapSize;
        s_mapFormat = nearFormat;
        s_mapFormatCopy = format;
        PartitionDescription descs[2] = {{10.0f, mapSize, nearFormat}, {sqrtf(s_farReachSquared), mapSize, format}};
        SetPartitions(descs, 2);
        s_nearPartitionIndex = 0;
        s_farPartitionIndex = 1;
        IPartitionUmbraCommander::EnsureInstance();
        s_flags = s_flags | 5;
        AddClearedResource(s_partitions[0].shadowTarget);
        AddClearedResource(s_partitions[1].shadowTarget);
    }
    s_partitionMask = GetPartitionMask(1) | GetPartitionMask(0);
}

// FUNCTION: 0x004556E0
void SetDetailLevel(int level)
{
    if (s_flags & 1)
    {
        int prev = s_detailLevel;
        if (level == prev)
        {
            return;
        }
        s_detailLevel = level;
        switch (level)
        {
        case 1:
        case 2:
            if (prev == 1 || prev == 2)
            {
                break;
            }
            // Fall through.
        case 0:
        case 3:
            Shutdown();
            Create();
            break;
        default:
            break;
        }
        if (s_partitionDescriptions == 0)
        {
            return;
        }
        float ranges[8];
        ranges[0] = 0.0f;
        ranges[1] = 5.0f;
        ranges[2] = 7.0f;
        ranges[3] = 10.0f;
        ranges[4] = 0.0f;
        ranges[5] = 15.0f;
        ranges[6] = 20.0f;
        ranges[7] = 30.0f;
        s_partitionDescriptions[0].range = ranges[level];
        float reach = ranges[level + 4];
        s_partitionDescriptions[1].range = reach;
        s_farReachSquared = reach * reach;
        ResetMatrices();
    }
    else
    {
        s_detailLevel = level;
    }
}

} // namespace ShadowMaps

} // namespace Renderer
