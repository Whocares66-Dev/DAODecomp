
typedef void(__thiscall *Callback)(void *);

class GMemory
{
  public:
    static void __stdcall Free(void *ptr);
};

class GNewOverrideBase
{
  public:
    static void __cdecl operator delete(void *ptr);
};

typedef struct
{
    void *unk0;
    void *unk4;
    bool(__thiscall *unk8)(void *);
    void(__thiscall *unkC)(void *);
    void(__thiscall *unk10)(void *);
} VTable;
typedef struct
{
    VTable *vtable;
} Object;
// Invokes the first operation on each object, then commits or rolls back.

namespace ResultInterface
{
typedef struct
{
    virtual void vf00();
    virtual void vf04();
    virtual bool vf08();
    virtual void vf0C();
} Type;
} // namespace ResultInterface
namespace EntryInterface
{
typedef struct
{
    virtual void vf00();
    virtual void vf04();
    virtual ResultInterface::Type *vf08();
} Type;
} // namespace EntryInterface
// Finds the first entry whose returned object passes its test and invokes its
// action.

class GMutex
{
  public:
    int unk0[7];
    void Lock();
    void Unlock();
};
class GWaitCondition
{
  public:
    void Wait(GMutex *, unsigned int);
};
class GEvent
{
  public:
    int unk0[6];
    volatile bool unk18;
    volatile bool unk19;
    GMutex mutex;
    GWaitCondition waitCondition;
    bool Wait(unsigned int);
};

class FUN_00417030_Type
{
  public:
    int pad[6];
    int unk18;
    int unk1C;
    int GetDifference();
};

// best attempt, score 4 (0 = match), GPT-6 Luna (Codex): NAME: 0x00417040
// ?ObtainSemaphore@GSemaphore@@QAE_NHI@Z cannot be right because it is the
// literal mangled symbol and not a C++ name; all 13 bytes match using
// GSemaphore::ObtainSemaphore.
class GSemaphore
{
  public:
    bool ObtainSemaphore(int count, int timeout);
    virtual bool TryAcquire();
};

// Copies the 8-byte entries of another array into this one, resizing this array
// first.

struct Entry8
{
    unsigned lo;
    unsigned hi;
};

// Stand-in for the class (unknown): data at +0, count at +4.
class StandInArray8
{
  public:
    Entry8 *items;  // +0
    unsigned count; // +4
    void FUN_004172D0(unsigned n);
    void CopyFrom(StandInArray8 *other);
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
    int count;
    void Resize(int count);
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
    HandlerStorage *pHandlers;
    bool AddWaitHandler(void (*callback)(void *), void *context);
};

// From src/ThirdParty_Scaleform/0x00416D70_GNewOverrideBase_operatordelete.cpp
// FUNCTION: 0x00416D70
void __cdecl GNewOverrideBase::operator delete(void *ptr)
{
    GMemory::Free(ptr);
}

// From src/ThirdParty_Scaleform/0x00416DA0_FUN_00416DA0.cpp
// FUNCTION: 0x00416DA0
void __stdcall FUN_00416DA0(char *data, int stride, int count, Callback callback)
{
    data += stride * count;
    while (--count >= 0)
    {
        data -= stride;
        callback(data);
    }
}

// From src/ThirdParty_Scaleform/0x00416E90_FUN_00416E90.cpp
// FUNCTION: 0x00416E90
bool FUN_00416E90(Object **objects, unsigned count)
{
    unsigned i = 0;
    for (; i < count; ++i)
    {
        if (!objects[i]->vtable->unk8(objects[i]))
            break;
    }
    if (i == count)
    {
        for (i = 0; i < count; ++i)
            objects[i]->vtable->unkC(objects[i]);
        return true;
    }
    while (i > 0)
    {
        --i;
        objects[i]->vtable->unk10(objects[i]);
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x00416F00_FUN_00416F00.cpp
// FUNCTION: 0x00416F00
unsigned FUN_00416F00(EntryInterface::Type **entries, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
    {
        ResultInterface::Type *result = entries[i]->vf08();
        if (result->vf08())
        {
            result->vf0C();
            return i;
        }
    }
    return (unsigned)-1;
}

// From src/ThirdParty_Scaleform/0x00416F50_GEvent_Wait.cpp
// FUNCTION: 0x00416F50
bool GEvent::Wait(unsigned int timeout)
{
    mutex.Lock();
    if (timeout)
    {
        if (timeout != 0xffffffff)
        {
            if (!unk18)
                waitCondition.Wait(&mutex, timeout);
        }
        else
        {
            while (!unk18)
                waitCondition.Wait(&mutex, 0xffffffff);
        }
    }
    bool result = unk18;
    if (unk19)
    {
        unk19 = false;
        unk18 = false;
    }
    mutex.Unlock();
    return result;
}

// From src/ThirdParty_Scaleform/0x00417030_FUN_00417030.cpp
// FUNCTION: 0x00417030
int FUN_00417030_Type::GetDifference()
{
    int lower = *(volatile int *)&unk1C;
    return unk18 - lower;
}

// From src/ThirdParty_Scaleform/0x004171F0_GSemaphore_TryAcquire.cpp
// FUNCTION: 0x004171F0
bool GSemaphore::TryAcquire()
{
    return ((GSemaphore *)((char *)this - 0x14))->ObtainSemaphore(1, 0);
}

// From src/ThirdParty_Scaleform/0x00417370_FUN_00417370.cpp
// FUNCTION: 0x00417370
void StandInArray8::CopyFrom(StandInArray8 *other)
{
    FUN_004172D0(other->count);
    for (unsigned i = 0; i < count; ++i)
    {
        unsigned off = i * 8;
        Entry8 *s = (Entry8 *)((char *)other->items + off);
        Entry8 *d = (Entry8 *)((char *)items + off);
        d->lo = s->lo;
        d->hi = s->hi;
    }
}

// From src/ThirdParty_Scaleform/0x004173C0_GWaitable_AddWaitHandler.cpp
// FUNCTION: 0x004173C0
bool GWaitable::AddWaitHandler(void (*callback)(void *), void *context)
{
    HandlerStorage *handlers = pHandlers;
    if (!handlers)
        return false;
    handlers->lock.Lock();
    HandlerStorage *current = pHandlers;
    HandlerList *list = &current->handlers;
    int count = list->count + 1;
    list->Resize(count);
    WaitHandler *item = list->data + count - 1;
    item->callback = callback;
    item->context = context;
    handlers->lock.Unlock();
    return true;
}
