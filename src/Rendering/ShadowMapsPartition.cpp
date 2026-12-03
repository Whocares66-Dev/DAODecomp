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

// FUNCTION: 0x00451790
void Renderer::ShadowMaps::Partition::SetUmbraCameraParameters(void *settings, void *desc)
{
    int size = static_cast<PartitionDescription *>(desc)->mapSize;
    umbraCamera->setParameters(size, size, 1, 1.0f, 1.0f);
}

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

// FUNCTION: 0x00453870
Renderer::ShadowMaps::Partition::~Partition()
{
    Reset();
    reinterpret_cast<Umbra::ReferenceCount *>(umbraCamera)->release();
    umbraCamera = 0;
}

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

float Renderer::ShadowMaps::Partition::s_boundsSmoothing = 0.35f;
namespace Renderer
{
namespace ShadowMaps
{
float s_overrideReach = 15.0f;
}
} // namespace Renderer
