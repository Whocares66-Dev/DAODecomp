#include <xmmintrin.h>

struct Vector3 {
    float x, y, z, w;

    static __forceinline Vector3& Add(Vector3& out, const Vector3& a, const Vector3& b)
    {
        *reinterpret_cast<__m128*>(&out) =
            _mm_add_ps(*reinterpret_cast<const __m128*>(&a), *reinterpret_cast<const __m128*>(&b));
        return out;
    }

    static __forceinline Vector3& Subtract(Vector3& out, const Vector3& a, const Vector3& b)
    {
        *reinterpret_cast<__m128*>(&out) =
            _mm_sub_ps(*reinterpret_cast<const __m128*>(&a), *reinterpret_cast<const __m128*>(&b));
        return out;
    }

    static Vector3* Normalized(Vector3* out, const Vector3* v);
    static Vector3* DivideScalar(Vector3* out, const Vector3* v, float divisor);
};

namespace Math { struct CollisionOutputParameter; }

class CCArea {
public:
    int WalkSegment(const Vector3& start, const Vector3& end, float height, Math::CollisionOutputParameter* collision);
    int WalkLine(const Vector3& start, const Vector3& end, const float& width, float height, Math::CollisionOutputParameter* collision);
};

// FUNCTION: 0x00685920
int CCArea::WalkLine(const Vector3& start, const Vector3& end, const float& width, float height, Math::CollisionOutputParameter* collision)
{
    struct Work {
        int reserved[2];
        union { const float* width; float scale; };
        Math::CollisionOutputParameter* collision;
        __declspec(align(16)) Vector3 perpendicular, direction, temporary;

        __forceinline void ScalePerpendicular(float tangentX)
        {
            scale = *width;
            perpendicular.x = static_cast<volatile float&>(perpendicular.x) * scale;
            perpendicular.y = scale * tangentX;
            perpendicular.z = 0.0 * scale;
        }

        __forceinline void PrepareOffset()
        {
            direction.z = 0.0f;
            *reinterpret_cast<__m128*>(&direction) =
                *reinterpret_cast<const __m128*>(Vector3::Normalized(&temporary, &direction));
        }

        __forceinline Work(const float* w, Math::CollisionOutputParameter* c) : width(w), collision(c) {}
    } work(&width, collision);

    Vector3::Subtract(work.direction, end, start);
    work.PrepareOffset();
    work.perpendicular.x = -work.direction.y;
    work.ScalePerpendicular(work.direction.x);
    Vector3::DivideScalar(&work.direction, &work.perpendicular, 2.0f);

    int result = WalkSegment(start, end, height, work.collision);
    if (result == 1) {
        result = WalkSegment(Vector3::Add(work.temporary, start, work.direction),
                             Vector3::Add(work.perpendicular, end, work.direction), height, work.collision);
        if (result == 1) {
            result = WalkSegment(Vector3::Subtract(work.perpendicular, start, work.direction),
                                 Vector3::Subtract(work.temporary, end, work.direction), height, work.collision);
        }
    }
    return result;
}
