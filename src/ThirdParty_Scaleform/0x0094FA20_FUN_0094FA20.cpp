// Destroys the task object and frees it when bit 0 of the flag is set.
#include "GFxLoadXMLTask.h"  // verified class header (tools/adopt.py)

// The out-of-line destructor used by this deleting-destructor entry point.
void __fastcall DestroyGFxLoadXMLTask(GFxLoadXMLTask* task);

// FUNCTION: 0x0094FA20
GFxLoadXMLTask* __fastcall FUN_0094FA20(GFxLoadXMLTask* task, void*, unsigned char flags)
{
    DestroyGFxLoadXMLTask(task);
    if (flags & 1) {
        GMemory::Free(task);
    }
    return task;
}

