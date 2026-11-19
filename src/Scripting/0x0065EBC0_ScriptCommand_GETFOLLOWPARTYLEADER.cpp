#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

class ScriptBackend {
public:
    unsigned char ForScript_GetFollowPartyLeader(int obj);
};

class CCParty;

class CCPlayer {
public:
    int pad0[0x58 / 4];
    ScriptBackend* party;
};

class CClientExoApp {
public:
    int pad0[0xd0 / 4];
    CCPlayer* player;
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETFOLLOWPARTYLEADER(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065EBC0
int ScriptCommand::GETFOLLOWPARTYLEADER(int, int)
{
    int obj = -1;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0 && player->party != 0) {
        result = player->party->ForScript_GetFollowPartyLeader(obj) & 0xff;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
