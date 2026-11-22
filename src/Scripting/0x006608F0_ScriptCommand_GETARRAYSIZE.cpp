#include "ScriptArray.h"  // verified class header (tools/adopt.py)
#include "ScriptStackValue.h"  // verified class header (tools/adopt.py)

namespace Stub {
class Stub {
public:
    void ZeroDwords_0_4_8();
};
}

class CVirtualMachine {
public:
    int StackPopValue(ScriptStackValue* v);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETARRAYSIZE(int, int);
};

// FUNCTION: 0x006608F0
int ScriptCommand::GETARRAYSIZE(int, int)
{
    int value = 0;
    ScriptStackValue local = (((Stub::Stub*)&local)->ZeroDwords_0_4_8(), local);
    if (g_pVirtualMachine->StackPopValue(&local) == 0)
        return -0x27f;
    if ((local.tag == 0x40 || local.tag == 0x41 || local.tag == 0x42 || local.tag == 0x43 ||
         local.tag == 0x44 || local.tag == 0x50 || local.tag == 0x51 || local.tag == 0x52 ||
         local.tag == 0x53 || local.tag == 0x54 || local.tag == 0x55 || local.tag == 0x56 ||
         local.tag == 0x57 || local.tag == 0x58 || local.tag == 0x59) && local.value != 0)
    {
        value = ((ScriptArray*)local.value)->Size();
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}
