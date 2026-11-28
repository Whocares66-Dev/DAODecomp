#include "GAcquireInterface.h" // verified class header (tools/adopt.py)
#include <new>
#include <windows.h>
#include <mmsystem.h>

typedef void(__thiscall *AddRefFunction)(void *);
typedef void(__fastcall *ReleaseFunction)(void *, int);
extern void *DAT_00C1D9B8;

class GThread;
struct Table;

struct HashTable
{
    Table *table;
    GMutex mutex;
    GWaitCondition cond;
    DWORD threadId;

    __forceinline HashTable() throw() : table(0), mutex(true, false)
    {
        threadId = GetCurrentThreadId();
    }

    void FUN_00972D00(GThread **key, unsigned hash);

    __forceinline void Add(GThread *key)
    {
        {
            GThread *entry = key;
            mutex.Lock();
            FUN_00972D00(&entry, (reinterpret_cast<unsigned>(key) >> 6) ^ reinterpret_cast<unsigned>(key));
        }
        mutex.Unlock();
    }
};

extern HashTable *volatile DAT_00C1D3E4;

// Registers a starting thread in the mutex-protected thread table, creating the
// table on first use.

struct GSemaphoreHolder
{
    int unk0;
    int unk4;
    volatile LONG hSemaphore;
};

// Lazily creates the semaphore at +8; the loser of a creation race closes its
// handle.

// From src/ThirdParty_Scaleform/0x00418100_GWaitable_Acquire.cpp
// FUNCTION: 0x00418100
bool GWaitable::Acquire(UInt delay)
{
    GWaitable *object = this;
    return GAcquireInterface::AcquireOneOfMultipleObjects(&object, 1, delay) == 0;
}

// From src/ThirdParty_Scaleform/0x00418C10_FUN_00418C10.cpp
// FUNCTION: 0x00418C10
void FUN_00418C10(GThread *volatile key)
{
    if (!DAT_00C1D3E4)
    {
        void *p = GMemory::Alloc(sizeof(HashTable));
        DAT_00C1D3E4 = p ? new (p) HashTable() : 0;
    }
    HashTable *state = DAT_00C1D3E4;
    GThread *thread = key;
    state->Add(thread);
}

// From src/ThirdParty_Scaleform/0x0041A8A0_FUN_0041A8A0.cpp
// FUNCTION: 0x0041A8A0
void __fastcall FUN_0041A8A0(GSemaphoreHolder *self)
{
    if (self->hSemaphore == 0)
    {
        HANDLE h = CreateSemaphoreA(0, 0, 0x7fffffff, 0);
        if (InterlockedCompareExchange(&self->hSemaphore, (LONG)h, 0) != 0)
            CloseHandle(h);
    }
}

// From src/ThirdParty_Scaleform/0x0041A900_FUN_0041A900.cpp
// FUNCTION: 0x0041A900
void __fastcall FUN_0041A900(long *p)
{
    long *count = p + 1;
    *p = 0;
    if (*count > 0)
        InterlockedExchangeAdd(count, -1);
}

// From src/ThirdParty_Scaleform/0x0041A9D0_FUN_0041A9D0.cpp
// FUNCTION: 0x0041A9D0
unsigned __int64 FUN_0041A9D0()
{
    return (unsigned __int64)timeGetTime() * 1000;
}

// From src/ThirdParty_Scaleform/0x0041B810_FUN_0041B810.cpp
// FUNCTION: 0x0041B810
void FUN_0041B810(void *value)
{
    if (value)
        (*(AddRefFunction **)((char *)value + 8))[0](value);
    if (DAT_00C1D9B8)
        (*(ReleaseFunction **)((char *)DAT_00C1D9B8 + 8))[1](DAT_00C1D9B8, 0);
    DAT_00C1D9B8 = value;
}
