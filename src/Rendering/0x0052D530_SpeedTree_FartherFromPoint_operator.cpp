#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    union {
        __m128 packed;
        struct { float x, y, z, w; };
    };
    __forceinline Vector4f(float px, float py, float pz) : x(px), y(py), z(pz) {}
    __forceinline Vector4f(__m128 v) : packed(v) {}
    __forceinline Vector4f operator-(const Vector4f& other) const {
        return Vector4f(_mm_sub_ps(packed, other.packed));
    }
};
}
namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[8];
    Math::Vector4f position;
};
}

namespace SpeedTree {
class FartherFromPoint {
public:
	float x, y, z;
	int padding;
	int operator()(const GraphicsStructures::SpeedTreeInstance* a, const GraphicsStructures::SpeedTreeInstance* b);
};
}

using namespace SpeedTree;

// FUNCTION: 0x0052D530
int FartherFromPoint::operator()(const GraphicsStructures::SpeedTreeInstance* a, const GraphicsStructures::SpeedTreeInstance* b)
{
	Math::Vector4f point(x, y, z);
	Math::Vector4f deltaA = a->position - point;
	Math::Vector4f deltaB = b->position - point;
	float ay = deltaA.y;
	float ax = deltaA.x;
	float az = deltaA.z;
	float by = deltaB.y;
	float bx = deltaB.x;
	float bz = deltaB.z;
	float distanceB = by * by + bx * bx + bz * bz;
	float distanceA = ay * ay + ax * ax + az * az;
	if (distanceA > distanceB)
	{
		return 1;
	}
	return 0;
}
