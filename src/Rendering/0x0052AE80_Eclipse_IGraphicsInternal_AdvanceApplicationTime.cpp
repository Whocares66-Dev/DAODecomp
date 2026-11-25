#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x0052AE80
void Eclipse::IGraphicsInternal::AdvanceApplicationTime(float dt)
{
    frameSeconds = dt;
    if (applicationTimePaused == 0)
        applicationTime = applicationTime + dt;
}
