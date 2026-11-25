#include "CVirtualMachine.h"
// Candidate for 0x00A30190 CVirtualMachine::DeleteScript.

#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)


namespace ECMemory
{
}



// FUNCTION: 0x00A30190
void CVirtualMachine::DeleteScript(CVirtualMachineScript* script)
{
    if (script != 0)
    {
        script->~CVirtualMachineScript();
        ::operator delete(script);
    }
}
