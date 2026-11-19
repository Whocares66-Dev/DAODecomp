#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class PartyTactics {
public:
    static void* EntryOf(int id, int index);
};

class ScriptCommand {
public:
    int GETTACTICTARGETOBJECT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066AE10
int ScriptCommand::GETTACTICTARGETOBJECT(int, int)
{
    int obj;
    int idx;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0) {
        value = (int)((SmartData::Attribute*)((char*)entry + 0x78))->Get();
    }
    return g_pVirtualMachine->StackPushObject(value) != 0 ? 0 : -638;
}
