// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GThreads.h"
#include "GSemaphoreWaitableIncrement.h"

// FUNCTION: 0x00417280
GAcquireInterface* GSemaphore::GetAcquireInterface()
{
    return this;
}

// FUNCTION: 0x004177F0
GSemaphore::GSemaphore(SInt maxValue, bool multiWait)
    : GWaitable(multiWait), ValueMutex(true, false)
{
    MaxValue = maxValue;
    Value = 0;
}

// FUNCTION: 0x00417840
GSemaphore::~GSemaphore()
{
}

// FUNCTION: 0x00417870
bool GSemaphore::ReleaseSemaphore(SInt count)
{
    if (count != 0)
    {
        ValueMutex.Lock();
        if (Value - count >= 0)
            Value -= count;
        else
            Value = 0;

        if (count == 1)
            ValueWaitCondition.Notify();
        else
            ValueWaitCondition.NotifyAll();

        CallableHandlers handlers;
        GetCallableHandlers(&handlers);
        ValueMutex.Unlock();
        handlers.CallWaitHandlers();
    }
    return true;
}

// FUNCTION: 0x004178F0
SInt GSemaphore::operator--(SInt)
{
    ValueMutex.Lock();
    if (Value > 0)
        --Value;
    ValueWaitCondition.Notify();

    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    ValueMutex.Unlock();
    handlers.CallWaitHandlers();
    return Value;
}

// FUNCTION: 0x00417950
SInt GSemaphore::operator-=(SInt count)
{
    ValueMutex.Lock();
    if (Value - count >= 0)
        Value -= count;
    else
        Value = 0;
    ValueWaitCondition.NotifyAll();

    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    ValueMutex.Unlock();
    handlers.CallWaitHandlers();
    return Value;
}

// FUNCTION: 0x004179C0
bool GSemaphore::TryAcquireCancel()
{
    return ReleaseSemaphore(1);
}

// FUNCTION: 0x00417A70
GWaitable* GSemaphore::CreateWaitableIncrement(SInt count)
{
    return new GSemaphoreWaitableIncrement(this, count);
}
