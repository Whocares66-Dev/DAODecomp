#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void** value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class PartyTactics {
public:
    static void* EntryOf(void* id, int index);
};

class ScriptCommand {
public:
    int GETTACTICCOMMANDPARAM(int, int);
};

// FUNCTION: 0x0066B050
int ScriptCommand::GETTACTICCOMMANDPARAM(int, int)
{
    int value = 0;
    void* obj;
    int index;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    index = index - 1;
    void* entry = PartyTactics::EntryOf(obj, index);
    if (entry != 0) {
        SmartData::Attribute* attr = (SmartData::Attribute*)((char*)entry + 0xb8);
        value = attr->Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
