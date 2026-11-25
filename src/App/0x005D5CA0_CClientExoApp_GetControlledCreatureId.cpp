// Candidate for 0x005D5CA0 CClientExoApp::GetControlledCreatureId.

class CCPlayer {
public:
    char pad0[0x5C];
    int unk5C;
};

#include "CClientExoApp.h"


// FUNCTION: 0x005D5CA0
int CClientExoApp::GetControlledCreatureId()
{
    if (player != 0) {
        return player->unk5C;
    }
    return -1;
}
