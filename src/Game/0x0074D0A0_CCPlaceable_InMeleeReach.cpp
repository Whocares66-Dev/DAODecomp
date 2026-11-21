#include <math.h>
#include <xmmintrin.h>

extern float DAT_00B0F268;

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    static float __cdecl Distance(const Vector4f* a, const Vector4f* b);
};
}

class CCObject {
public:
    char pad0[0x120];
    Math::Vector4f position;
};

class CCCreature : public CCObject {};

class CCPlaceable : public CCObject {
public:
    int InMeleeReach(CCCreature* other, const Math::Vector4f& pos);
};

namespace {
// Copying the reference keeps the original vectors available for the final distance test.
struct PositionReference {
    const Math::Vector4f& value;

    explicit __forceinline PositionReference(const Math::Vector4f& position) : value(position) {}
    __forceinline PositionReference(const PositionReference& other) : value(other.value) {}
};

__forceinline float Length3(__m128 delta)
{
    const float squared = (delta.m128_f32[1] * delta.m128_f32[1] +
                           delta.m128_f32[0] * delta.m128_f32[0]) +
                           delta.m128_f32[2] * delta.m128_f32[2];
    return sqrtf(squared);
}

__forceinline int CheckReach(const Math::Vector4f& origin, PositionReference creaturePosition,
                             PositionReference requestedPosition)
{
    const Math::Vector4f& target = creaturePosition.value;
    const __m128 center = _mm_load_ps(&origin.x);
    const __m128 toCreature = _mm_sub_ps(_mm_load_ps(&target.x), center);
    const float creatureDistance = Length3(toCreature);
    const bool withinReach = creatureDistance <= DAT_00B0F268;

    const Math::Vector4f& point = requestedPosition.value;
    const __m128 toPoint = _mm_sub_ps(_mm_load_ps(&point.x), center);
    const float pointDistance = Length3(toPoint);
    const bool creatureIsCloser = creatureDistance <= pointDistance;

    if (!withinReach && !creatureIsCloser) {
        if (!(Math::Vector4f::Distance(&point, &target) < 1.0e-6f))
            return 0;
    }
    return 1;
}
}

// FUNCTION: 0x0074D0A0
int CCPlaceable::InMeleeReach(CCCreature* other, const Math::Vector4f& pos)
{
    return CheckReach(position, PositionReference(other->position), PositionReference(pos));
}

