#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "GameMode.h"
#include "CClientExoApp.h"
#include "Stub.h"
#include "CCParty.h"
#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

class GameModeDialog {
public:
    unsigned char TakeReply(int reply);
    int unk00[0x5c / 4];
};


class GameModeDialogHolder {
public:
    char pad0[0x74];
    GameModeDialog* currentModeObject;
};

class GameModeController {
public:
    char pad0[0x74];
    GameModeDialog* currentModeObject;
};

class PartyTactics {
public:
    char pad0[0x6c];
    Stub tacticsList;
    static PartyTactics* Of(void* obj);
    void SetNumTactics(int n);
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;  // +0x58
};

// From src/Scripting/0x006D4C70_ClientScriptCommand_SENDDIALOGREPLY.cpp
// FUNCTION: 0x006D4C70
int ClientScriptCommand::SENDDIALOGREPLY(int commandId, int argumentCount)
{
    int reply;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&reply) == 0)
        return -0x27f;
    GameModeDialog* dlg = g_clientExoApp->gameModeController->currentModeObject;
    if (*(int*)((char*)dlg + 0x5c) == 4) {
        result = dlg->TakeReply(reply);
    }
    int r = g_VirtualMachine->StackPushInteger(result);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006DA000_ClientScriptCommand_SETNUMTACTICS.cpp
// FUNCTION: 0x006DA000
int ClientScriptCommand::SETNUMTACTICS(int commandId, int argumentCount)
{
    void* obj;
    int count;
    int flag;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&count) == 0)
        return -0x27f;
    flag = 0;
    if (argumentCount > 2) {
        if (g_VirtualMachine->StackPopInteger(&flag) == 0)
            return -0x27f;
    }
    PartyTactics* tactics = PartyTactics::Of(obj);
    if (tactics != 0) {
        int* list = (int*)tactics->tacticsList.GetAddress_0xC();
        int oldCount;
        if (list[1] == 0)
            oldCount = 0;
        else
            oldCount = (list[2] - list[1]) >> 2;
        int diff = count - oldCount;
        tactics->SetNumTactics(count);
        if (diff > 0 && flag != 0) {
            CCParty* party = g_clientExoApp->GetParty();
            party->notifications.AddTacticsSlotAlert((int)obj, diff);
        }
    }
    return 0;
}

// From src/Scripting/0x006DAA60_ClientScriptCommand_GETPARTYLIST.cpp
// FUNCTION: 0x006DAA60
int ClientScriptCommand::GETPARTYLIST(int commandId, int argumentCount)
{
    void* popped;
    if (g_VirtualMachine->StackPopObject((int *)&popped) == 0)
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
