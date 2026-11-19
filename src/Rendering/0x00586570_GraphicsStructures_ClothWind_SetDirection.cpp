// Candidate for 0x00586570 GraphicsStructures::ClothWind::SetDirection. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace GraphicsStructures {
class ClothWind {
public:
    __m128 direction;
    void SetDirection(float* direction);
};
}

// FUNCTION: 0x00586570
void GraphicsStructures::ClothWind::SetDirection(float* direction)
{
    this->direction = *(__m128*)direction;
}
