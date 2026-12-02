#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "Math/Vector3.h"
#include <math.h>

__forceinline Math::Sphere::~Sphere()
{
}

extern float g_treeLodFactor;

inline __declspec(noinline) Math::Sphere::Sphere() : center(0.0f, 0.0f, 0.0f)
{
    radius = 1.0f;
    Math::Vector4f t(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&center.x, _mm_load_ps(&t.x));
}

inline __declspec(noinline) void Math::Sphere::Set(const __m128 *c, const float *r)
{
    radius = *r;
    _mm_store_ps(&center.x, *c);
}

inline __declspec(noinline) float __cdecl Math::Vector4f::Distance(const Vector4f &a, const Vector4f &b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    return sqrtf(s);
}

inline __declspec(noinline) Math::Sphere &Math::Sphere::operator=(const Sphere &other)
{
    if (&other != this)
    {
        radius = other.radius;
        _mm_store_ps(&center.x, _mm_load_ps(&other.center.x));
    }
    return *this;
}

// FUNCTION: 0x00532120
void GraphicsStructures::SpeedTreeForest::GrowBoundsByInstance(SpeedTreeInstance *inst)
{
    Math::Sphere sphere;
    {
        float instanceRadius = inst->size;
        sphere.Set(&inst->sphereCenter.v, &instanceRadius);
    }

    const float &radius = sphere.radius;
    float minX = sphere.center.x - radius;
    float minY = sphere.center.y - radius;
    float minZ = sphere.center.z - radius;
    float maxX = sphere.center.x + radius;
    float maxY = sphere.center.y + radius;
    float maxZ = sphere.center.z + radius;

    {
        Math::Vector4f lower(cameraBounds.min.x, cameraBounds.min.y, cameraBounds.min.z);
        Math::Vector4f upper(cameraBounds.max.x, cameraBounds.max.y, cameraBounds.max.z);
        if (lower.x > minX)
            lower.x = minX;
        if (lower.y > minY)
            lower.y = minY;
        if (lower.z > minZ)
            lower.z = minZ;
        if (upper.x < maxX)
            upper.x = maxX;
        if (upper.y < maxY)
            upper.y = maxY;
        if (upper.z < maxZ)
            upper.z = maxZ;
        cameraBounds.min.v = lower.v;
        cameraBounds.max.v = upper.v;
    }

    if (modelGroups.size() != 0)
    {
        float distance = Math::Vector4f::Distance(bounds.center, sphere.center);
        if (!(bounds.radius > sphere.radius + distance))
        {
            if (bounds.radius + distance < sphere.radius)
            {
                bounds = sphere;
            }
            else
            {
                float newRadius = (float)((distance + bounds.radius + sphere.radius) * 0.5);
                Math::Vector4f dir;
                {
                    Math::Vector4f delta(_mm_sub_ps(sphere.center.v, bounds.center.v));
                    Vector3::Normalized(&dir, &delta);
                }
                float radiusDifference = sphere.radius - bounds.radius;
                Math::Vector4f scaled(dir.x * radiusDifference, dir.y * radiusDifference, dir.z * radiusDifference);
                Math::Vector4f c;
                {
                    Math::Vector4f sum(_mm_add_ps(_mm_add_ps(bounds.center.v, scaled.v), sphere.center.v));
                    Vector3::DivideScalar(&c, &sum, 2.0f);
                }
                bounds.Set(&c.v, &newRadius);
            }
        }
    }
    else
    {
        bounds = sphere;
    }

    Math::Vector4f position(inst->position.x, inst->position.y, inst->position.z);
    float lodDistance = static_cast<float>(::sqrt(static_cast<double>(inst->farDistanceSquared))) * g_treeLodFactor;
    Math::Vector4f extent(lodDistance, lodDistance, lodDistance);
    Math::Vector4f lo(cameraBounds_4A0.min.x, cameraBounds_4A0.min.y, cameraBounds_4A0.min.z);
    Math::Vector4f hi(cameraBounds_4A0.max.x, cameraBounds_4A0.max.y, cameraBounds_4A0.max.z);
    __m128 minBounds = _mm_min_ps(lo.v, _mm_sub_ps(position.v, extent.v));
    __m128 maxBounds = _mm_max_ps(hi.v, _mm_add_ps(position.v, extent.v));
    _mm_store_ps(&cameraBounds_4A0.min.x, minBounds);
    cameraBounds_4A0.max.v = maxBounds;
}
