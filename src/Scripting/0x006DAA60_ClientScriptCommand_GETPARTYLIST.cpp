#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_VirtualMachine;

class CCParty {
public:
    char pad0[0x234];
    ECBase::ECDynArray<unsigned int> activePartyIds;  // +0x234
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;  // +0x58
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;  // +0xD0
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETPARTYLIST(int commandId, int argumentCount);
};

// FUNCTION: 0x006DAA60
int ClientScriptCommand::GETPARTYLIST(int commandId, int argumentCount)
{
    void* popped;
    if (g_VirtualMachine->StackPopObject(&popped) == 0)
        return -0x27f;
    ECBase::ECDynArray<unsigned int> ids;
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0) {
        CCParty* party = player->party;
        if (party != 0)
            ids = party->activePartyIds;
    }
    ScriptArray* p = new ScriptArray(&ids);
    if (g_VirtualMachine->StackPushArray(p) == 0)
        return -0x27e;
    delete p;
    return 0;
}
