// Candidate for 0x00A566F0 GraphicsStructures::CSpeedTreeWind::GetStrengthAndDirection.

#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    char pad0[0x34];
    float strength;
    char pad1[0x40 - 0x38];
    Math::Vector4f direction;
    void GetStrengthAndDirection(float* outStrength, void* outDirection);
};
}

// FUNCTION: 0x00A566F0
void GraphicsStructures::CSpeedTreeWind::GetStrengthAndDirection(float* outStrength, void* outDirection)
{
    *outStrength = strength;
    *(__m128*)outDirection = *(__m128*)&direction;
}
