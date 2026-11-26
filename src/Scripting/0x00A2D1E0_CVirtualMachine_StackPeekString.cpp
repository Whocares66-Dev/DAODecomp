#include "CVirtualMachine.h"

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return sp; }

// FUNCTION: 0x00A2D1E0
int CVirtualMachine::StackPeekString(void** outString, int depth)
{
    int count = stack.GetDword_0x0();
    if (count > depth && depth >= 0) {
        for (int i = depth; i >= 0; --i) {
            --count;
        }
        if (stack.tags[count] == 5) {
            *outString = (void*)stack.values[count];
            return 1;
        }
    }
    return 0;
}
