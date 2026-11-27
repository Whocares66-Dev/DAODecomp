#include "Renderer/ShadowMaps/Partition.h"
#include "Renderer/FrameBufferFilter.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#pragma intrinsic(_ReadBarrier)

static __forceinline float RoundUp(float x) { return (float)ceil(x); }
static __forceinline float RoundDown(float x) { return (float)floor(x); }

static __forceinline void CopyAABB(Math::AABB& dst, const Math::AABB& src)
{
    dst.Math::CollisionObject::operator=((void*)&src);
    _mm_store_ps(&dst.min.x, _mm_load_ps(&src.min.x));
    _mm_store_ps(&dst.max.x, _mm_load_ps(&src.max.x));
    _mm_store_ps(&dst.center.x, _mm_load_ps(&src.center.x));
}

bool Renderer::ShadowMaps::Partition::HasCasters() const
{
    return casterCount > 0 ? true : false;
}

// FUNCTION: 0x00453240
void Renderer::ShadowMaps::Partition::FitProjection(float* params)
{
    static_cast<Renderer::FrameBufferFilter*>(clearFilter)->Execute();
    if (previousBoundsValid) {
        float s = s_boundsSmoothing;
        {
            __declspec(align(16)) float d[4];
            __declspec(align(16)) float t[4];
            _mm_store_ps(d, _mm_sub_ps(_mm_load_ps(&casterBounds.min.x), _mm_load_ps(&previousCasterBounds.min.x)));
            t[0] = d[0] * s;
            t[1] = d[1] * s;
            t[2] = d[2] * s;
            _mm_store_ps(&casterBounds.min.x, _mm_add_ps(_mm_load_ps(&previousCasterBounds.min.x), *(__m128*)t));
        }
        {
            __declspec(align(16)) float d[4];
            __declspec(align(16)) float t[4];
            _mm_store_ps(d, _mm_sub_ps(_mm_load_ps(&casterBounds.max.x), _mm_load_ps(&previousCasterBounds.max.x)));
            t[0] = d[0] * s;
            t[1] = d[1] * s;
            t[2] = d[2] * s;
            _mm_store_ps(&casterBounds.max.x, _mm_add_ps(_mm_load_ps(&previousCasterBounds.max.x), *(__m128*)t));
        }
    }
    if (casterCount > 0) {
        float a = casterBounds.min.y;
        float b = RoundUp(casterBounds.max.y);
        float c = RoundUp(casterBounds.max.x);
        float d = casterBounds.min.z;
        float e = casterBounds.max.z;
        float f = RoundDown(a);
        float g = RoundDown(casterBounds.min.x);
        Math::Matrix4x4f::OrthographicOffCenter((float*)this, g, c, b, f, d, e);
    } else {
        __m128* m = (__m128*)Math::Matrix4x4f::GetIdentity();
        _mm_store_ps(projection.v + 0, m[0]);
        _mm_store_ps(projection.v + 4, m[1]);
        _mm_store_ps(projection.v + 8, m[2]);
        _mm_store_ps(projection.v + 12, m[3]);
    }
    CopyAABB(previousCasterBounds, casterBounds);
    previousBoundsValid = HasCasters();
    BuildShadowMatrices();
}
