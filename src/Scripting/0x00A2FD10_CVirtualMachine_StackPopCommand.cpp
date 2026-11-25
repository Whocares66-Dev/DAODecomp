#include "CVirtualMachine.h"
#include <windows.h>
#include "CVirtualMachineScript.h"

class CVirtualMachine;
class Stub;
class CVirtualMachineStack;


#include "Stub.h"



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
