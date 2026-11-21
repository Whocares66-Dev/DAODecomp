// Candidate for 0x0076E550 GameModeDead::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class GameModeDead {
public:
    void RegisterHandler_DeathResurrectPartyMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0076E550
void GameModeDead::RegisterMessageHandlers()
{
    GameModeDead* self = (GameModeDead*)MessageRegistry::Get();
    self->RegisterHandler_DeathResurrectPartyMessage();
}
