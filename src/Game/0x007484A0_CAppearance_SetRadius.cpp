// Candidate for 0x007484A0 CAppearance::SetRadius.

#include <math.h>

#include "CAppearance.h"


// FUNCTION: 0x007484A0
void CAppearance::SetRadius(float r)
{
    radius = r;
    float d = r + r;
    float s = d * d + height * height;
    sizeExtent = sqrtf(s);
}
