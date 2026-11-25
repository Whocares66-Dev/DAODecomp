#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00418730
GThread::~GThread() throw()
{
    CleanupSystemThread();
    ThreadHandle = 0;
}
