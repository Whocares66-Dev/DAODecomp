#include <math.h>
#include "GFxTextFilter.h"

// Recomputes the shadow offset from its angle and distance.
// FUNCTION: 0x0092A5D0
void GFxTextFilter::UpdateShadowOffset() {
    float angleRadians = (float)ShadowAngle * 3.1415927410125732 / 1800.0;
    double distanceValue = (double)ShadowDistance;
    ShadowOffsetX = (short)(cos(angleRadians) * distanceValue);
    ShadowOffsetY = (short)(sin(angleRadians) * distanceValue);
}
