#include "CVirtualMachine.h"

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return sp; }

// FUNCTION: 0x00A2F6D0
int CVirtualMachine::StackPopObject(int* out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0) {
        return 0;
    }
    if (stack.tags[--n] != 6) {
        return 0;
    }
    *out = stack.values[n];
    stack.Truncate(n);
    return 1;
}
