// Candidate for 0x0076D1F0 GameModeFixed::Enter.

#include "InputModes.h"  // verified class header (tools/adopt.py)

// The input mode name is the caller's temporary (no /GS buffer cookie, as the original): an inline helper taking it
// by const reference (AGENTS.md's string rules).
__forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Activate(&slot, name);
}

class GameMode {
public:
    void Enter();
};

class GameModeFixed : public GameMode {
public:
    void Enter();
};

// FUNCTION: 0x0076D1F0
void GameModeFixed::Enter()
{
    GameMode::Enter();
    ActivateInputMode(0, L"GameModeFixed");
}
