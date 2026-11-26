#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x00417710_GEvent_GEvent.cpp
// FUNCTION: 0x00417710
GEvent::GEvent(bool setInitially, bool multiWait) : GWaitable(multiWait), StateMutex(true, false), StateWaitCondition()
{
    State = setInitially;
    Temporary = 0;
}

// From src/ThirdParty_Scaleform/0x00417760_GEvent_GEvent.cpp
// FUNCTION: 0x00417760
GEvent::~GEvent()
{
}
