#include "GAcquireInterface.h" // verified class header (tools/adopt.py)
#include <process.h>
#include <windows.h>

void __fastcall FUN_00418630(char *);
void FUN_00418C10(void *);
void FUN_00418C90(void *);
unsigned int __stdcall FUN_00418D50(void *);

// From src/ThirdParty_Scaleform/0x00418730_GThread_GThread.cpp
// FUNCTION: 0x00418730
GThread::~GThread() throw()
{
    CleanupSystemThread();
    ThreadHandle = 0;
}

// FUNCTION: 0x00418770
bool GThread::IsFinished() const
{
    return (ThreadFlags.Value >> 1) & 1;
}

// FUNCTION: 0x00418780
bool GThread::IsSuspended() const
{
    return SuspendCount.Value > 0;
}

// FUNCTION: 0x00418790
GThread::ThreadState GThread::GetThreadState() const
{
    if (IsSuspended())
        return Suspended;
    if (((unsigned char)ThreadFlags.Value & 1) != 0)
        return Running;
    return NotRunning;
}

// FUNCTION: 0x004188B0
bool GThread::Resume()
{
    if (ThreadFlags.Value & 1)
    {
        LONG count = InterlockedExchangeAdd(reinterpret_cast<volatile LONG *>(&SuspendCount.Value), -1);
        if (count >= 1)
        {
            if (count == 1 && ResumeThread(ThreadHandle) == (DWORD)-1)
                return false;
            return true;
        }
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x00418950_GThread_SetExitFlag.cpp
// FUNCTION: 0x00418950
void GThread::SetExitFlag(bool exitFlag)
{
    if (exitFlag)
        ThreadFlags |= GFC_THREAD_EXIT;
    else
        ThreadFlags &= ~GFC_THREAD_EXIT;
}

// FUNCTION: 0x00418980
bool GThread::Suspend()
{
    if ((ThreadFlags.Value & 1) && SuspendThread(ThreadHandle) != 0xffffffff)
    {
        InterlockedExchangeAdd(reinterpret_cast<volatile LONG *>(&SuspendCount.Value), 1);
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x00418AE0_GThread_GThread.cpp
// FUNCTION: 0x00418AE0
GThread::GThread(UPInt stackSize, int processor) throw() : GWaitable(1)
{
    ThreadFlags = 0;
    ThreadHandle = 0;
    ExitCode = 0;
    SuspendCount = 0;
    StackSize = stackSize;
    ThreadFunction = 0;
    UserHandle = 0;
    Processor = processor;
}

// From src/ThirdParty_Scaleform/0x00418DC0_GThread_Start.cpp
// FUNCTION: 0x00418DC0
bool GThread::Start(ThreadState initialState)
{
    if (!initialState)
        return false;
    if (GetThreadState() && !Wait(-1))
        return false;
    CleanupSystemThread();
    AddRef();
    FUN_00418C10(this);
    ExitCode = 0;
    SuspendCount = 0;
    ThreadFlags = initialState != Running ? GFC_THREAD_START_SUSPENDED : 0;
    ThreadHandle = (void *)_beginthreadex(0, StackSize, FUN_00418D50, this, 0, 0);
    if (!ThreadHandle)
    {
        ThreadFlags = 0;
        Release();
        FUN_00418C90(this);
        return false;
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x00418EE0_GThread_GThread.cpp
// FUNCTION: 0x00418EE0
GThread::GThread(ThreadFn threadFunction, void *userHandle, UPInt stackSize, int processor,
                 ThreadState initialState) throw()
    : GWaitable(1)
{
    ThreadFlags = 0;
    ThreadHandle = 0;
    ExitCode = 0;
    SuspendCount = 0;
    StackSize = stackSize;
    Processor = processor;
    ThreadFunction = threadFunction;
    UserHandle = userHandle;
    if (initialState != NotRunning)
        Start(initialState);
}
