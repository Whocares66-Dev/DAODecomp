#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCParty {
public:
    unsigned char ForScript_GetFollowPartyLeader(int obj);
};

class CCPlayer {
public:
    int pad0[0x58 / 4];
    CCParty* party;
};

#include "CClientExoApp.h"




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
