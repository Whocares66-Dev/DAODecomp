// Candidate for 0x0074BB10 CCPlaceable::SetFacingAngle.

#include <CCPlaceable.h>

// FUNCTION: 0x0074BB10
void CCPlaceable::SetFacingAngle(float angle)
{
    turning = 1;
    targetFacing = angle;
}
