// Candidate for 0x005D57C0 CClientExoApp::GetParty.

#include "CCPlayer.h"
class CCParty;


#include "CClientExoApp.h"


// FUNCTION: 0x005D57C0
CCParty* CClientExoApp::GetParty()
{
    if (player != 0) {
        return player->party;
    }
    return 0;
}
