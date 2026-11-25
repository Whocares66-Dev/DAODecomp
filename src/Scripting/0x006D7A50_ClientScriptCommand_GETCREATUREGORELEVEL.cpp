#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CAppearance {
public:
    float ForScript_GetCreatureGoreLevel();
};

class Creature {
public:
    int pad0[0x7b0 / 4];
    CAppearance* appearance;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D7A50
int ClientScriptCommand::GETCREATUREGORELEVEL(int commandId, int argumentCount)
{
    int objId;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    float level = 0.0f;
    Creature* c = g_clientExoApp->GetCreatureById(objId);
    if (c != 0 && c->appearance != 0)
        level = c->appearance->ForScript_GetCreatureGoreLevel();
    return g_VirtualMachine->StackPushFloat(level) != 0 ? 0 : -0x27e;
}
