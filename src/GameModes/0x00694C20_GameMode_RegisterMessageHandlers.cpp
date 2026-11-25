// Candidate for 0x00694C20 GameMode::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


#include "GameMode.h"

// FUNCTION: 0x00694C20
void GameMode::RegisterMessageHandlers()
{
    GameMode* self = (GameMode*)MessageRegistry::Get();
    self->RegisterHandler_NextPageMessage();
    self = (GameMode*)MessageRegistry::Get();
    self->RegisterHandler_PrevPageMessage();
}
