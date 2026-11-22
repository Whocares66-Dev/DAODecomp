// Candidate for 0x00A2F650 CVirtualMachine::StackPopEngineStructure.

#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
class CVirtualMachineStack
{
public:
    int unk00;
    int unk04;
    int unk08;
    int* unk0C;
    int* unk10;
    int unk14;
    int GetDword_0x0();
    void Truncate(int count);
};

// callee with a body that leaves edx alone (see compiler_tips)
__declspec(noinline) int CVirtualMachineStack::GetDword_0x0()
{
    return 0;
}

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int pad1[(0x1968 - 0x1738 - 0x18) / 4];
    CVirtualMachineCmdImplementer* implementer;
    int StackPopEngineStructure(int a, int* out);
};

// FUNCTION: 0x00A2F650
int CVirtualMachine::StackPopEngineStructure(int a, int* out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0) {
        return 0;
    }
    n = n - 1;
    if (stack.unk0C[n] != a + 0x10) {
        return 0;
    }
    int value = stack.unk10[n];
    if (implementer == 0) {
        return 0;
    }
    *out = reinterpret_cast<int>(implementer->CopyGameDefinedStructure(a, reinterpret_cast<void*>(value)));
    stack.Truncate(n);
    return 1;
}
