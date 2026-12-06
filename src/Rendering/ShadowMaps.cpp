// The original translation unit of the object 0x00451780..0x004557D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "Renderer/ShadowMaps/Partition.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/ICameraInternal.h"
#include "Umbra/Camera.h"
#include "Umbra/Matrix4x4.h"
#include "Renderer/ShadowMaps.h"
#include "Umbra/ReferenceCount.h"
#include <math.h>
#include <new>
#include <stddef.h>
#include <xmmintrin.h>

namespace Renderer
{
namespace ShadowMaps
{
extern Math::Matrix4x4f s_lightViewMatrix;

extern Math::Vector4f s_lightDirection;

extern float s_unusedArgument;

} // namespace ShadowMaps

} // namespace Renderer

__forceinline static void CopyMatrixRows(float *__restrict dst, float *__restrict src)
{
    *(__m128 *)&dst[0] = *(__m128 *)&src[0];
    *(__m128 *)&dst[4] = *(__m128 *)&src[4];
    *(__m128 *)&dst[8] = *(__m128 *)&src[8];
    *(__m128 *)&dst[12] = *(__m128 *)&src[12];
}

static __forceinline void CopyBounds(Math::AABB &dest, Math::AABB *world)
{
    dest.CollisionObject::operator=(*world);
    *(__m128 *)&dest.min = *(const __m128 *)&world->min;
    *(__m128 *)&dest.max = *(const __m128 *)&world->max;
    *(__m128 *)&dest.center = *(const __m128 *)&world->center;
}

inline Math::Plane::~Plane()
{
}

#include "MapWithDescriptor.h"
#include "LocString.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/FBIAssignFloat32.h"
#include "Graphics/ISceneInstance.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Math/Matrix4x4f.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/IPartitionUmbraCommander.h"
#include "WideStringStream.h"
#include <string.h>

namespace Renderer
{
namespace ShadowMaps
{
void __fastcall RestoreTarget(Partition *);

}

} // namespace Renderer

Renderer::IPartitionUmbraCommander *g_pIPartitionUmbraCommander;

extern int g_graphicsDetailLevel;

bool g_shadowPartitionActive;

extern float g_shadowRangeOverrideSq;

extern ECBase::ECString g_emptyString;

namespace SpeedTree
{
void __cdecl SetLightDirection(const float *direction);

}

namespace Renderer
{
void BindMainRenderTarget(unsigned char flag);

void AddClearedResource(void *resource);

FrameBufferResource *CreateFrameBufferResource(const wchar_t *name, int kind);

namespace ShadowMaps
{
unsigned int s_flags;

int s_nearPartitionIndex = -1;

int s_farPartitionIndex = -1;

__declspec(align(16)) int s_currentPartitionIndex = -1;

unsigned int s_frameStamp;

int s_partitionCount;

int s_activePartitionCount;

int s_detailLevel = 2;

int s_mapSize = 512;

extern int s_mapFormat;

int s_mapFormatCopy = 9;

unsigned int s_partitionMask;

float s_cameraNear = 0.01f;

float s_cameraFar = 10000.0f;

__declspec(align(16)) float s_unusedArgument = 1.0f;

float s_farReachSquared = 900.0f;

extern float s_overrideReach;

float s_reachWhenOverridden = 15.0f;

float s_splitBlendReach = 20.0f;

Math::Vector4f s_lightDirection(0.0f, 0.0f, -1.0f, 0.0f);

// The 0x90 bytes the shadow shaders read (Graphics::ProvideBufferParameter usage 0x19): the near and far partitions'
// texture matrices (the far one's last element holds the near slice's depth span) and the near partition's end plane.
struct ShaderBuffer
{
    Math::Matrix4x4f nearTextureMatrix; // +0x00
    Math::Matrix4x4f farTextureMatrix;  // +0x40
    unsigned int nearEndPlane[4];       // +0x80: the plane's x, y, z words and its distance
};

ShaderBuffer s_shaderBuffer;

ICameraInternal *s_camera;

Partition *s_partitions;

PartitionDescription *s_partitionDescriptions;

FrameBufferEffect *s_effect;

extern FBRenderTargetResource *s_temporaryTarget;

} // namespace ShadowMaps

} // namespace Renderer

#include "Math/AABB.h"

namespace Math
{
struct __declspec(align(16)) Matrix4x4fOut
{
    float f[16];
};

} // namespace Math

namespace Geometry
{
bool __cdecl ClipSegmentToAABB(float *a, float *b, float *mn, float *mx, void *hit, int unk);

}

#include "Endian.h"
#include "Math/Vector3f.h"

__declspec(align(16)) extern const float g_zeroMatrix4x4[16];

// The original object 0x004D3360..0x004D4210 (tools/tu_map.py;
// dev/2026-11-24-tu-restore-2.md): Math::Matrix4x4f members with Gff4's two
// matrix byte-swappers, in the exe's order. Its STL COMDATs
// (basic_ostream::flush, sentry) come from the headers.

// Take the address of the header's inline copy assignment to emit its COMDAT.
typedef Math::Matrix4x4f &(Math::Matrix4x4f::*MatrixCopyAssignment)(const Math::Matrix4x4f &);

#include "Math/Vector4f.h"
// These legacy headers each declare their own vector facade.
#include "Math/Sphere.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderable.h"
#include "Renderer/IUmbraRenderer.h"

// not <new>'s placement operator (throw()): the original's construction is
// under exception handling
inline void *operator new(unsigned int, void *p, int)
{
    return p;
}

// Word storage avoids treating the header's opaque character padding as a
// buffer.
template <class T> struct __declspec(align(16)) InPlace
{
    unsigned words[sizeof(T) / sizeof(unsigned)];
    __forceinline InPlace()
    {
        new (words, 0) T;
    }
    __forceinline ~InPlace()
    {
        ((T *)words)->T::~T();
    }
    __forceinline T &get()
    {
        return *(T *)words;
    }
};

extern Renderer::IPartitionUmbraCommander *g_pIPartitionUmbraCommander;

namespace Renderer
{
namespace ShadowMaps
{
void __cdecl GetFrameStamp(int *out);

}

} // namespace Renderer

extern "C" void _ReadWriteBarrier();

extern Renderer::IUmbraRenderer *g_pUmbraRenderer;

extern "C" size_t mbstowcs(wchar_t *dst, const char *src, size_t n);

namespace
{
typedef Renderer::IPartitionUmbraCommander StdLayoutClass0;

typedef char StdOffset0_partition[offsetof(StdLayoutClass0, partition) == 0x8 ? 1 : -1];

typedef char StdOffset0_partitionMask[offsetof(StdLayoutClass0, partitionMask) == 0xC ? 1 : -1];

typedef char StdOffset0_frameStamp[offsetof(StdLayoutClass0, frameStamp) == 0x10 ? 1 : -1];

} // namespace

#include <limits>

extern void _invalid_parameter_noinfo();

#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/ThreadManager.h"
#include "ECBase/ECString.h"
#include "IntLimits.h"
#include "Gff4/StructReader.h"
#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBIRunSemantic.h"

namespace ECMemory
{
unsigned int GetCurrentPoolId();

}

// The legacy signature uses an opaque global type. The implementation uses the engine class.
class ObjectNode;

namespace GraphicsStructures
{
bool __stdcall ReadNodeBoundingBox(Gff4::StructReader *reader, Multithreading::SynchSafePointer< ::ObjectNode> nodePtr);

}

#pragma auto_inline(on)

namespace Renderer
{
namespace ShadowMaps
{
extern Partition *s_partitions;

extern int s_partitionCount;

extern FrameBufferEffect *s_effect;

FBRenderTargetResource *s_temporaryTarget;

extern int s_mapSize;

int s_mapFormat = 9;

extern PartitionDescription *s_partitionDescriptions;

// FUNCTION: 0x00ACE4D0 Renderer::ShadowMaps::`dynamic initializer for 's_lightViewMatrix''
Math::Matrix4x4f s_lightViewMatrix(static_cast<const float *>(Math::Matrix4x4f::GetIdentity()));

} // namespace ShadowMaps

} // namespace Renderer

static __forceinline ECBase::ECString *EffectName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// FUNCTION: 0x00451790
void Renderer::ShadowMaps::Partition::SetUmbraCameraParameters(void *settings, void *desc)
{
    int size = static_cast<PartitionDescription *>(desc)->mapSize;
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
void Renderer::ShadowMaps::Partition::SetCell(void *cell)
{
    umbraCamera->setCell(static_cast<Umbra::Cell *>(cell));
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
void *GetNearPartition()
{
    if (s_nearPartitionIndex != -1)
    {
        return s_partitions + s_nearPartitionIndex;
    }
    return 0;
}

// FUNCTION: 0x00451850
void *GetFarPartition()
{
    if (s_farPartitionIndex != -1)
    {
        return s_partitions + s_farPartitionIndex;
    }
    return 0;
}

// FUNCTION: 0x00451870
void *GetCurrentPartition()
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
void GetFrameStamp(int *out)
{
    *out = 0;
    out[1] = s_frameStamp;
}

// FUNCTION: 0x004518E0
void BlurPartition(int index)
{
    if (g_graphicsDetailLevel >= 2 && index == 0 && (s_flags & 3) != 0)
    {
        FrameBufferStage *stage = static_cast<FrameBufferStage *>(s_partitions->blurStage);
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

// From src/Core/0x00451990_Vector3_Magnitude.cpp
// FUNCTION: 0x00451990
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// From src/Core/0x004519D0_Math_Vector4f_Distance.cpp
// FUNCTION: 0x004519D0
inline __declspec(noinline) float __cdecl Math::Vector4f::Distance(const Vector4f &a, const Vector4f &b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    return sqrtf(s);
}

// Every exe caller of these two is in another object and calls them out of line; this unit has no user, yet the
// linker kept its copies (header-inline bodies its callers see: GrowBoundsByInstance differs without one).
extern __declspec(selectany) float (*const g_vector3MagnitudeEntry)(const Vector3 &) = &Vector3::Magnitude;
extern __declspec(selectany) float(__cdecl *const g_vector4fDistanceEntry)(
    const Math::Vector4f &, const Math::Vector4f &) = &Math::Vector4f::Distance;

// FUNCTION: 0x00451A30
Vector3 Vector3::Normalized(const Vector3 &v)
{
    Vector3 out;
    float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq <= 0.000001f)
    {
        const Vector3f *u = &Vector3f::UnitX();
        out.x = u->x;
        out.y = u->y;
        out.z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out.x = v.x * r;
    out.y = v.y * r;
    out.z = v.z * r;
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

// From src/Core/0x00451B60_Math_Matrix4x4f_Multiply.cpp
// FUNCTION: 0x00451B60
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::Multiply(Matrix4x4f *out, Matrix4x4f *a, Matrix4x4f *b)
{
    int d = (int)out - (int)a;
    const __m128 *pa = (const __m128 *)a;
    const __m128 *pb = (const __m128 *)b;
    for (int i = 0; i < 4; ++i)
    {
        __m128 *po = (__m128 *)((char *)out + ((char *)pa - (char *)a));
        *po = _mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x00), pb[0]);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x55), pb[1]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xaa), pb[2]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xff), pb[3]), *po);
        pa = pa + 1;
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
    CopyMatrixRows(projection.m, (float *)Math::Matrix4x4f::GetIdentity());
    CopyMatrixRows(projectionView.m, (float *)Math::Matrix4x4f::GetIdentity());
    CopyMatrixRows(textureMatrix.m, (float *)Math::Matrix4x4f::GetIdentity());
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

#pragma inline_depth(0)

void DestroyCollisionObject(Math::CollisionObject *object);

#pragma inline_depth()

// From src/Core/0x004522E0_Math_CollisionObject_operator.cpp

namespace Math
{
// FUNCTION: 0x004522E0
inline __declspec(noinline) CollisionObject &CollisionObject::operator=(const CollisionObject &source)
{
    const CollisionObject *src = &source;
    __m128 *m = (__m128 *)matrices;
    __m128 *sm = (__m128 *)src->matrices;
    m[0] = sm[0];
    m[1] = sm[1];
    m[2] = sm[2];
    m[3] = sm[3];
    m[4] = sm[4];
    m[5] = sm[5];
    m[6] = sm[6];
    m[7] = sm[7];
    m[8] = sm[8];
    m[9] = sm[9];
    m[10] = sm[10];
    m[11] = sm[11];
    m[12] = sm[12];
    m[13] = sm[13];
    m[14] = sm[14];
    m[15] = sm[15];
    return *this;
}

} // namespace Math

// FUNCTION: 0x004523B0
void Renderer::ShadowMaps::Partition::BuildShadowMatrices()
{
    Math::Matrix4x4f m;
    Math::Matrix4x4f *p = Math::Matrix4x4f::Multiply(&m, &projection, &s_lightViewMatrix);
    Math::Matrix4x4f *pv = &projectionView;
    *(__m128 *)&pv->m[0] = *(__m128 *)&p->m[0];
    *(__m128 *)&pv->m[4] = *(__m128 *)&p->m[4];
    *(__m128 *)&pv->m[8] = *(__m128 *)&p->m[8];
    *(__m128 *)&pv->m[12] = *(__m128 *)&p->m[12];

    float f = (float)static_cast<unsigned int>(shadowTarget->width);
    float a = (float)(0.5 / f + 0.5);
    float d[16] = {0.5f, 0.0f, 0.0f, a, 0.0f, -0.5f, 0.0f, a, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};

    Math::Matrix4x4f r;
    p = Math::Matrix4x4f::Multiply(&r, &m.operator=(d), pv);
    *(__m128 *)&textureMatrix.m[0] = *(__m128 *)&p->m[0];
    *(__m128 *)&textureMatrix.m[4] = *(__m128 *)&p->m[4];
    *(__m128 *)&textureMatrix.m[8] = *(__m128 *)&p->m[8];
    *(__m128 *)&textureMatrix.m[12] = *(__m128 *)&p->m[12];
}

// From src/Core/0x004524D0_Math_Matrix4x4f_OrthographicOffCenter.cpp
// FUNCTION: 0x004524D0
void __cdecl Math::Matrix4x4f::OrthographicOffCenter(float *out, float left, float right, float bottom, float top,
                                                     float zNear, float zFar)
{
    float *id = (float *)GetIdentity();
    *(__m128 *)&out[0] = *(__m128 *)&id[0];
    *(__m128 *)&out[4] = *(__m128 *)&id[4];
    *(__m128 *)&out[8] = *(__m128 *)&id[8];
    *(__m128 *)&out[12] = *(__m128 *)&id[12];
    out[0] = (float)(2.0 / (right - left));
    out[5] = (float)(2.0 / (bottom - top));
    out[10] = (float)(1.0 / (zFar - zNear));
    out[3] = (float)-((left + right) / (right - left));
    out[7] = (float)-((top + bottom) / (bottom - top));
    out[11] = (float)(-zNear / (zFar - zNear));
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
    (volatile float &)casterBounds.min.x =
        PARTITION_MAX_FLOAT(PARTITION_MIN_FLOAT(casterBounds.min.x, v), sliceBounds.min.x);
    v = center[0] + radius;
    (volatile float &)casterBounds.max.x =
        PARTITION_MIN_FLOAT(PARTITION_MAX_FLOAT(casterBounds.max.x, v), sliceBounds.max.x);
    v = center[1] - radius;
    (volatile float &)casterBounds.min.y =
        PARTITION_MAX_FLOAT(PARTITION_MIN_FLOAT(casterBounds.min.y, v), sliceBounds.min.y);
    (volatile float &)casterBounds.max.y =
        PARTITION_MIN_FLOAT(PARTITION_MAX_FLOAT(casterBounds.max.y, (float)(center[1] + radius)), sliceBounds.max.y);
    v = (double)radius + center[2];
    (volatile float &)casterBounds.min.z =
        PARTITION_MIN_FLOAT(PARTITION_MAX_FLOAT(casterBounds.min.z, v), (float)(depthReach + sliceBounds.min.z));
    v = center[2] - radius;
    (volatile float &)casterBounds.max.z =
        PARTITION_MAX_FLOAT(PARTITION_MIN_FLOAT(casterBounds.max.z, v), sliceBounds.max.z);
    casterBounds.min.x = PARTITION_MIN(casterBounds.min.x, casterBounds.max.x - 1.0f);
    casterBounds.max.x = PARTITION_MAX(casterBounds.max.x, casterBounds.min.x + 1.0f);
    casterBounds.min.y = PARTITION_MIN(casterBounds.min.y, casterBounds.max.y - 1.0f);
    casterBounds.max.y = PARTITION_MAX(casterBounds.max.y, casterBounds.min.y + 1.0f);
    casterBounds.min.z = PARTITION_MIN(casterBounds.min.z, casterBounds.min.z + 1.0f);
    (volatile float &)casterBounds.max.z = PARTITION_MAX(casterBounds.max.z, casterBounds.max.z - 1.0f);
    ++static_cast<volatile unsigned int &>(casterCount);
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
        if (i < (unsigned int)s_partitionCount)
        {
            do
            {
                s_partitions[i].Reset();
                ++i;
            } while (i < (unsigned int)s_partitionCount);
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
    static volatile float s_lightAngleLimit = 0.6f;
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
    Math::Matrix4x4f &matrix = temp = &rows[0].x;
    s_lightViewMatrix.row[0] = matrix.row[0];
    s_lightViewMatrix.row[1] = matrix.row[1];
    s_lightViewMatrix.row[2] = matrix.row[2];
    s_lightViewMatrix.row[3] = matrix.row[3];
}

// FUNCTION: 0x00452CB0
void ResetMatrices()
{
    Math::Matrix4x4f temp;
    const Math::Matrix4x4f *identity = static_cast<const Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
    temp.row[0] = identity->row[0];
    temp.row[1] = identity->row[1];
    temp.row[2] = identity->row[2];
    float zero = 0.0f;
    temp.m22 = zero;
    temp.row[3] = identity->row[3];
    memcpy((void *)&s_shaderBuffer.nearTextureMatrix, &temp, sizeof(temp));
    memcpy((void *)&s_shaderBuffer.farTextureMatrix, &temp, sizeof(temp));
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
        memcpy((void *)&s_shaderBuffer.nearTextureMatrix, &nearPartition->textureMatrix,
               sizeof(s_shaderBuffer.nearTextureMatrix));
        memcpy(&s_shaderBuffer.nearEndPlane[0], &nearPartition->endPlane.normal.x, sizeof(unsigned int));
        memcpy(&s_shaderBuffer.nearEndPlane[1], &nearPartition->endPlane.normal.y, sizeof(unsigned int));
        memcpy(&s_shaderBuffer.nearEndPlane[2], &nearPartition->endPlane.normal.z, sizeof(unsigned int));
        unsigned int distance;
        memcpy(&distance, &nearPartition->endPlane.normal.w, sizeof(distance));
        Math::Matrix4x4f *farMatrix = &s_partitions[s_farPartitionIndex].textureMatrix;
        s_shaderBuffer.nearEndPlane[3] = distance;
        memcpy((void *)&s_shaderBuffer.farTextureMatrix, farMatrix, sizeof(*farMatrix));
        s_shaderBuffer.farTextureMatrix.m33 = s_partitions[0].sliceEnd - s_partitions[1].sliceEnd;
        g_shadowPartitionActive = false;
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// From
// src/World/0x00452E10_Renderer_IPartitionUmbraCommander_EnsureInstance.cpp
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
void ResolveCasterVisibility(void *value)
{
    if (g_pIPartitionUmbraCommander)
    {
        Partition *partition = static_cast<Partition *>(value);
        if (partition)
        {
            Umbra::Camera *camera = partition->umbraCamera;
            if (camera)
            {
                GetFrameStamp(reinterpret_cast<int *>(&g_pIPartitionUmbraCommander->partitionMask));
                g_pIPartitionUmbraCommander->partition = partition;
                g_pIPartitionUmbraCommander->partitionMask = partition->partitionMask;
                camera->resolveVisibility(g_pIPartitionUmbraCommander, 1, 0.0f);
            }
        }
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// From src/Core/0x00452EF0_Math_Vector4f_NormalizedW.cpp
// FUNCTION: 0x00452EF0
Math::Vector4f *Math::Vector4f::NormalizedW(const float *source)
{
    Math::Vector4f tmp(source[0], source[1], source[2], source[3]);
    tmp.NormalizeW();
    v = tmp.v;
    return this;
}

void ConstructAABB(Math::AABB *out);

// From src/Core/0x00452F40_Math_AABB_operator.cpp
// FUNCTION: 0x00452F40
inline __declspec(noinline) Math::AABB &Math::AABB::operator=(const Math::AABB &source)
{
    const Math::AABB *s = &source;
    CollisionObject::operator=(source);
    *(__m128 *)&min = *(__m128 *)&s->min;
    *(__m128 *)&max = *(__m128 *)&s->max;
    *(__m128 *)&center = *(__m128 *)&s->center;
    return *this;
}

extern __declspec(selectany) Math::AABB &(Math::AABB::*const g_emit_AABB_assign)(const Math::AABB &) =
    &Math::AABB::operator=;

// FUNCTION: 0x00452F90
unsigned char Renderer::ShadowMaps::Partition::SetUpLightCamera(void *arg)
{
    __declspec(align(16)) struct CameraLocals
    {
        Math::Matrix4x4f::Row temp;
        int unused[3];
        float reach;
        Math::Matrix4x4f::Row light;
        Math::Matrix4x4f::Row up;
        union {
            Math::Matrix4x4f::Row center;
            unsigned int frustumStorage[8];
        };
        Umbra::Matrix4x4 m;
        Vector3 nrm;
        int unusedNrm;
        Umbra::Matrix4x4 copy;
    } locals;
    Math::Matrix4x4f::Row &temp = locals.temp;
    Math::Matrix4x4f::Row &center = locals.center;
    Umbra::Matrix4x4 &m = locals.m;
    Umbra::Matrix4x4 &copy = locals.copy;
    Vector3 &nrm = locals.nrm;
    Math::Matrix4x4f::Row &light = locals.light;
    light.x = ::Renderer::ShadowMaps::s_lightDirection.x;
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
    Vector3 &dir = *(Vector3 *)&temp;
    dir.x = locals.up.z * light.y - light.z * locals.up.y;
    dir.y = light.z * 0.0f - light.x * locals.up.z;
    dir.z = locals.up.y * light.x - light.y * 0.0f;
    Vector3::Normalized(&nrm, &dir);

    *(__m128 *)&center = *(__m128 *)&sliceCenter;
    Math::Matrix4x4f::Row &diff = temp;
    *(__m128 *)&diff = _mm_sub_ps(*(__m128 *)&sliceCorners[4], *(__m128 *)&center);
    float len = (float)sqrt((diff.x * diff.x + diff.y * diff.y) + diff.z * diff.z);
    locals.reach = len > 80.0f ? len : 80.0f;
    Math::Matrix4x4f::Row &scale = temp;
    scale.x = locals.reach * ::Renderer::ShadowMaps::s_lightDirection.x;
    scale.y = locals.reach * s_lightDirection.y;
    scale.z = locals.reach * s_lightDirection.z;
    Math::Matrix4x4f::Row &pos = temp;
    *(__m128 *)&pos = _mm_sub_ps(*(__m128 *)&center, *(__m128 *)&scale);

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
    ::Renderer::ShadowMaps::ResolveCasterVisibility(this);
    return true;
}

#undef PARTITION_MIN_FLOAT
#undef PARTITION_MAX_FLOAT
#undef PARTITION_MIN
#undef PARTITION_MAX

static __forceinline float RoundUp(float x)
{
    return (float)ceil(x);
}

static __forceinline float RoundDown(float x)
{
    return (float)floor(x);
}

static __forceinline void CopyAABB(Math::AABB &dst, const Math::AABB &src)
{
    dst.Math::CollisionObject::operator=(src);
    _mm_store_ps(&dst.min.x, _mm_load_ps(&src.min.x));
    _mm_store_ps(&dst.max.x, _mm_load_ps(&src.max.x));
    _mm_store_ps(&dst.center.x, _mm_load_ps(&src.center.x));
}

// FUNCTION: 0x00453240
void Renderer::ShadowMaps::Partition::FitProjection(float *params)
{
    clearFilter->Execute();
    if (previousBoundsValid)
    {
        float s = s_boundsSmoothing;
        {
            __declspec(align(16)) float d[4];
            __declspec(align(16)) float t[4];
            _mm_store_ps(d, _mm_sub_ps(_mm_load_ps(&casterBounds.min.x), _mm_load_ps(&previousCasterBounds.min.x)));
            t[0] = d[0] * s;
            t[1] = d[1] * s;
            t[2] = d[2] * s;
            _mm_store_ps(&casterBounds.min.x, _mm_add_ps(_mm_load_ps(&previousCasterBounds.min.x), *(__m128 *)t));
        }
        {
            __declspec(align(16)) float d[4];
            __declspec(align(16)) float t[4];
            _mm_store_ps(d, _mm_sub_ps(_mm_load_ps(&casterBounds.max.x), _mm_load_ps(&previousCasterBounds.max.x)));
            t[0] = d[0] * s;
            t[1] = d[1] * s;
            t[2] = d[2] * s;
            _mm_store_ps(&casterBounds.max.x, _mm_add_ps(_mm_load_ps(&previousCasterBounds.max.x), *(__m128 *)t));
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
        __m128 *m = (__m128 *)Math::Matrix4x4f::GetIdentity();
        _mm_store_ps(projection.v + 0, m[0]);
        _mm_store_ps(projection.v + 4, m[1]);
        _mm_store_ps(projection.v + 8, m[2]);
        _mm_store_ps(projection.v + 12, m[3]);
    }
    CopyAABB(previousCasterBounds, casterBounds);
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
        unsigned int last = (unsigned int)(s_activePartitionCount - 1);
        s_currentPartitionIndex = (int)((first < last) ? first : last);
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
    float *p = &sliceCorners[0].z;
    for (int i = 8; i != 0; --i)
    {
        Math::Vector4f in;
        in.x = p[-2];
        in.y = p[-1];
        in.z = p[0];
        in.w = 1.0f;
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
        if (maxY > c.y)
        {
        }
        else
            maxY = c.y;
        if (!(minY < c.y))
            minY = c.y;
        if (maxZ > c.z)
        {
        }
        else
            maxZ = c.z;
        if (!(minZ < c.z))
            minZ = c.z;
        p += 4;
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
    __declspec(align(16)) void *storage[sizeof(Math::AABB) / sizeof(void *)];
    Math::AABB *world = new (storage) Math::AABB(sliceCorners, 8);
    CopyBounds(sliceWorldBounds, world);
}

// FUNCTION: 0x00453680
void Renderer::ShadowMaps::Partition::BuildLightSpaceHull()
{
    ComputeLightSpaceBounds();
    Math::AABB *cb = &casterBounds;
    char *boundsAddress = reinterpret_cast<char *>(cb);
    const size_t sliceOffset = offsetof(Partition, casterBounds) - offsetof(Partition, sliceBounds);
    Math::AABB *sb = reinterpret_cast<Math::AABB *>(boundsAddress - sliceOffset);
    Partition *partition = reinterpret_cast<Partition *>(boundsAddress - offsetof(Partition, casterBounds));
    float t = (sb->min.z - sb->max.z) * partition->depthReachFactor;
    t = fabsf(t);
    partition->depthReach = t;
    cb->min.x = 9.999999944957273e+32f;
    cb->min.y = 9.999999944957273e+32f;
    cb->min.z = -9.999999944957273e+32f;
    cb->UpdateCenter();
    cb->max.x = -9.999999944957273e+32f;
    cb->max.y = -9.999999944957273e+32f;
    cb->max.z = 9.999999944957273e+32f;
    cb->UpdateCenter();
}

// FUNCTION: 0x00453710
void Renderer::ShadowMaps::Partition::BeginFrame(void *camera)
{
    BuildFrustum(static_cast<ICameraInternal *>(camera), &s_unusedArgument);
    BuildLightSpaceHull();
    casterCount = 0;
}

namespace Renderer
{
namespace ShadowMaps
{
// FUNCTION: 0x00453740
void UpdateSplits(void *camera)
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
    reinterpret_cast<Umbra::ReferenceCount *>(umbraCamera)->release();
    umbraCamera = 0;
}

namespace Renderer
{
namespace ShadowMaps
{
float s_speedTreeLightDirY;

float s_speedTreeLightDirZ = -1.0f;

// FUNCTION: 0x00453900
void __cdecl Update(Graphics::ISceneInstance *scene, ICameraInternal *camera)
{
    static float s_speedTreeLightSwitch;
    static volatile float s_speedTreeLightDirection;
    static volatile float s_blurWidth = 0.35f;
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
            direction.x = s_speedTreeLightDirection;
            direction.y = s_speedTreeLightDirY;
            direction.z = s_speedTreeLightDirZ;
            direction.w = 0.0f;
            __declspec(align(16)) Math::VectorUA4f speedTreeDirection(-direction.x, -direction.y, -direction.z, 1.0f);
            SpeedTree::SetLightDirection(&speedTreeDirection.x);
        }
        SetLightDirection(&direction.x);
        UpdateSplits(camera);
        ResetMatrices();
        unsigned int i = 0;
        if (static_cast<unsigned int>(s_activePartitionCount) <= 0u)
        {
            return;
        }
        Partition *partition = s_partitions;
        do
        {
            FBIAssignFloat32 *vertical = partition->verticalBlurWidth;
            FBIAssignFloat32 *horizontal = static_cast<FBIAssignFloat32 *volatile &>(partition->horizontalBlurWidth);
            horizontal->value = s_blurWidth;
            ++i;
            vertical->value = s_blurWidth;
            ++partition;
        } while (i < static_cast<unsigned int>(s_activePartitionCount));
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
    : projection(static_cast<const float *>(Math::Matrix4x4f::GetIdentity())),
      projectionView(static_cast<const float *>(Math::Matrix4x4f::GetIdentity())),
      textureMatrix(static_cast<const float *>(Math::Matrix4x4f::GetIdentity())), sliceStart(0), sliceEnd(1),
      partitionMask(0), partitionIndex(-1), previousBoundsValid(false), casterCount(0), umbraCamera(0),
      sliceCenter(0.0f, 0.0f, 0.0f), shadowTarget(0), clearFilter(0), blurStage(0), depthReachFactor(3),
      invisibleCasters(0)
{
    Umbra::Camera *cam = Umbra::Camera::create();
    umbraCamera = cam;
    cam->setBitMask(1);
}

// FUNCTION: 0x00453E20
bool Renderer::ShadowMaps::Partition::SetCellAndCamera(void *settings, void *cell)
{
    SetCell(cell);
    invisibleCasters.Clear(false);
    SetUpLightCamera(settings);
    return true;
}

float Renderer::ShadowMaps::Partition::s_boundsSmoothing = 0.35f;

namespace Renderer
{
namespace ShadowMaps
{
float s_overrideReach = 15.0f;

// FUNCTION: 0x00453E50
void CollectCasters(ECBase::ECDynArray<unsigned int> *out)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        unsigned int *begin;
        unsigned int *end;
        ECBase::ECDynArray<unsigned int> *casters = &s_partitions[i].invisibleCasters;
        casters->GetRange(&begin, &end);
        for (; begin < end; ++begin)
        {
            out->push_back(*begin);
        }
        casters->Clear(false);
    }
}

// FUNCTION: 0x00453F20
void UpdatePartitionCells(void *cell)
{
    static int s_freezePartitionCells;
    if (cell != 0 && s_freezePartitionCells == 0 && s_partitionCount == 2)
    {
        s_partitions[0].SetCellAndCamera(&s_unusedArgument, cell);
        s_partitions[1].SetCellAndCamera(&s_unusedArgument, cell);
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// From src/Rendering/0x00454470_Renderer_FrameBufferStage_FrameBufferStage.cpp
// FUNCTION: 0x00454470
Renderer::FrameBufferStage::FrameBufferStage(const ECBase::ECString &n, int e)
    : event(e), filtersDirty(false), filters(0)
{
    name = n;
}

// From src/Rendering/0x00454510_Renderer_ShadowMaps_CreateBlurFilters.cpp
// FUNCTION: 0x00454510
void Renderer::ShadowMaps::CreateBlurFilters()
{
    static float s_initialBlurWidth = 0.35f;
    if (s_partitions && s_effect && !s_temporaryTarget)
    {
        s_temporaryTarget = (FBRenderTargetResource *)CreateFrameBufferResource(L"ISMTemporaryTarget", 0);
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
                    h->AddInstruction(new FBIBindTarget((RenderTarget *)s_temporaryTarget, 0, 0));
                    h->AddInstruction(new FBIRunSemantic(h, h->FindSemantic(L"HBlurShadow"), s_temporaryTarget));
                    v->SetTextureParameter(EffectName(L"Decal0"), &s_temporaryTarget->textureHandle);
                    v->AddInstruction(s_partitions[i].verticalBlurWidth);
                    v->AddInstruction(new FBIAssignFloat32(
                        v, L"fWindowHeight",
                        static_cast<float>(static_cast<unsigned int>(s_partitionDescriptions[i].mapSize))));
                    v->AddInstruction(new FBIBindTarget((RenderTarget *)s_partitions[i].shadowTarget, 0, 0));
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

// From
// src/World/0x00454BD0_Renderer_IPartitionUmbraCommander_MarkObjectInPartition.cpp
// FUNCTION: 0x00454BD0
void Renderer::IPartitionUmbraCommander::MarkObjectInPartition(Graphics::IBaseObject *object)
{
    struct
    {
        Graphics::IRenderableNode **end;
        union {
            Graphics::IRenderableNode **begin;
            unsigned nodeId;
        };
        float radius;
    } bounds;
    __declspec(align(16)) Math::Vector4f center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;

    GraphicsStructures::Object *renderable = static_cast<GraphicsStructures::Object *>(object);

    if (renderable->GetWorldBoundingSphere(&center, &bounds.radius))
    {
        bool any = false;
        ECBase::ECDynArray<Graphics::IRenderableNode *> *core = renderable->GetRenderableNodes();
        core->GetRange(&bounds.begin, &bounds.end);
        Graphics::IRenderableNode **it = bounds.begin;
        if (it < bounds.end)
        {
            do
            {
                Graphics::IRenderableNode *current = *it;
                Graphics::IRenderableNode_data *mark =
                    reinterpret_cast<Graphics::IRenderableNode_data *>(&current->data);
                if (!current->slot08() || ((*it)->flags & 0x400) != 0)
                {
                    ShadowMaps::GetFrameStamp(reinterpret_cast<int *>(mark));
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
                        unsigned oldFlags = node->flags;
                        node->flags = oldFlags & ~0x10000u;
                        if ((oldFlags & ~0x10000u) != oldFlags)
                        {
                            node->SyncUmbraProperties(oldFlags);
                        }
                    }
                    else
                    {
                        Graphics::IRenderableNode *node = *it;
                        unsigned oldFlags = node->flags;
                        node->flags = oldFlags | 0x10000;
                        if ((oldFlags | 0x10000) != oldFlags)
                        {
                            node->SyncUmbraProperties(oldFlags);
                        }
                        bounds.nodeId = reinterpret_cast<unsigned>(*it);
                        partition->invisibleCasters.push_back(bounds.nodeId);
                    }
                    (*it)->stamp = -1;
                }
                ++it;
            } while (it < bounds.end);
        }
        if (any)
        {
            __declspec(align(16)) Math::Vector4f in;
            in.x = center.x;
            in.y = center.y;
            in.z = center.z;
            in.w = 1.0f;
            __declspec(align(16)) Math::Vector4f outv;
            float *transformed = Math::Matrix4x4f::MultiplyVector4(&outv.x, ShadowMaps::s_lightViewMatrix.m, &in.x);
            center.NormalizedW(transformed);
            partition->AddSphere(&center.x, bounds.radius);
        }
    }
}

// From
// src/World/0x00454D70_Renderer_IPartitionUmbraCommander_MarkNodeInPartition.cpp
// FUNCTION: 0x00454D70
void Renderer::IPartitionUmbraCommander::MarkNodeInPartition(Graphics::IRenderableNode *node,
                                                             Graphics::IBaseObject *bounds)
{
    Math::Vector4f v;
    Math::Vector4f vs;
    Math::Vector4f out;
    InPlace<Math::Sphere> sphereStorage;
    Math::Sphere &sphere = sphereStorage.get();
    Graphics::IRenderableNode *n = node;

    Graphics::IRenderableNode_data *data = reinterpret_cast<Graphics::IRenderableNode_data *>(&n->data);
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
                partition->AddSphere((float *)&vs, sphere.radius);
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
                    unsigned int id = (unsigned int)node;
                    partition->invisibleCasters.push_back(id);
                }
                n->stamp = -1;
            }
            else
            {
                ShadowMaps::GetFrameStamp((int *)&data->partitionMask);
            }
        }
        else
        {
            ShadowMaps::GetFrameStamp((int *)&data->partitionMask);
        }
    }
    else
    {
        ShadowMaps::GetFrameStamp((int *)&data->partitionMask);
    }
}

// FUNCTION: 0x00454F20
WideStringStream *WideStringStream::WideIostreamClearAndWrite(const wchar_t *text)
{
    stream.clear();
    std::operator<<(stream, text);
    return this;
}

namespace Renderer
{
namespace ShadowMaps
{
static __forceinline void SetShadowWidth(FBRenderTargetResource *resource, int width)
{
    resource->width = width;
}

static __forceinline void SetShadowHeight(FBRenderTargetResource *resource, int height)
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
        for (unsigned int i = 0; i < (unsigned int)s_partitionCount; ++i)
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
                s_partitions[i].clearFilter = new FrameBufferFilter(
                    const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(L"Binding filter")),
                    &g_emptyString);
                s_partitions[i].shadowTarget = resource;
                FBIBindTarget *bind = new FBIBindTarget(reinterpret_cast<RenderTarget *>(resource), 0, 0);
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

// From src/World/0x004552A0_Renderer_IPartitionUmbraCommander_command.cpp
// FUNCTION: 0x004552A0
void Renderer::IPartitionUmbraCommander::command(unsigned int command)
{
    Umbra::Commander *cmd = this;
    switch (command)
    {
    case 0x30: {
        const Umbra::Commander::Instance *inst = getInstance();
        UserPointer *up = static_cast<UserPointer *>(inst->getUserPointer());
        if (up->object != 0)
        {
            unsigned flags = up->object->GetFlags();
            _ReadWriteBarrier();
            if ((flags & 0x100) != 0)
            {
                Graphics::IBaseObject *o1 = up->object;
                MarkObjectInPartition(o1);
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
        Vector4 v4;
        v4.x = 0.0f;
        v4.y = 0.0f;
        v4.z = 0.0f;
        v4.w = 0.0f;
        getLine3D(*reinterpret_cast<Umbra::Vector3 *>(pts), *reinterpret_cast<Umbra::Vector3 *>(pts + 1),
                  *reinterpret_cast<Umbra::Vector4 *>(&v4));
        g_pUmbraRenderer->DrawLine(pts, pts + 1, &v4);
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
    if (0 < (unsigned int)s_partitionCount)
    {
        do
        {
            s_partitionDescriptions[i] = descs[i];
            s_partitions[i].SetUmbraCameraParameters(&s_unusedArgument, &s_partitionDescriptions[i]);
            ++i;
        } while (i < (unsigned int)s_partitionCount);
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

// Globals the exe builds at start-up, named by address; no code of ours reads them yet.
// A line marked "unit not proven" is placed only by its tu_map object range.
MapWithDescriptor DAT_00c34ffc((LocString()));
