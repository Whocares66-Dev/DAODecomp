// Candidate for 0x007484A0 CAppearance::SetRadius.

#include <math.h>

class CAppearance {
public:
    char pad0[0x60];      // 0x00..0x5F
    float radius;         // +0x60
    float height;         // +0x64
    float sizeExtent;     // +0x68
    void SetRadius(float r);
};

// FUNCTION: 0x007484A0
void CAppearance::SetRadius(float r)
{
    radius = r;
    float d = r + r;
    float s = d * d + height * height;
    sizeExtent = sqrtf(s);
}
