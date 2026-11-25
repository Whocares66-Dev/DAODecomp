#include "CVirtualMachine.h"
// Candidate for 0x00A320B0 CVirtualMachine::RunScriptSituation.

#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)




// FUNCTION: 0x00A320B0
int CVirtualMachine::RunScriptSituation(void** savedScript, int a, int b)
{
    stack.Clear();
    stack.sp = *(int*)*savedScript;
    stack.capacity = *(int*)((int)*savedScript + 8);
    stack.owner = this;
    stack.SaveStack((CVirtualMachineStack*)*savedScript, 0, 0);
    CVirtualMachineStack* old = (CVirtualMachineStack*)*savedScript;
    if (old != 0) {
        old->Clear();
        ::operator delete(old);
        *savedScript = 0;
    }
    returnDepth = 0;
    instructionCount = 0;
    if (PushScript((CVirtualMachineScript *)savedScript) == 0) {
        levelBaseDepth = scripts[nestingLevel].savedLevelBaseDepth;
        int d = scripts[nestingLevel].savedReturnDepth;
        returnDepth = d;
        if (d < 0) {
            returnDepth = 0;
        }
        if (returnDepth > 0x80) {
            returnDepth = 0x80;
        }
        int i = 0;
        if (0 < returnDepth) {
            int* p = returnAddresses;
            do {
                *p = scripts[nestingLevel].savedReturnAddresses[i];
                i = i + 1;
                p = p + 1;
            } while (i < returnDepth);
        }
        selfValid[nestingLevel] = b;
        selfId[nestingLevel] = a;
        if (implementer != 0) {
            implementer->selfValid = selfValid[nestingLevel];
            implementer->selfId = selfId[nestingLevel];
        }
        int r = RunLoadedScript((int)savedScript[2], 1);
        scripts[nestingLevel].Clear();
        nestingLevel = nestingLevel - 1;
        ((CVirtualMachineScript*)savedScript)->~CVirtualMachineScript();
        ::operator delete(savedScript);
        return r == 0;
    }
    ((CVirtualMachineScript*)savedScript)->~CVirtualMachineScript();
    ::operator delete(savedScript);
    return 0;
}
