#include <windows.h>

typedef int(__fastcall *Callback)(void *);
extern Callback **DAT_00BF0DDC;
extern unsigned DAT_00BF0E28;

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
    int unk0[4];
    void NotifyAll();
};

class GWaitable
{
  public:
    class HandlerArray
    {
      public:
        volatile LONG RefCount;
        void CallWaitHandlers();
        void Release();
    };
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    HandlerArray *pHandlers;
};

class GEvent : public GWaitable
{
  public:
    int pad14;
    volatile bool state;
    volatile bool stateWait;
    GMutex mutex;
    GWaitCondition waitCondition;
    void SetEvent();
};

struct FUN_00418210_Object
{
    int pad0;
    int pad4;
    struct
    {
        volatile unsigned unk0;

        __forceinline operator unsigned() const
        {
            return unk0;
        }
    } unk8;

    bool FUN_00418210() const;
};

// Tests whether the mutex implementation field at offset 8 is zero.

class GMemory
{
  public:
    static void __stdcall Free(void *);
};
struct HandleNode
{
    HANDLE handle;
    HandleNode *next;
};
class GLock
{
  public:
    ~GLock();
    void FUN_004182E0();
    int pad[5];
    HandleNode *unk14;
    int unk18;
    int unk1C;
};
// Closes and frees all handle nodes, then destroys the lock.

class GThread
{
  public:
    virtual int Run();
    char pad4[0x2c];
    int(__cdecl *unk30)(GThread *, void *);
    void *unk34;
};

struct FUN_00418F70_Object
{
    virtual ~FUN_00418F70_Object();
    volatile int unk04;
    void FUN_00418F70();
};
// Decrements the reference count and deletes the object at zero.

// Stand-in for the array's base: Resize lives here (GArrayDataBase<?>::Resize).
class GArrayDataBase
{
  public:
    void Resize(unsigned int newSize);
};

// Array of 4-byte elements: data pointer at +0, count at +4.
class GArrayStub : public GArrayDataBase
{
  public:
    unsigned int *data;
    unsigned int count;
    // Copies the elements of another array of 4-byte values into this one
    // (resizing first).
    void Assign(const GArrayStub *other);
};

// From src/ThirdParty_Scaleform/0x00418060_GEvent_SetEvent.cpp
// FUNCTION: 0x00418060
void GEvent::SetEvent()
{
    mutex.Lock();
    state = true;
    stateWait = false;
    waitCondition.NotifyAll();
    GWaitable::HandlerArray *h = pHandlers;
    GWaitable::HandlerArray *p = 0;
    if (h)
    {
        InterlockedExchangeAdd((LONG *)h, 1);
        p = h;
    }
    mutex.Unlock();
    if (p)
    {
        p->CallWaitHandlers();
        p->Release();
    }
}

// From src/ThirdParty_Scaleform/0x00418210_FUN_00418210.cpp
// FUNCTION: 0x00418210
bool FUN_00418210_Object::FUN_00418210() const
{
    return unk8 == 0;
}

// From src/ThirdParty_Scaleform/0x004182E0_FUN_004182E0.cpp
// FUNCTION: 0x004182E0
void GLock::FUN_004182E0()
{
    HandleNode *node = unk14;
    while (node)
    {
        HandleNode *current = node;
        node = node->next;
        CloseHandle(current->handle);
        GMemory::Free(current);
    }
    unk14 = 0;
    unk1C = 0;
    unk18 = 0;
    this->GLock::~GLock();
}

// From src/ThirdParty_Scaleform/0x00418610_GThread_Run.cpp
// FUNCTION: 0x00418610
int GThread::Run()
{
    if (unk30)
        return unk30(this, unk34);
    return 0;
}

// From src/ThirdParty_Scaleform/0x004186A0_FUN_004186A0.cpp
// FUNCTION: 0x004186A0
int *__fastcall FUN_004186A0(volatile int **value)
{
    volatile int *p = *value;
    if (p == 0)
        return 0;
    return (int *)*p;
}

// From src/ThirdParty_Scaleform/0x004188F0_FUN_004188F0.cpp
// FUNCTION: 0x004188F0
unsigned int __fastcall FUN_004188F0(volatile long *value, void *, unsigned int mask)
{
    long oldValue;
    long newValue;
    do
    {
        oldValue = *value;
        newValue = oldValue & mask;
    } while (InterlockedCompareExchange(value, newValue, oldValue) != oldValue);
    return newValue;
}

// From src/ThirdParty_Scaleform/0x00418920_FUN_00418920.cpp
// FUNCTION: 0x00418920
long __fastcall FUN_00418920(volatile long *value, void *, long bits)
{
    long oldValue, newValue;
    do
    {
        oldValue = *value;
        newValue = oldValue | bits;
    } while (InterlockedCompareExchange(value, newValue, oldValue) != oldValue);
    return newValue;
}

// From src/ThirdParty_Scaleform/0x00418F70_FUN_00418F70.cpp
// FUNCTION: 0x00418F70
void FUN_00418F70_Object::FUN_00418F70()
{
    --unk04;
    if (unk04 == 0)
        delete this;
}

// From src/ThirdParty_Scaleform/0x00419130_FUN_00419130.cpp
// FUNCTION: 0x00419130
void __fastcall FUN_00419130(int *object)
{
    if (InterlockedExchangeAdd((LONG *)(object + 1), -1) - 1 == 0 && object)
        ((void(__thiscall *)(int *, int))(*(void ***)object)[0])(object, 1);
}

// From src/ThirdParty_Scaleform/0x00419260_FUN_00419260.cpp
// FUNCTION: 0x00419260
int FUN_00419260()
{
    Callback **const p = DAT_00BF0DDC;
    Callback f = (*p)[6];
    return f(p);
}

// From src/ThirdParty_Scaleform/0x00419CC0_FUN_00419CC0.cpp
// FUNCTION: 0x00419CC0
void GArrayStub::Assign(const GArrayStub *other)
{
    Resize(other->count);
    for (unsigned int i = 0; i < count; i++)
    {
        data[i] = other->data[i];
    }
}

// From src/ThirdParty_Scaleform/0x0041A860_FUN_0041A860.cpp
// FUNCTION: 0x0041A860
void __fastcall FUN_0041A860(void *self, void *, unsigned value)
{
    if (DAT_00BF0E28 == 0xffffffff)
    {
        SYSTEM_INFO info;
        GetSystemInfo(&info);
        DAT_00BF0E28 = info.dwNumberOfProcessors;
    }
    *(unsigned *)((char *)self + 12) = DAT_00BF0E28 > 1 ? value : 0;
}
