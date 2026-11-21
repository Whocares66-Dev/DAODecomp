// Candidate for 0x00A30190 CVirtualMachine::DeleteScript.

#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)


namespace ECMemory
{
    void operator_delete(void* p);
}

class CVirtualMachine
{
public:
    void DeleteScript(CVirtualMachineScript* script);
};

// FUNCTION: 0x00A30190
void CVirtualMachine::DeleteScript(CVirtualMachineScript* script)
{
    if (script != 0)
    {
        script->~CVirtualMachineScript();
        ECMemory::operator_delete(script);
    }
}
