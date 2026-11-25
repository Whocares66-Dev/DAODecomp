// Candidate for 0x007484E0 CAppearance::SetHeight.

#include <math.h>

#include "CAppearance.h"


// FUNCTION: 0x007484E0
void CAppearance::SetHeight(float h)
{
    height = h;
    float d = radius + radius;
    float s = h * h + d * d;
    sizeExtent = sqrtf(s);
}
