#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00417710
GEvent::GEvent(bool setInitially, bool multiWait) : GWaitable(multiWait), StateMutex(true, false), StateWaitCondition()
{
    State = setInitially;
    Temporary = 0;
}
