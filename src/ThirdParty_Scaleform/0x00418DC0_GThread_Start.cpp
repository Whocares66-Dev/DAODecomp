#include <process.h>
#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

void __fastcall FUN_00418630(char*);
void FUN_00418C10(void*);
void FUN_00418C90(void*);
unsigned int __stdcall FUN_00418D50(void*);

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
    ThreadHandle = (void*)_beginthreadex(0, StackSize, FUN_00418D50, this, 0, 0);
    if (!ThreadHandle) {
        ThreadFlags = 0;
        Release();
        FUN_00418C90(this);
        return false;
    }
    return true;
}
