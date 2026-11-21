#include <xmmintrin.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace Math {
struct __declspec(align(16)) Vector3 {
    float x, y, z;


};

class Plane {
public:
    virtual ~Plane();
    int pad0[3];
    float normal[3];
    float distance;
    float SignedDistance(const Vector3* point) const;
    bool IntersectSegment(const Vector3* start, const Vector3* end, Vector3* out, bool clamp) const;
};
}

using namespace Math;

__declspec(noinline) float Plane::SignedDistance(const Vector3* point) const
{
    float dot = normal[0] * point->x + normal[1] * point->y + normal[2] * point->z;
    return dot - distance;
}

// FUNCTION: 0x004D4300
bool Plane::IntersectSegment(const Vector3* start, const Vector3* end, Vector3* out, bool clamp) const
{
    const Vector3* startCopy = (const Vector3* volatile&)start;
    static unsigned int s_guard;
    static Vector3 s_segmentDir;
    const Vector3* endCopy;
    if (!(s_guard & 1)) {
        endCopy = end;
        s_guard |= 1;
        s_segmentDir.x = 0.0;
        s_segmentDir.y = 0.0;
        s_segmentDir.z = 0.0;
    } else {
        endCopy = (const Vector3* volatile&)end;
    }
    __m128 finish = *(const __m128*)endCopy;
    _ReadWriteBarrier();
    __m128 origin = *(const __m128*)startCopy;
    *(__m128*)&s_segmentDir = _mm_sub_ps(finish, origin);

    end = startCopy;
    double y = (double)normal[1] * s_segmentDir.y;
    _ReadWriteBarrier();
    double x = (volatile float&)s_segmentDir.x;
    float denominator = (float)(x * normal[0] + y + normal[2] * s_segmentDir.z);

    if (denominator != 0.0f) {
        float t = -SignedDistance(end) / denominator;
        bool result;
        if (clamp) {
            float lower = (0.0 > t) ? 0.0f : t;
            float bounded = (1.0 < (volatile float&)lower) ? 1.0f : ((0.0 > t) ? 0.0f : t);
            if (bounded != t) {
                result = false;
                t = bounded;
            } else {
                result = true;
            }
        } else {
            result = true;
        }

        Vector3 offset;
        offset.x = s_segmentDir.x * t;
        offset.y = s_segmentDir.y * t;
        offset.z = s_segmentDir.z * t;
        *(__m128*)out = _mm_add_ps(*(const __m128*)end, *(__m128*)&offset);
        return result;
    }
    return false;
}
