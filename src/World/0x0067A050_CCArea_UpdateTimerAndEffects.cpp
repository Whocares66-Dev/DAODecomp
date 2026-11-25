#include "CCArea.h"
#include "ObjectTimer.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0067A050
int CCArea::UpdateTimerAndEffects()
{
    objectTimer->Update();
    UpdateEffects();
    return 1;
}
