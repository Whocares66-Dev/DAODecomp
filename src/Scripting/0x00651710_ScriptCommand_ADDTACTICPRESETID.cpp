#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class PartyTactics {
public:
    static PartyTactics* Of(int object);
    void AddPresetId(int presetId);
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
