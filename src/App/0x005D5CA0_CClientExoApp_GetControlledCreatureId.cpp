// Candidate for 0x005D5CA0 CClientExoApp::GetControlledCreatureId.

class CCPlayer {
public:
    char pad0[0x5C];
    int unk5C;
};

class CClientExoApp {
public:
    char pad0[0xD0];
    CCPlayer* player;

    int GetControlledCreatureId();
};

// FUNCTION: 0x005D5CA0
int CClientExoApp::GetControlledCreatureId()
{
    if (player != 0) {
        return player->unk5C;
    }
    return -1;
}
