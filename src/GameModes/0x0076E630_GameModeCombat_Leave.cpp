// Supply the narrow-string constructor while retaining the verified storage layout.
#include "InputModes.h"
#undef GetClassInfo
#undef RegisterClass
#include <GameModeExplore.h>

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}


class GameModeCombat : public GameModeExplore {
public:
    void Leave(int arg);
};

// FUNCTION: 0x0076E630
void GameModeCombat::Leave(int arg)
{
    {
        DeactivateInputMode(0, "GameModeCombat");
    }
    GameModeExplore::Leave(arg);
}

