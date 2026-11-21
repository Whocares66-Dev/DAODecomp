// Candidate for 0x00692D90 GameModeCutscene::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class GameModeCutscene {
public:
    void RegisterHandler_SkipCutsceneMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00692D90
void GameModeCutscene::RegisterMessageHandlers()
{
    GameModeCutscene* self = (GameModeCutscene*)MessageRegistry::Get();
    self->RegisterHandler_SkipCutsceneMessage();
}
