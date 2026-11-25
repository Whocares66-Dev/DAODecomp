#include "CVirtualMachine.h"
#include "ScriptArray.h"
#include "CVirtualMachineStack.h"



// FUNCTION: 0x00A2F140
int CVirtualMachine::StackPushNewArray(int arrayType)
{
    stack.PushCell(arrayType);
    int idx = stack.GetDword_0x0();
    ScriptArray* arr = new ScriptArray(arrayType);
    stack.values[idx - 1] = (int)arr;
    return 1;
}
