#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class PartyTactics {
public:
    static PartyTactics* Of(int object);
    void AddPresetId(int presetId);
};

class ScriptCommand {
public:
    int ADDTACTICPRESETID(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651710
int ScriptCommand::ADDTACTICPRESETID(int, int)
{
    int obj;
    int presetId;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&presetId) == 0)
        return -639;
    PartyTactics* tactics = PartyTactics::Of(obj);
    if (tactics != 0)
        tactics->AddPresetId(presetId);
    return 0;
}
