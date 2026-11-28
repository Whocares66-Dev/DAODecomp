
class GMutex
{
  public:
    int pad[7];
    void Lock();
    void Unlock();
};
class GWaitCondition
{
  public:
    bool Wait(GMutex *, unsigned);
};
unsigned __int64 FUN_0041A9D0();
class GSemaphore
{
  public:
    int pad0[6];
    int count;
    volatile int unk1C;
    GMutex mutex;
    GWaitCondition condition;
    bool ObtainSemaphore(int, unsigned);
};

class FUN_00417030_Type
{
  public:
    int GetDifference();
};

class GSemaphoreWaitableIncrement
{
  public:
    int pad0;
    FUN_00417030_Type *field_4;
    int field_8;
    bool vfunction2_for_GAcquireInterface();
};

class GWaitable;
class WaitHandlerList
{
  public:
    GWaitable **handlers;
    unsigned count;
    void FUN_00417520(void *handler);
};
class GWaitable
{
  public:
    void RemoveWaitHandler(void *handler, WaitHandlerList *owner);
};
// Removes a handler from every waitable in the list.

class GEvent
{
  public:
    void PulseEvent();
};
// Calls the callback and pulses the event if it succeeds.

// From src/ThirdParty_Scaleform/0x00417040_GSemaphore_ObtainSemaphore.cpp
// FUNCTION: 0x00417040
bool GSemaphore::ObtainSemaphore(int n, unsigned timeout)
{
    if (n > count)
        return false;
    mutex.Lock();
    if (unk1C + n <= count)
    {
        unk1C += n;
        mutex.Unlock();
        return true;
    }
    if (timeout)
    {
        if (timeout == -1U)
        {
            if (unk1C + n > count)
                do
                {
                    condition.Wait(&mutex, -1U);
                } while (unk1C + n > count);
        }
        else
        {
            unsigned __int64 start = FUN_0041A9D0();
            bool waited = condition.Wait(&mutex, timeout);
            while (waited)
            {
                if (unk1C + n <= count)
                    goto success;
                unsigned elapsed = (unsigned)(FUN_0041A9D0() - start);
                if (elapsed >= timeout)
                    break;
                waited = condition.Wait(&mutex, timeout - elapsed);
            }
            mutex.Unlock();
            return false;
        }
    success:
        unk1C += n;
        mutex.Unlock();
        return true;
    }
    mutex.Unlock();
    return false;
}

// From src/ThirdParty_Scaleform/0x00417210_FUN_00417210.cpp
// FUNCTION: 0x00417210
bool GSemaphoreWaitableIncrement::vfunction2_for_GAcquireInterface()
{
    if (field_4 == 0)
    {
        return false;
    }
    int difference = field_4->GetDifference();
    return difference >= field_8;
}

// From src/ThirdParty_Scaleform/0x00417520_FUN_00417520.cpp
// FUNCTION: 0x00417520
void WaitHandlerList::FUN_00417520(void *handler)
{
    for (unsigned i = 0; i < count; ++i)
        handlers[i]->RemoveWaitHandler(handler, this);
}

// From src/ThirdParty_Scaleform/0x00417BA0_FUN_00417BA0.cpp
// FUNCTION: 0x00417BA0
void FUN_00417BA0(void **pair)
{
    void *callback = pair[0];
    if (((bool(__thiscall *)(void *))(*(void ***)callback)[1])(callback))
        ((GEvent *)pair[1])->PulseEvent();
}
