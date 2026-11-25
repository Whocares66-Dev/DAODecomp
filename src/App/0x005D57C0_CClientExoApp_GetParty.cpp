// Candidate for 0x005D57C0 CClientExoApp::GetParty.

class CCParty;

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* unk58;
};

#include "CClientExoApp.h"


// FUNCTION: 0x005D57C0
CCParty* CClientExoApp::GetParty()
{
    if (player != 0) {
        return player->unk58;
    }
    return 0;
}
