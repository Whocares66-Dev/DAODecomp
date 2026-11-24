#include <windows.h>
#include "CVirtualMachineScript.h"

class CVirtualMachine;
class Stub;
class CVirtualMachineStack;


class Stub {
public:
    int GetDword_0x0();
    Stub* ClearFiveDwords();
};

class CVirtualMachine {
public:
    int pad0[0x64 / 4];
    int nestingLevel;                 // +0x64
    CVirtualMachineScript scripts[10];// +0x68
    int pad1[(0x1738 - 0x68 - 0x240 * 10) / 4];
    CVirtualMachineStack stack;       // +0x1738
    int returnDepth;                  // +0x1750
    int levelBaseDepth;               // +0x1754
    int pad3;                         // +0x1758
    int returnAddresses[128];         // +0x175C
    int resumeAddress;                // +0x195C
    int stateLocalsBytes;             // +0x1960
    int stateGlobalsBytes;            // +0x1964
    int StackPopCommand(CVirtualMachineScript** out);
};

// FUNCTION: 0x00A2FD10
int CVirtualMachine::StackPopCommand(CVirtualMachineScript** out)
{
    CVirtualMachineScript* s = new CVirtualMachineScript();
    *out = s;
    s->unk214 = 0;
    CVirtualMachineScript* t = *(CVirtualMachineScript* volatile*)out;
    t->startAddress = resumeAddress;
    (*out)->savedSp = stack.GetDword_0x0();
    CVirtualMachineStack* st = (CVirtualMachineStack*)::operator new(0x18);
    (*out)->savedStack = st ? (CVirtualMachineStack*)((Stub*)st)->ClearFiveDwords() : 0;
    *(CVirtualMachine**)((char*)(*out)->savedStack + 0x14) = this;
    (*out)->savedStack->SaveStack(&stack, stateLocalsBytes, stateGlobalsBytes);
    (*out)->name = scripts[nestingLevel].name;
    (*out)->savedLevelBaseDepth = levelBaseDepth;
    (*out)->savedReturnDepth = returnDepth;

    for (int i = 0; i < 128; ++i) (*out)->savedReturnAddresses[i] = returnAddresses[i];
    return 1;
}
