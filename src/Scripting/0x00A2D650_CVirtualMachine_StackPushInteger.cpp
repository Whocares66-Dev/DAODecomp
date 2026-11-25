#include "CVirtualMachine.h"

// FUNCTION: 0x00A2D650
int CVirtualMachine::StackPushInteger(int value)
{
    stack.PushCell(3);
    int index = stack.GetDword_0x0();
    stack.values[index - 1] = value;
    return 1;
}
