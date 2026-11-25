#include "CVirtualMachine.h"

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return sp; }

// FUNCTION: 0x00A2F4C0
int CVirtualMachine::StackPopString(ECBase::ECString* out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0) {
        return 0;
    }
    n = n - 1;
    if (stack.tags[n] != 5) {
        return 0;
    }
    *out = *(ECBase::ECString*)stack.values[n];
    stack.Truncate(n);
    return 1;
}
