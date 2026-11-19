#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class PartyTactics {
public:
    static void* __cdecl EntryOf(int id, int index);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETTACTICCONDITIONOBJECT(int, int);
};

// FUNCTION: 0x0066AF30
int ScriptCommand::GETTACTICCONDITIONOBJECT(int, int)
{
    int value = -1;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0) {
        SmartData::Attribute* attr = (SmartData::Attribute*)((char*)entry + 0x98);
        value = (int)attr->Get();
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return -638;
}
