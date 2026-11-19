#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class PartyTactics {
public:
    static void* EntryOf(int id, int index);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETTACTICTARGETTYPE(int, int);
};

// FUNCTION: 0x0066AD80
int ScriptCommand::GETTACTICTARGETTYPE(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* e = PartyTactics::EntryOf(obj, idx);
    if (e != 0) {
        value = ((SmartData::Attribute*)((char*)e + 0x68))->Get();
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -638;
}
