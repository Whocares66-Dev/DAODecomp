#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCCreature {
public:
    unsigned int ForScript_IsConjuring();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00659CC0
int ScriptCommand::ISCONJURING(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int result = 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        if (creature->ForScript_IsConjuring() == 7)
            result = 1;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
