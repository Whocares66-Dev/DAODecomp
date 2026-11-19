// Candidate for 0x0070C0B0 GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCParty {
public:
    void Select(unsigned int id, unsigned char add);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    char pad0[0xcc];
    unsigned int cursorObject;
    bool HandleMessage_SelectPartyMemberUnderCursorMessage(void* message);
};

struct SelectMessage {
    int pad0;
    unsigned char add;
};

// FUNCTION: 0x0070C0B0
bool GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage(void* message)
{
    SelectMessage* msg = (SelectMessage*)message;
    unsigned int id = cursorObject;
    g_clientExoApp->GetParty()->Select(id, msg->add);
    return true;
}
