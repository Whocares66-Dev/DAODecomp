#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

// the party pool's member list (+0xC of the pool at the party's +0x244), through the linker-folded address getter
class Stub {
public:
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
};

class CVirtualMachine {
public:
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCParty {
public:
    char pad0[0x244];
    Stub poolMembers;  // +0x244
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

class ScriptCommand {
public:
    int GETPARTYPOOLLIST(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00672AC0
int ScriptCommand::GETPARTYPOOLLIST(int, int)
{
    ECBase::ECDynArray<unsigned int> list;
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0 && pl->party != 0)
        list = *pl->party->poolMembers.GetAddress_0xC();
    ScriptArray arr(&list);
    if (g_pVirtualMachine->StackPushArray(&arr) == 0)
        return -638;
    return 0;
}
