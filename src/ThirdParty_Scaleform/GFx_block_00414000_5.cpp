#include <windows.h>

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
    int operator++(int);
};

class GMemory
{
  public:
    static void __stdcall Free(void *);
};
class GLock
{
  public:
    char data[4];
    void Lock();
    void Unlock();
};
class GWaitable
{
  public:
    class HandlerArray
    {
      public:
        struct Handler
        {
            void(__cdecl *func)(void *);
            void *data;
        };
        class Array
        {
          public:
            Handler *data;
            unsigned size;
            unsigned capacity;
            void FUN_00417370(Array *);
            void FUN_004172D0(int);
        };
        volatile LONG RefCount;
        Array array;
        GLock lock;
        void CallWaitHandlers();
    };
};

class GEvent
{
  public:
    void PulseEvent();
};
typedef struct
{
    void *unk0;
    unsigned unk4;
    GEvent *unk8;
    void **unkC;
} Args;
typedef bool(__thiscall *Callback)(void *);

// Checks each registered object and pulses the event when all succeed.

// From src/ThirdParty_Scaleform/0x00417130_GSemaphore_operator.cpp
// FUNCTION: 0x00417130
int GSemaphore::operator++(int)
{
    mutex.Lock();
    while (unk1C >= count)
        condition.Wait(&mutex, -1);
    ++unk1C;
    int result = unk1C;
    mutex.Unlock();
    return result;
}

// From
// src/ThirdParty_Scaleform/0x004175D0_GWaitable_HandlerArray_CallWaitHandlers.cpp
// FUNCTION: 0x004175D0
void GWaitable::HandlerArray::CallWaitHandlers()
{
    GLock *locked = &lock;
    locked->Lock();
    if (array.size == 0)
    {
        locked->Unlock();
        return;
    }
    if (array.size == 1)
    {
        array.data[0].func(array.data[0].data);
        locked->Unlock();
        return;
    }
    {
        Array copy = {0, 0, 0};
        copy.FUN_00417370(&array);
        unsigned count = copy.size;
        unsigned i = 0;
        if (i < count)
        {
            Handler *data = copy.data;
            do
            {
                data[i].func(data[i].data);
                ++i;
            } while (i < count);
            locked = *(GLock *volatile *)&locked;
        }
        copy.FUN_004172D0(0);
        if (copy.data)
            GMemory::Free(copy.data);
    }
    locked->Unlock();
}

// From src/ThirdParty_Scaleform/0x00417CE0_FUN_00417CE0.cpp
// FUNCTION: 0x00417CE0
void FUN_00417CE0(Args *p)
{
    for (unsigned i = 0; i < p->unk4; ++i)
    {
        void *obj = p->unkC[i];
        if (!(*(Callback **)obj)[1](obj))
            return;
    }
    p->unk8->PulseEvent();
}
