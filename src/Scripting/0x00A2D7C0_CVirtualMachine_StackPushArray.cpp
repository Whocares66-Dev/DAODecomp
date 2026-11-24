#include "ScriptArray.h"
#include "CVirtualMachineStack.h"

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;  // +0x1738
    int StackPushArray(const ScriptArray* array);
};

// FUNCTION: 0x00A2D7C0
int CVirtualMachine::StackPushArray(const ScriptArray* array)
{
    if (array != 0) {
        stack.PushCell(array->type);
        int count = stack.GetDword_0x0();
        stack.values[count - 1] = (int)new ScriptArray(*array);
        return 1;
    }
    return 0;
}
