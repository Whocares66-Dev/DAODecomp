#include <xmmintrin.h>

namespace GraphicsStructures {
class ClothWind {
public:
    char pad0[0x34];
    float gustDirectionChange;
    char pad1[0x8];
    __m128 gustAxisRatio;
    void SetGustDirectionChange(float change, float* axisRatio);
};
}

// FUNCTION: 0x00586590
void GraphicsStructures::ClothWind::SetGustDirectionChange(float change, float* axisRatio)
{
    gustDirectionChange = change;
    gustAxisRatio = *(__m128*)axisRatio;
}
