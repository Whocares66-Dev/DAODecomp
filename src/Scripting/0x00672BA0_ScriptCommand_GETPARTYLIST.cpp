#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

class CVirtualMachine {
public:
    int StackPopObject(void** value);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCParty {
public:
    int pad[0x234 / 4];
    ECBase::ECDynArray<unsigned int> activePartyIds;  // +0x234
};

class CCPlayer {
public:
    int pad[0x58 / 4];
    CCParty* party;  // +0x58
};

class CClientExoApp {
public:
    int pad[0xd0 / 4];
    CCPlayer* player;  // +0xD0
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPARTYLIST(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00672BA0
int ScriptCommand::GETPARTYLIST(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    ECBase::ECDynArray<unsigned int> ids;
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0) {
        CCParty* party = pl->party;
        if (party != 0)
            ids = party->activePartyIds;
    }
    ScriptArray* p = new ScriptArray(&ids);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}
