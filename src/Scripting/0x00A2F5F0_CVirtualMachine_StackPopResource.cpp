#include "CVirtualMachine.h"

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return sp; }

// FUNCTION: 0x00A2F5F0
int CVirtualMachine::StackPopResource(ECBase::ECString* out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0) {
        return 0;
    }
    n = n - 1;
    if (stack.tags[n] != 96) {
        return 0;
    }
    *out = *(ECBase::ECString*)stack.values[n];
    stack.Truncate(n);
    return 1;
}
