#include "CVirtualMachine.h"

// FUNCTION: 0x00A2D690
int CVirtualMachine::StackPushFloat(float value)
{
    stack.PushCell(4);
    int index = stack.GetDword_0x0();
    ((float*)stack.values)[index - 1] = value;
    return 1;
}
