#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00418EE0
GThread::GThread(ThreadFn threadFunction, void* userHandle, UPInt stackSize, int processor, ThreadState initialState) throw() : GWaitable(1)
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
