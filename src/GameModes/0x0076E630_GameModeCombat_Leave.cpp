// Supply the narrow-string constructor while retaining the verified storage layout.
#define cap cap; wstring(const char*)
#include "InputModes.h"
#undef cap
#undef GetClassInfo
#undef RegisterClass
#include <GameModeExplore.h>

class GameModeCombat : public GameModeExplore {
public:
    void Leave(int arg);
};

// FUNCTION: 0x0076E630
void GameModeCombat::Leave(int arg)
{
    {
        std::wstring name("GameModeCombat");
        int slot = 0;
        ((InputModes*)InputModes::Get())->Deactivate(&slot, &name);
    }
    GameModeExplore::Leave(arg);
}

