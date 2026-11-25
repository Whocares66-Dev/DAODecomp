#include "CVirtualMachine.h"

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return sp; }

// FUNCTION: 0x00A2F780
int CVirtualMachine::StackPopCells(int count)
{
    int depth = stack.GetDword_0x0();
    int c = count;
    int last = c - 1;
    if (depth > last && c > 0) {
        stack.Truncate(depth - count);
        return 1;
    }
    return 0;
}
