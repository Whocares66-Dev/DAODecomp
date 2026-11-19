#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class PartyTacticsEntry {
public:
    char pad0[0x58];
};

class PartyTactics {
public:
    static PartyTacticsEntry* EntryOf(int id, int index);
};

class ScriptCommand {
public:
    int ISTACTICENABLED(int, int);
};

// FUNCTION: 0x0066ACC0
int ScriptCommand::ISTACTICENABLED(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    PartyTacticsEntry* e = PartyTactics::EntryOf(obj, idx);
    if (e != 0) {
        value = ((SmartData::Attribute*)((char*)e + 0xa8))->Get() != 0;
        value &= ((SmartData::Attribute*)((char*)e + 0x88))->Get() != 0;
        value &= ((SmartData::Attribute*)((char*)e + 0x68))->Get() != 0;
        value &= ((Stub*)((char*)e + 0x58))->GetByte_0xC();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
