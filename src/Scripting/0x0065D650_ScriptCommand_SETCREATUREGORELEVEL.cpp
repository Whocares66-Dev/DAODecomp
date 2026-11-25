#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065D650
int ScriptCommand::SETCREATUREGORELEVEL(int, int)
{
    int obj;
    float gore;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&gore) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0 && c->appearance != 0) {
        c->appearance->SetGore(gore);
        c->ApplyGoreLevel(c->appearance);
    }
    return 0;
}
