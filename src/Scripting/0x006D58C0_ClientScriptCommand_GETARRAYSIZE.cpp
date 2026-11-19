#include <windows.h>

namespace Stub {
class Stub {
public:
    void ZeroDwords_0_4_8();
};
}

class ScriptArray {
public:
    int Size();
};

class ScriptStackValue {
public:
    int tag;
    void* value;
    int unk8;
    ScriptStackValue() { ((Stub::Stub*)this)->ZeroDwords_0_4_8(); }
    ~ScriptStackValue();
};

class CVirtualMachine {
public:
    int StackPopValue(ScriptStackValue* v);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETARRAYSIZE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D58C0
int ClientScriptCommand::GETARRAYSIZE(int commandId, int argumentCount)
{
    int value = 0;
    ScriptStackValue local;
    if (g_VirtualMachine->StackPopValue(&local) == 0)
        return -0x27f;
    if ((local.tag == 0x40 || local.tag == 0x41 || local.tag == 0x42 || local.tag == 0x43 ||
         local.tag == 0x50 || local.tag == 0x51 || local.tag == 0x52 || local.tag == 0x53 ||
         local.tag == 0x54 || local.tag == 0x55 || local.tag == 0x56 || local.tag == 0x57 ||
         local.tag == 0x58 || local.tag == 0x59) && local.value != 0)
    {
        value = ((ScriptArray*)local.value)->Size();
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}
