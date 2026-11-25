#include "CVirtualMachine.h"
#include <windows.h>

struct CCreature {
    char pad0[0xce0];
    float roamRadius;
};



class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00666AB0
int ScriptCommand::SETROAMRADIUS(int, int)
{
    int id;
    float radius;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&radius) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        c->roamRadius = radius;
    return 0;
}
