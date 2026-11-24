// Candidate for 0x0076E5B0 GameModeCombat::Enter. Check: python tools/daocheck.py <this file>

#include "InputModes.h"
#undef GetClassInfo
#undef RegisterClass

// The game's narrow-string constructor initializes a wstring in place.
class CombatInputName {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    void FUN_004C4140(const char* text);
public:
    explicit CombatInputName(const char* text) { FUN_004C4140(text); }
    ~CombatInputName() { value()->~ECString(); }
    ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
};

#include <GameModeExplore.h>

class GameModeCombat : public GameModeExplore {
public:
    void Enter();
};

// FUNCTION: 0x0076E5B0
void GameModeCombat::Enter()
{
    GameModeExplore::Enter();
    CombatInputName name("GameModeCombat");
    int slot = 0;
    ((InputModes*)InputModes::Get())->Activate(&slot, *name.value());
}
