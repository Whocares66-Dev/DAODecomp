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

class ScriptCommand {
public:
    int ISCONJURING(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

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
