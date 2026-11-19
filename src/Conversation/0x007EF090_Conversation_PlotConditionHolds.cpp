class PlotManager {
public:
    bool GetPlotFlag(void* guid, unsigned int flag, char runScript, int owner);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    char pad0[0x28];
    unsigned int ownerId;
    bool PlotConditionHolds(void* plotGuid, int flag, bool expected);
};

// FUNCTION: 0x007EF090
bool Conversation::PlotConditionHolds(void* plotGuid, int flag, bool expected)
{
    if (((int*)plotGuid)[5] == 0) {
        return true;
    }
    bool bVar3 = false;
    CCPlayer* pCVar1 = g_clientExoApp->player;
    if (pCVar1 != 0 && pCVar1->party != 0 && pCVar1->party->plotManager != 0) {
        bool r = pCVar1->party->plotManager->GetPlotFlag(plotGuid, flag, 1, ownerId);
        bVar3 = ((r ? true : false) == expected);
    }
    return bVar3;
}
