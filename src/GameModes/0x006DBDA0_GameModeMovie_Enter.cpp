// Candidate for 0x006DBDA0 GameModeMovie::Enter.

// Supplement the verified string's missing literal-constructor declaration.
// This adds no storage and leaves the header's string layout unchanged.
#define cap cap; wstring(const wchar_t*)
#include "InputModes.h"
#undef cap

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
    std::wstring name(L"GameModeMovie");
    int slot = 0;
    ((InputModes*)InputModes::Get())->Activate(&slot, &name);
}
