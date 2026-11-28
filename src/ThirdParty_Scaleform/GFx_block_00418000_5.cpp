#include <windows.h>

class GThread
{
  public:
    static int GetCPUCount();
};

struct GMutex
{
    void Lock();
    void Unlock();
};
struct GWaitCondition
{
    void Wait(GMutex *, int);
};
int *__fastcall FUN_004186A0(volatile int **value);

struct Waiter
{
    volatile int *value;
    GMutex mutex;
    char pad[0x1b];
    GWaitCondition condition;
    void Run();
};

extern void *DAT_00BF0DDC;
extern char DAT_00C1D430;
class GMemory
{
  public:
    static void __stdcall SetAllocator(void *allocator);
};

class GLock
{
  public:
    volatile LONG unk0;
    int unk4;
    HANDLE volatile unk8;
    int unkC;
    int unk10;
    void FUN_0041A920(unsigned int threadId);
    void Lock();
};

// From src/ThirdParty_Scaleform/0x00418680_GetCPUCount_GThread_SAHXZ.cpp
// FUNCTION: 0x00418680
int GThread::GetCPUCount()
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors;
}

// From src/ThirdParty_Scaleform/0x00418BD0_FUN_00418BD0.cpp
// FUNCTION: 0x00418BD0
void Waiter::Run()
{
    mutex.Lock();
    while (FUN_004186A0(&value) != 0)
        condition.Wait(&mutex, -1);
    mutex.Unlock();
}

// From src/ThirdParty_Scaleform/0x004191A0_GMemory_SetAllocator.cpp
// FUNCTION: 0x004191A0
void __stdcall GMemory::SetAllocator(void *allocator)
{
    DAT_00BF0DDC = allocator;
    if (allocator == 0)
    {
        DAT_00BF0DDC = &DAT_00C1D430;
    }
}

// From src/ThirdParty_Scaleform/0x0041A980_GLock_Lock.cpp
// FUNCTION: 0x0041A980
void GLock::Lock()
{
    DWORD threadId = GetCurrentThreadId();
    if (threadId != unk0)
    {
        if (unk0 != 0 || InterlockedCompareExchange(&unk0, threadId, 0) != 0)
            FUN_0041A920(threadId);
    }
    ++unk10;
}
