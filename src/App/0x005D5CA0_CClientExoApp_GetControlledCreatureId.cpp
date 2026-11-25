// Candidate for 0x005D5CA0 CClientExoApp::GetControlledCreatureId.

#include "CCPlayer.h"

#include "CClientExoApp.h"


// FUNCTION: 0x005D5CA0
int CClientExoApp::GetControlledCreatureId()
{
    if (player != 0) {
        return player->controlledId;
    }
    return -1;
}
