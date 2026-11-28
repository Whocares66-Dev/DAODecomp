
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
    void Wait(GMutex *mutex, int timeout);
};

class GSemaphore
{
  public:
    int pad0[6];
    int count;
    int unk1C;
    GMutex mutex;
    GWaitCondition condition;
    int operator+=(int value);
};

class GWaitable
{
  public:
    class HandlerArray
    {
      public:
        void CallWaitHandlers();
    };

    char pad0[0x10];
    HandlerArray *handlers;
    void CallWaitHandlers();
};

class GEvent
{
  public:
    void PulseEvent();
};

// Pulses the event when an entry reports a ready state.

// From src/ThirdParty_Scaleform/0x00417180_GSemaphore_operator.cpp
// FUNCTION: 0x00417180
int GSemaphore::operator+=(int value)
{
    mutex.Lock();
    while (unk1C + value > count)
        condition.Wait(&mutex, -1);
    unk1C += value;
    int result = unk1C;
    mutex.Unlock();
    return result;
}

// From src/ThirdParty_Scaleform/0x00417690_GWaitable_CallWaitHandlers.cpp
// FUNCTION: 0x00417690
void GWaitable::CallWaitHandlers()
{
    if (handlers != 0)
    {
        handlers->CallWaitHandlers();
    }
}

// From src/ThirdParty_Scaleform/0x00417ED0_FUN_00417ED0.cpp
// FUNCTION: 0x00417ED0
void FUN_00417ED0(void **entries)
{
    unsigned i = 0;
    while (i < (unsigned)entries[1])
    {
        void *entry = ((void **)entries[0])[i];
        void *object = ((void *(__thiscall *)(void *))(*(void ***)entry)[2])(entry);
        if (((bool(__thiscall *)(void *))(*(void ***)object)[1])(object))
        {
            ((GEvent *)entries[2])->PulseEvent();
            return;
        }
        ++i;
    }
}
