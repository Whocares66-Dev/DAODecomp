// Candidate for 0x00A320B0 CVirtualMachine::RunScriptSituation.

#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
// Complete the dependency's missing SaveStack declaration without changing its layout.
// The macro is scoped to this header, which supplies the Clear declarations.
#define Clear() Clear(); void SaveStack(CVirtualMachineStack* s, int a, int b)
#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)
#undef Clear
class CVirtualMachine;

// The verified stack declaration exposes Clear; retain the embedded stack storage.
class CVirtualMachineStackStorage : public CVirtualMachineStack {
public:
    int sp;
    int pad0;
    int capacity;
    int pad1[2];
    CVirtualMachine* owner;
};

void __cdecl operator_delete(void* p);

class CVirtualMachine {
public:
    int pad0[0x60 / 4];
    int instructionCount;
    int nestingLevel;
    CVirtualMachineScript scripts[10];
    int selfValid[10];
    int selfId[10];
    CVirtualMachineStackStorage stack;
    int returnDepth;
    int levelBaseDepth;
    int pad1;
    int returnAddresses[128];
    int pad2[3];
    CVirtualMachineCmdImplementer* implementer;
    int PushScript(void* scriptState);
    int RunLoadedScript(int param, char keep);
    int RunScriptSituation(void** savedScript, int a, int b);
};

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
        operator_delete(old);
        *savedScript = 0;
    }
    returnDepth = 0;
    instructionCount = 0;
    if (PushScript(savedScript) == 0) {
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
        operator_delete(savedScript);
        return r == 0;
    }
    ((CVirtualMachineScript*)savedScript)->~CVirtualMachineScript();
    operator_delete(savedScript);
    return 0;
}
