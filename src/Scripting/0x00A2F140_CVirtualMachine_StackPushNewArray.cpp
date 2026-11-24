#include "ScriptArray.h"
#include "CVirtualMachineStack.h"

class CVirtualMachine
{
public:
    char pad0[0x1738];
    CVirtualMachineStack stack;  // +0x1738
    int StackPushNewArray(int arrayType);
};

// FUNCTION: 0x00A2F140
int CVirtualMachine::StackPushNewArray(int arrayType)
{
    stack.PushCell(arrayType);
    int idx = stack.GetDword_0x0();
    ScriptArray* arr = new ScriptArray(arrayType);
    stack.values[idx - 1] = (int)arr;
    return 1;
}
