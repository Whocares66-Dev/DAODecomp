#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

struct Vector3 {
    static Math::Vector4f* Normalized(Math::Vector4f* out, Math::Vector4f* v);
};

namespace Pathfinding {
struct Grid {
    char pad0[0x10];
    Math::Vector4f normal;  // +0x10
    void SetNormal(Math::Vector4f* normal);
};
}

// FUNCTION: 0x00A48F70
void Pathfinding::Grid::SetNormal(Math::Vector4f* normal)
{
    *(__m128*)&this->normal = *(__m128*)normal;
    Math::Vector4f tmp;
    *(__m128*)&this->normal = *(__m128*)Vector3::Normalized(&tmp, &this->normal);
}
