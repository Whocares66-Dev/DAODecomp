#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00418950
void GThread::SetExitFlag(bool exitFlag)
{
    if (exitFlag)
        ThreadFlags |= GFC_THREAD_EXIT;
    else
        ThreadFlags &= ~GFC_THREAD_EXIT;
}
