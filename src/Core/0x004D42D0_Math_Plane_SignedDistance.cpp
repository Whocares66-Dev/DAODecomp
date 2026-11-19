// Candidate for 0x004D42D0 Math::Plane::SignedDistance.

namespace Math {
struct Vector3 { float x, y, z; };
class Plane {
public:
    char pad0[0x10];
    float normal[3];
    float distance;
    float SignedDistance(const Vector3* p) const;
};
}

using Math::Plane;
using Math::Vector3;

// FUNCTION: 0x004D42D0
float Plane::SignedDistance(const Vector3* p) const {
    float dot = normal[0] * p->x + normal[1] * p->y + normal[2] * p->z;
    return dot - distance;
}
