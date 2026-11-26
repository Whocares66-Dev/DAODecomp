#include "GFxTextFilter.h"
#include <math.h>

// Initializes the text filter defaults.

// FUNCTION: 0x009432D0
GFxTextFilter::GFxTextFilter()
{
    SetDefaultShadow();
}

// From src/ThirdParty_Scaleform/0x0092A5D0_FUN_0092A5D0.cpp
// FUNCTION: 0x0092A5D0
void GFxTextFilter::UpdateShadowOffset() {
    float angleRadians = (float)ShadowAngle * 3.1415927410125732 / 1800.0;
    double distanceValue = (double)ShadowDistance;
    ShadowOffsetX = (short)(cos(angleRadians) * distanceValue);
    ShadowOffsetY = (short)(sin(angleRadians) * distanceValue);
}
