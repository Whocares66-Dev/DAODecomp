#include <windows.h>

class PartyTactics {
public:
    static PartyTactics* Of(int object);
    int GetPresetId();
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETTACTICPRESETID(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651650
int ScriptCommand::GETTACTICPRESETID(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    PartyTactics* t = PartyTactics::Of(obj);
    if (t != 0)
        result = t->GetPresetId();
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
