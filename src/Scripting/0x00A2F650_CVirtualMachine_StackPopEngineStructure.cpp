#include "CVirtualMachine.h"
#include "CVirtualMachineCmdImplementer.h"

// callee with a body that leaves edx alone (see compiler_tips)
__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return sp; }

// FUNCTION: 0x00A2F650
int CVirtualMachine::StackPopEngineStructure(int a, void** out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0) {
        return 0;
    }
    n = n - 1;
    if (stack.tags[n] != a + 0x10) {
        return 0;
    }
    int value = stack.values[n];
    if (implementer == 0) {
        return 0;
    }
    *out = implementer->CopyGameDefinedStructure(a, (void*)value);
    stack.Truncate(n);
    return 1;
}
