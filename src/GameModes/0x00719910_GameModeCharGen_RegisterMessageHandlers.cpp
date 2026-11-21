// Candidate for 0x00719910 GameModeCharGen::RegisterMessageHandlers.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class GameModeCharGen {
public:
    void RegisterHandler_FindAbilityChainsMessage();
    void RegisterHandler_ExitToStartMenuMessage();
    void RegisterHandler_CharGenGoBackMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00719910
void GameModeCharGen::RegisterMessageHandlers()
{
    GameModeCharGen* self = (GameModeCharGen*)MessageRegistry::Get();
    self->RegisterHandler_FindAbilityChainsMessage();
    self = (GameModeCharGen*)MessageRegistry::Get();
    self->RegisterHandler_ExitToStartMenuMessage();
    self = (GameModeCharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenGoBackMessage();
}
