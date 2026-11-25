// Candidate for 0x0070C020 GameModeExplore::UpdatePartyFollowers.

#include "CCParty.h"


class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

#include <GameModeExplore.h>

// FUNCTION: 0x0070C020
void GameModeExplore::UpdatePartyFollowers()
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        party->RefreshMembers();
    }
}
