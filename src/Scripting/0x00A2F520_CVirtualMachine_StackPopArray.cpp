#include "ScriptArray.h"
#include "CVirtualMachineStack.h"

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;  // +0x1738
    int StackPopArray(ScriptArray** out);
};

// FUNCTION: 0x00A2F520
int CVirtualMachine::StackPopArray(ScriptArray** out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
        return 0;
    int tag = stack.tags[n - 1];
    n = n - 1;
    if (!((tag >= 0x40 && tag <= 0x59) || tag == 0x44))
        return 0;
    ScriptArray* p = new ScriptArray(*(ScriptArray*)stack.values[n]);
    *out = p;
    stack.Truncate(n);
    return 1;
}
