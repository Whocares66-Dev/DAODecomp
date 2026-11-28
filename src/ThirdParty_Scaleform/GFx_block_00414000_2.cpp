#include <string.h>

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}

namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Element
{
    virtual void f0();
    virtual void f1();
    virtual Element *f2();
};
struct Storage
{
    Element **items;
    Element *local[32];
    void *FUN_00416E40(Element **source, unsigned count);
};
// Copies virtual results into inline or allocated storage.

class GMutex
{
  public:
    int unk0[5];
    void Lock();
    void Unlock();
};

class GEvent
{
  public:
    int unk0[6];
    volatile bool unk18;
    volatile bool unk19;
    GMutex mutex;
    void ResetEvent();
};

class FUN_00417030_Type
{
  public:
    int pad[6];
    int unk18;
    int unk1C;
    int GetDifference();
};

class GSemaphore
{
  public:
    int pad0[5];
    int GetDifference() const;
    virtual bool IsSignaled() const;
    virtual bool CanAcquire();
};

class GLock
{
  public:
    void Lock();
    void Unlock();
};
struct WaitHandler
{
    void (*callback)(void *);
    void *context;
};
struct HandlerList
{
    WaitHandler *data;
    unsigned count;
    void FUN_004172D0(int);
};
struct HandlerStorage
{
    int unk0;
    HandlerList handlers;
    int unkC;
    GLock lock;
};
class GWaitable
{
  public:
    int unk0, unk4, unk8, unkC;
    HandlerStorage *handlers;
    bool RemoveWaitHandler(void (*callback)(void *), void *context);
};

// From src/ThirdParty_Scaleform/0x00416D80_FUN_00416D80.cpp
// FUNCTION: 0x00416D80
void *FUN_00416D80(unsigned int size)
{
    unsigned int *p = (unsigned int *)GMemory::Alloc(size);
    if (p != 0)
    {
        p[1] = 0x56471e89;
        p[2] = 0x9fe1234a;
    }
    return p;
}

// From src/ThirdParty_Scaleform/0x00416E40_FUN_00416E40.cpp
// FUNCTION: 0x00416E40
void *Storage::FUN_00416E40(Element **source, unsigned count)
{
    items = count > 32 ? (Element **)GMemory::Alloc(count * 4) : local;
    for (unsigned i = 0; i < count; ++i)
        items[i] = source[i]->f2();
    return this;
}

// From src/ThirdParty_Scaleform/0x00416FD0_ResetEvent_GEvent_QAEXXZ.cpp
// FUNCTION: 0x00416FD0
void GEvent::ResetEvent()
{
    mutex.Lock();
    unk18 = 0;
    unk19 = 0;
    mutex.Unlock();
}

// From src/ThirdParty_Scaleform/0x004171D0_GSemaphore_CanAcquire.cpp
// FUNCTION: 0x004171D0
bool GSemaphore::CanAcquire()
{
    return ((FUN_00417030_Type *)((char *)this - 0x14))->GetDifference() > 0;
}

// From src/ThirdParty_Scaleform/0x00417420_GWaitable_RemoveWaitHandler.cpp
// FUNCTION: 0x00417420
bool GWaitable::RemoveWaitHandler(void (*callback)(void *), void *context)
{
    if (!handlers)
        return false;
    GLock *lock = &handlers->lock;
    bool found = false;
    lock->Lock();
    HandlerStorage *current = handlers;
    for (unsigned i = 0; i < current->handlers.count; ++i)
    {
        if (current->handlers.data[i].callback == callback && current->handlers.data[i].context == context)
        {
            HandlerList *list = &current->handlers;
            if (list->count == 1)
                list->FUN_004172D0(0);
            else
            {
                WaitHandler *dst = list->data + i;
                memmove(dst, dst + 1, (list->count - i - 1) * sizeof(WaitHandler));
                --list->count;
            }
            found = true;
            break;
        }
    }
    lock->Unlock();
    return found;
}
