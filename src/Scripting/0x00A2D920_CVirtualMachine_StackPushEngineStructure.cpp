#include "CVirtualMachine.h"
#include "CVirtualMachineCmdImplementer.h"

// FUNCTION: 0x00A2D920
int CVirtualMachine::StackPushEngineStructure(int a, void* b)
{
    if (implementer == 0) {
        return 0;
    }
    void* handle = implementer->CopyGameDefinedStructure(a, b);
    stack.PushCell(a + 0x10);
    int index = stack.GetDword_0x0();
    stack.values[index - 1] = reinterpret_cast<int>(handle);
    return 1;
}
