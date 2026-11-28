#include <new>

class GMutex
{
  public:
    void Lock();
    void Unlock();
};

class GEvent
{
  public:
    int unk0;
    volatile bool unk4;
    volatile bool unk5;
    unsigned short pad6;
    GMutex mutex;
    bool TryAcquireCommit();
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
};

class GMemory
{
  public:
    static void __stdcall Free(void *ptr);
};

struct Handler
{
    void(__cdecl *function)(void *);
    void *context;

    Handler() : function(0), context(0)
    {
    }
};

struct ArrayData
{
    Handler *data;
    unsigned size;
    unsigned capacity;

    void FUN_004172D0(unsigned newSize);
    void FUN_00933B10(unsigned requestedCapacity);

    __forceinline void ClearCapacity()
    {
        unsigned flags = capacity >> 30;
        if (flags)
        {
            bool fixedCapacity = ((capacity >> 31) & 1) != 0;
            if (fixedCapacity && (capacity & 0x3fffffff) > 0)
                return;
            if (flags & 1)
                return;
        }

        static_cast<volatile unsigned &>(capacity) = capacity & 0xc0000000;
        Handler *buffer = static_cast<Handler *volatile &>(data);
        if (buffer)
            GMemory::Free(buffer);
        data = 0;
    }
};

// Resizes the array and clears the callback and context of each newly added
// handler.

class GWaitable;
class WaitHandlerList
{
  public:
    GWaitable **items;
    unsigned count;
    bool FUN_004174D0(void (*callback)(void *));
};

class GWaitable
{
  public:
    bool AddWaitHandler(void (*callback)(void *), void *context);
    void RemoveWaitHandler(void *callback, WaitHandlerList *context);
};

// Adds the callback to every waitable, rolling back earlier registrations on
// failure.

// From src/ThirdParty_Scaleform/0x00417000_GEvent_TryAcquireCommit.cpp
// FUNCTION: 0x00417000
bool GEvent::TryAcquireCommit()
{
    mutex.Lock();
    if (unk5)
    {
        unk5 = false;
        unk4 = false;
    }
    mutex.Unlock();
    return true;
}

// From src/ThirdParty_Scaleform/0x00417200_GSemaphore_IsSignaled.cpp
// FUNCTION: 0x00417200
bool GSemaphore::IsSignaled() const
{
    return ((FUN_00417030_Type *)this)->GetDifference() > 0;
}

// From src/ThirdParty_Scaleform/0x004172D0_FUN_004172D0.cpp
// FUNCTION: 0x004172D0
void ArrayData::FUN_004172D0(unsigned newSize)
{
    unsigned oldSize = size;
    unsigned oldCapacity = capacity & 0x3fffffff;
    size = newSize;

    if (!newSize)
    {
        ClearCapacity();
    }
    else if (newSize > oldCapacity || newSize <= (oldCapacity >> 1))
    {
        FUN_00933B10(newSize + (newSize >> 2));
    }

    for (unsigned i = oldSize; i < newSize; ++i)
    {
        new (data + i) Handler;
    }
}

// From src/ThirdParty_Scaleform/0x004174D0_FUN_004174D0.cpp
// FUNCTION: 0x004174D0
bool WaitHandlerList::FUN_004174D0(void (*callback)(void *))
{
    unsigned added = 0;
    if (count > 0)
    {
        do
        {
            if (!items[added]->AddWaitHandler(callback, this))
            {
                while (added > 0)
                {
                    --added;
                    items[added]->RemoveWaitHandler((void *)callback, this);
                }
                return false;
            }
            ++added;
        } while (added < count);
    }
    return true;
}
