// Candidate for 0x006DC1F0 GameModeMovie::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class GameModeMovie {
public:
    void RegisterHandler_SkipMovieMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x006DC1F0
void GameModeMovie::RegisterMessageHandlers()
{
    GameModeMovie* self = (GameModeMovie*)MessageRegistry::Get();
    self->RegisterHandler_SkipMovieMessage();
}
