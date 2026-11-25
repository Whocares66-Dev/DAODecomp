// Candidate for 0x0052AE10 Eclipse::IGraphicsInternal::SetApplicationTimePaused. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x0052AE10
void Eclipse::IGraphicsInternal::SetApplicationTimePaused(bool paused)
{
    applicationTimePaused = paused;
}
