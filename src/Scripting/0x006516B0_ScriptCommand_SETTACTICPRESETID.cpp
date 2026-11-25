#include "CVirtualMachine.h"
#include <windows.h>

class PartyTactics {
public:
    static PartyTactics* Of(void* obj);
    void SetPresetId(int presetId);
};

class ScriptCommand {
public:
    int SETTACTICPRESETID(int, int);
};

// FUNCTION: 0x006516B0
int ScriptCommand::SETTACTICPRESETID(int, int)
{
    void* obj;
    int id;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    PartyTactics* t = PartyTactics::Of(obj);
    if (t != 0)
        t->SetPresetId(id);
    return 0;
}
