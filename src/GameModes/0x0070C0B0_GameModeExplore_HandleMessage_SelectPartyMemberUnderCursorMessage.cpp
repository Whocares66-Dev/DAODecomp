// Candidate for 0x0070C0B0 GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCParty {
public:
    void Select(unsigned int id, unsigned char add);
};

#include "CClientExoApp.h"



#include <GameModeExplore.h>

struct SelectMessage {
    int pad0;
    unsigned char add;
};

// FUNCTION: 0x0070C0B0
bool GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage(const ::SelectPartyMemberUnderCursorMessage& messageRef)
{
    void* message = (void*)&messageRef;
    SelectMessage* msg = (SelectMessage*)message;
    unsigned int id = cursorObject;
    g_clientExoApp->GetParty()->Select(id, msg->add);
    return true;
}
