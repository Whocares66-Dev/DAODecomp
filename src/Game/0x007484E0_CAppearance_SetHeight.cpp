// Candidate for 0x007484E0 CAppearance::SetHeight.

#include <math.h>

class CAppearance {
public:
    char pad0[0x60];      // 0x00..0x5F
    float radius;         // +0x60
    float height;         // +0x64
    float sizeExtent;     // +0x68
    void SetHeight(float h);
};

// FUNCTION: 0x007484E0
void CAppearance::SetHeight(float h)
{
    height = h;
    float d = radius + radius;
    float s = h * h + d * d;
    sizeExtent = sqrtf(s);
}
