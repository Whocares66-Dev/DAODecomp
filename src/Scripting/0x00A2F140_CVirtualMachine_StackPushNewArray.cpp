// Candidate for 0x00A2F140 CVirtualMachine::StackPushNewArray.

#include "ScriptArray.h"  // verified class header (tools/adopt.py)
void* operator new(unsigned int size);

namespace Stub {
int GetDword_0x0();
}

class CVirtualMachineStack
{
public:
    int pad0[4];
    int* values;
    void PushCell(int tag);
    int GetDword_0x0();
};



class CVirtualMachine
{
public:
    char pad0[0x1738];
    CVirtualMachineStack stack;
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
