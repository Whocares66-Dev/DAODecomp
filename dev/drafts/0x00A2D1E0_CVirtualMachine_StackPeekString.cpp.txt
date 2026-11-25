// STATUS: not yet matching (best daocheck score 49). The original keeps -1 - depth in its own register (esi),
// computed after the bounds tests; every spelling tried folds it into the index instead.
#include "CVirtualMachine.h"

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return sp; }

// FUNCTION: 0x00A2D1E0
int CVirtualMachine::StackPeekString(void** outString, int depth)
{
    int n = stack.GetDword_0x0();
    if (n > depth && depth >= 0) {
        int index = n + (-1 - depth);
        if (stack.tags[index] == 5) {
            *outString = (void*)stack.values[index];
            return 1;
        }
    }
    return 0;
}
