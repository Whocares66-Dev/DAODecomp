// The fast x86 GLock: a spin lock on the owner thread id that falls back to a
// kernel semaphore when contended.
#include "gfx/GAtomic.h"
#include <xmmintrin.h>
#pragma inline_depth(0)

void ForceEmit_GLock_Locker_Dtor(GLock *lock)
{
    GLock::Locker locker(lock);
}

#pragma inline_depth()

// FUNCTION: 0x00416D60 GLock::Locker::~Locker

// FUNCTION: 0x0041A840
GLock::~GLock()
{
    if (hSemaphore)
        CloseHandle(hSemaphore);
}

// The processor count, read once: spinning only pays on more than one.
static UInt GLock_ProcessorCount = 0xFFFFFFFF;

// FUNCTION: 0x0041A860
void GLock::SetSpinMax(UInt maxCount)
{
    if (GLock_ProcessorCount == 0xFFFFFFFF)
    {
        SYSTEM_INFO info;
        GetSystemInfo(&info);
        GLock_ProcessorCount = info.dwNumberOfProcessors;
    }
    SpinMax = GLock_ProcessorCount > 1 ? maxCount : 0;
}

// Creates the semaphore on first contention; the loser of a race closes its
// own.
// FUNCTION: 0x0041A8A0
void GLock::AllocateKernelSemaphore()
{
    if (!hSemaphore)
    {
        HANDLE semaphore = CreateSemaphoreA(0, 0, 0x7FFFFFFF, 0);
        if (InterlockedCompareExchange((volatile LONG *)&hSemaphore, (LONG)semaphore, 0) != 0)
            CloseHandle(semaphore);
    }
}

// FUNCTION: 0x0041A8E0
GLock::GLock(UInt spinCount)
{
    RecursiveLockCount = 0;
    LockedThreadId.Value = 0;
    WaiterCount.Value = 0;
    hSemaphore = 0;
    SetSpinMax(spinCount);
}

// Releases ownership. The semaphore release of a waiting thread sits inside an
// assertion and so is compiled out: only the waiter count drops.
// FUNCTION: 0x0041A900
void GLock::PerfUnlock()
{
    LockedThreadId.Value = 0;
    if (WaiterCount.Load_Acquire() > 0)
        WaiterMinus();
}

// Spins SpinMax times, then waits on the kernel semaphore.
// FUNCTION: 0x0041A920
void GLock::PerfLock(DWORD threadId)
{
    for (UInt spin = 0; spin < SpinMax; spin++)
    {
        if (PerfLockImmediate(threadId))
            return;
        _mm_pause();
    }
    AllocateKernelSemaphore();
    do
    {
        WaiterPlus();
    } while (!PerfLockImmediate(threadId));
    WaiterMinus();
}

// FUNCTION: 0x0041A980
void GLock::Lock()
{
    DWORD threadId = GetCurrentThreadId();
    if (threadId != LockedThreadId.Value)
    {
        if (LockedThreadId.Value != 0 || !PerfLockImmediate(threadId))
            PerfLock(threadId);
    }
    RecursiveLockCount++;
}

// FUNCTION: 0x0041A9C0
void GLock::Unlock()
{
    if (--RecursiveLockCount == 0)
        PerfUnlock();
}
