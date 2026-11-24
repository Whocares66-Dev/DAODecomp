// Candidate for 0x006DBDA0 GameModeMovie::Enter.

// Supplement the verified string's missing literal-constructor declaration.
// This adds no storage and leaves the header's string layout unchanged.
#include "InputModes.h"

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Activate(&slot, name);
}


class GameMode {
public:
    void Enter();
};

class GameModeMovie : public GameMode {
public:
    void Enter();
};

// FUNCTION: 0x006DBDA0
void GameModeMovie::Enter()
{
    GameMode::Enter();
    ActivateInputMode(0, L"GameModeMovie");
}
