#include "GAcquireInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x00417710_GEvent_GEvent.cpp
// FUNCTION: 0x00417710
GEvent::GEvent(bool setInitially, bool multiWait) throw()
    : GWaitable(multiWait), StateMutex(true, false), StateWaitCondition()
{
    State = setInitially;
    Temporary = 0;
}

// From src/ThirdParty_Scaleform/0x00417760_GEvent_GEvent.cpp
// FUNCTION: 0x00417760
GEvent::~GEvent() throw()
{
}

// FUNCTION: 0x00417790
void GEvent::PulseEvent()
{
    StateMutex.Lock();
    State = true;
    Temporary = true;
    StateWaitCondition.Notify();
    GWaitable::HandlerArray *handlers = pHandlers;
    GWaitable::HandlerArray *held = 0;
    if (handlers)
    {
        handlers->AddRef();
        held = handlers;
    }
    StateMutex.Unlock();
    if (held)
    {
        held->CallWaitHandlers();
        held->Release();
    }
}

// FUNCTION: 0x00507270
bool GEvent::IsSignaled() const
{
    return State;
}
