#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
class CVirtualMachineStack
{
public:
    int pad0[4];
    int* cells;
    int pad1;
    void PushCell(int tag);
    int GetDword_0x0();
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int pad1[(0x1968 - 0x1738 - 0x18) / 4];
    CVirtualMachineCmdImplementer* implementer;
    int StackPushEngineStructure(int a, int b);
};

// FUNCTION: 0x00A2D920
int CVirtualMachine::StackPushEngineStructure(int a, int b)
{
    if (implementer == 0) {
        return 0;
    }
    void* handle = implementer->CopyGameDefinedStructure(a, reinterpret_cast<void*>(b));
    stack.PushCell(a + 0x10);
    int index = stack.GetDword_0x0();
    stack.cells[index - 1] = reinterpret_cast<int>(handle);
    return 1;
}
