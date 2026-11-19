#include <windows.h>

class CCParty;
class CCPlayer;
class CCreature;

class CCParty {
public:
    int IsInPartyPool(unsigned int value);
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

class CCreature {
public:
    char pad0[0xbd8];
    int unkBD8;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
    char pad0[0xd0];
    CCPlayer* player;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCANDIEPERMANENTLY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006645A0
int ScriptCommand::GETCANDIEPERMANENTLY(int, int)
{
    unsigned int id = 0xffffffff;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        value = (c->unkBD8 == 0);
        if (value == 1) {
            CCPlayer* p = g_clientExoApp->player;
            if (p != 0) {
                CCParty* party = p->party;
                if (party != 0)
                    value = (party->IsInPartyPool(id) == 0);
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r ? 0 : -638;
}
