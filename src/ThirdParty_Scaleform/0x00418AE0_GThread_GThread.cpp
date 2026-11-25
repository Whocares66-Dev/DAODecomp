#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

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
