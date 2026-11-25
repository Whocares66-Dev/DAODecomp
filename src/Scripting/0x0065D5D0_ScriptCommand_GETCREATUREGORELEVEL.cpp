#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065D5D0
int ScriptCommand::GETCREATUREGORELEVEL(int, int)
{
    int id;
    float gore;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    gore = 0.0f;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0 && c->appearance != 0)
        gore = c->appearance->ForScript_GetCreatureGoreLevel();
    return g_pVirtualMachine->StackPushFloat(gore) != 0 ? 0 : -638;
}
