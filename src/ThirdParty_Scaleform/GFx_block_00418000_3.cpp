#include <windows.h>
#include <xmmintrin.h>

class GThread
{
  public:
    virtual bool Sleep(unsigned int seconds);
};

class GWaitable
{
  public:
    class HandlerArray
    {
      public:
        LONG refs;
        void CallWaitHandlers();
        void Release();
    };
    int pad[4];
    HandlerArray *handlers;
};
class FUN_004181F0_Class
{
  public:
    HANDLE unk0;
    char unk4;
    char pad5[3];
    int unk8;
    void FUN_004189B0(GWaitable *);
};
// Releases the handle and invokes wait handlers when the count reaches zero.

namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
struct RefThing
{
    int pad[3];
    int *unkC;
    int *FUN_00419080();
};
// Allocates a reference counter if absent, then increments it.

namespace GMemory
{
void __stdcall Free(void *);
}
typedef struct
{
    volatile unsigned a, b, c, d, e, f, g;
    void *mem;
    unsigned h;
    volatile unsigned word;
} Data;
// Clears fields and releases the owned allocation when its flags permit.

class GLock
{
  public:
    int pad0[2];
    HANDLE volatile unk8;
    ~GLock();
};

struct GSemaphoreHolder
{
    volatile LONG unk0;
    volatile LONG unk4;
    int unk8;
    unsigned unkC;
    void FUN_0041A920(LONG value);
};
void __fastcall FUN_0041A8A0(GSemaphoreHolder *self);
// Spins until the lock is acquired, then waits while tracking contenders.

typedef struct
{
    void **vtable;
} Object;
extern Object *DAT_00C1D9B8;

// Tests an object's virtual predicate and forwards it to the global handler.

// From src/ThirdParty_Scaleform/0x00418650_Sleep_GThread_UAE_NI_Z.cpp
// FUNCTION: 0x00418650
bool GThread::Sleep(unsigned int seconds)
{
    ::Sleep(seconds * 1000);
    return true;
}

// From src/ThirdParty_Scaleform/0x004189B0_FUN_004189B0.cpp
// FUNCTION: 0x004189B0
void FUN_004181F0_Class::FUN_004189B0(GWaitable *waitable)
{
    --unk8;
    int count = unk8;
    GWaitable::HandlerArray *array = waitable->handlers;
    GWaitable::HandlerArray *held = 0;
    if (array)
    {
        InterlockedExchangeAdd(&array->refs, 1);
        held = array;
    }
    BOOL result;
    if (unk4)
        result = ReleaseMutex(unk0);
    else
        result = ReleaseSemaphore(unk0, 1, 0);
    if (result && count == 0 && held)
        held->CallWaitHandlers();
    if (held)
        held->Release();
}

// From src/ThirdParty_Scaleform/0x00419080_FUN_00419080.cpp
// FUNCTION: 0x00419080
int *RefThing::FUN_00419080()
{
    if (!unkC)
    {
        int *p = (int *)GMemory::Alloc(8);
        if (p)
        {
            *p = 1;
            *((char *)p + 4) = 1;
        }
        else
            p = 0;
        unkC = p;
        if (!unkC)
            return 0;
    }
    ++*unkC;
    return unkC;
}

// From src/ThirdParty_Scaleform/0x00419CF0_FUN_00419CF0.cpp
// FUNCTION: 0x00419CF0
void __fastcall FUN_00419CF0(Data *p)
{
    p->a = 0;
    p->d = 0;
    p->c = 0;
    p->b = 0;
    p->e = 0;
    p->f = 0;
    p->g = 1;
    unsigned v = p->word;
    unsigned flags = v >> 30;
    p->h = 0;
    if (!flags || (!((unsigned char)(flags >> 1) & 1) || (v & 0x3fffffff) <= 0) && !(flags & 1))
    {
        p->word = v & 0xc0000000;
        if (p->mem)
            GMemory::Free(p->mem);
        p->mem = 0;
    }
}

// From src/ThirdParty_Scaleform/0x0041A840_GLock_GLock.cpp
// FUNCTION: 0x0041A840
GLock::~GLock()
{
    if (unk8)
        CloseHandle(unk8);
}

// From src/ThirdParty_Scaleform/0x0041A920_FUN_0041A920.cpp
// FUNCTION: 0x0041A920
void GSemaphoreHolder::FUN_0041A920(LONG value)
{
    for (unsigned i = 0; i < unkC; ++i)
    {
        if (InterlockedCompareExchange(&unk0, value, 0) == 0)
            return;
        _mm_pause();
    }
    FUN_0041A8A0(this);
    do
    {
        InterlockedExchangeAdd(&unk4, 1);
    } while (InterlockedCompareExchange(&unk0, value, 0) != 0);
    InterlockedExchangeAdd(&unk4, -1);
}

// From src/ThirdParty_Scaleform/0x0041B870_FUN_0041B870.cpp
// FUNCTION: 0x0041B870
int __stdcall FUN_0041B870(Object *object)
{
    if (object && ((bool(__thiscall *)(Object *))object->vtable[2])(object) && DAT_00C1D9B8)
        return ((int(__thiscall *)(Object *, Object *))DAT_00C1D9B8->vtable[1])(DAT_00C1D9B8, object);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0041B8B0_FUN_0041B8B0.cpp
// FUNCTION: 0x0041B8B0
int __stdcall FUN_0041B8B0(Object *object)
{
    if (object && ((bool(__thiscall *)(Object *))object->vtable[2])(object) && DAT_00C1D9B8)
        return ((int(__thiscall *)(Object *, Object *))DAT_00C1D9B8->vtable[3])(DAT_00C1D9B8, object);
    return 0;
}
