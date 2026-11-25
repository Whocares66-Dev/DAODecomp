#include "CVirtualMachine.h"

// FUNCTION: 0x00A2D980
int CVirtualMachine::StackPushObject(int value)
{
    stack.PushCell(6);
    int idx = stack.GetDword_0x0();
    stack.values[idx - 1] = value;
    return 1;
}
